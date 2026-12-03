/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "DebugFrameTime.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono>
#include <cstdint>

#if defined(TARGET_POSIX)
#include <time.h>
#endif

#if defined(TARGET_ANDROID)
#include "ServiceBroker.h"
#include "rendering/RenderSystem.h"
#include "utils/log.h"

#include "system_gl.h"

#include <EGL/egl.h>
#endif

using namespace KODI::DEBUG_FRAME_TIME;

namespace
{
std::atomic<bool> g_enabled{false};
bool g_inFrame = false;
std::chrono::steady_clock::time_point g_frameStart;
Stats g_stats;
std::atomic<float> g_budgetMs{0.0f};
double g_sumMs = 0.0;

#if defined(TARGET_ANDROID)
// GL_EXT_disjoint_timer_query, looked up at runtime as not all drivers have it
constexpr GLenum TIME_ELAPSED = 0x88BF;
constexpr GLenum QUERY_RESULT = 0x8866;
constexpr GLenum QUERY_RESULT_AVAILABLE = 0x8867;
constexpr GLenum GPU_DISJOINT = 0x8FBB;

using GenQueries = void(GL_APIENTRYP)(GLsizei, GLuint*);
using DeleteQueries = void(GL_APIENTRYP)(GLsizei, const GLuint*);
using BeginQuery = void(GL_APIENTRYP)(GLenum, GLuint);
using EndQuery = void(GL_APIENTRYP)(GLenum);
using GetQueryObjectuiv = void(GL_APIENTRYP)(GLuint, GLenum, GLuint*);
using GetQueryObjectui64v = void(GL_APIENTRYP)(GLuint, GLenum, GLuint64*);

struct GpuTimer
{
  bool checked = false;
  EGLContext context = EGL_NO_CONTEXT;
  GenQueries genQueries = nullptr;
  DeleteQueries deleteQueries = nullptr;
  BeginQuery beginQuery = nullptr;
  EndQuery endQuery = nullptr;
  GetQueryObjectuiv getQueryObjectuiv = nullptr;
  GetQueryObjectui64v getQueryObjectui64v = nullptr;

  // The GPU finishes a frame a few frames later, so keep several queries in flight
  std::array<GLuint, 4> queries{};
  std::array<bool, 4> pending{};
  size_t current = 0;
  bool created = false;
  bool running = false;
  double sumMs = 0.0;
  int count = 0;
  // For the log when the queries are freed
  int totalResults = 0;
  int totalDisjoint = 0;
  int totalSkipped = 0;

  bool Available()
  {
    if (!checked)
    {
      checked = true;
      const auto renderSystem = CServiceBroker::GetRenderSystem();
      if (renderSystem && renderSystem->IsExtSupported("GL_EXT_disjoint_timer_query"))
      {
        genQueries = reinterpret_cast<GenQueries>(eglGetProcAddress("glGenQueriesEXT"));
        deleteQueries = reinterpret_cast<DeleteQueries>(eglGetProcAddress("glDeleteQueriesEXT"));
        beginQuery = reinterpret_cast<BeginQuery>(eglGetProcAddress("glBeginQueryEXT"));
        endQuery = reinterpret_cast<EndQuery>(eglGetProcAddress("glEndQueryEXT"));
        getQueryObjectuiv =
            reinterpret_cast<GetQueryObjectuiv>(eglGetProcAddress("glGetQueryObjectuivEXT"));
        getQueryObjectui64v =
            reinterpret_cast<GetQueryObjectui64v>(eglGetProcAddress("glGetQueryObjectui64vEXT"));
        CLog::Log(LOGINFO,
                  "DebugFrameTime: GPU timer functions: gen {} delete {} begin {} end {} get {} "
                  "get64 {}",
                  genQueries != nullptr, deleteQueries != nullptr, beginQuery != nullptr,
                  endQuery != nullptr, getQueryObjectuiv != nullptr,
                  getQueryObjectui64v != nullptr);
      }
      else
        CLog::Log(LOGINFO, "DebugFrameTime: no GL_EXT_disjoint_timer_query, no GPU time");
    }
    return genQueries && deleteQueries && beginQuery && endQuery && getQueryObjectuiv;
  }

  void Collect()
  {
    GLint disjoint = 0;
    glGetIntegerv(GPU_DISJOINT, &disjoint);
    for (size_t i = 0; i < queries.size(); ++i)
    {
      if (!pending[i])
        continue;
      GLuint available = 0;
      getQueryObjectuiv(queries[i], QUERY_RESULT_AVAILABLE, &available);
      if (!available)
        continue;
      uint64_t ns = 0;
      if (getQueryObjectui64v)
      {
        GLuint64 ns64 = 0;
        getQueryObjectui64v(queries[i], QUERY_RESULT, &ns64);
        ns = static_cast<uint64_t>(ns64);
      }
      else
      {
        GLuint ns32 = 0;
        getQueryObjectuiv(queries[i], QUERY_RESULT, &ns32);
        ns = ns32;
      }
      pending[i] = false;
      // Mali reports a disjoint event for nearly every frame, probably for its clock changes, so
      // results are only dropped if they can't be a frame's time
      if (disjoint)
        ++totalDisjoint;
      if (ns > 1000000000)
        continue;
      sumMs += static_cast<double>(ns) / 1e6;
      ++count;
      ++totalResults;
    }
  }

  void Begin()
  {
    const EGLContext currentContext = eglGetCurrentContext();
    if (currentContext == EGL_NO_CONTEXT)
      return;
    if (currentContext != context)
    {
      // The EGL context changed (e.g. Android resume); old query handles belong to the dead
      // context and must not be deleted or polled.
      context = currentContext;
      checked = false;
      created = false;
      running = false;
      pending.fill(false);
      current = 0;
    }
    if (!Available())
      return;
    if (!created)
    {
      genQueries(static_cast<GLsizei>(queries.size()), queries.data());
      created = true;
    }
    Collect();
    // Skip this frame if the GPU is still busy with the frame that used this query
    if (pending[current])
    {
      ++totalSkipped;
      return;
    }
    beginQuery(TIME_ELAPSED, queries[current]);
    running = true;
  }

  void End()
  {
    if (!running)
      return;
    running = false;
    if (context == EGL_NO_CONTEXT || eglGetCurrentContext() != context)
      return;
    endQuery(TIME_ELAPSED);
    pending[current] = true;
    current = (current + 1) % queries.size();
  }

  void Free()
  {
    if (created)
      CLog::Log(LOGINFO,
                "DebugFrameTime: GPU timer: {} results, {} with a disjoint event, {} frames "
                "skipped while the GPU was behind",
                totalResults, totalDisjoint, totalSkipped);
    totalResults = 0;
    totalDisjoint = 0;
    totalSkipped = 0;
    if (created && context != EGL_NO_CONTEXT && eglGetCurrentContext() == context)
      deleteQueries(static_cast<GLsizei>(queries.size()), queries.data());
    context = EGL_NO_CONTEXT;
    created = false;
    running = false;
    pending.fill(false);
    current = 0;
    sumMs = 0.0;
    count = 0;
  }
};
GpuTimer g_gpu;
std::atomic<bool> g_freeGpu{false};
#endif
} // namespace

void KODI::DEBUG_FRAME_TIME::SetEnabled(bool enabled)
{
  const bool wasEnabled = g_enabled.exchange(enabled, std::memory_order_relaxed);
#if defined(TARGET_ANDROID)
  // Freed in the next BeginFrame, as this may not be called with a current GL context
  if (wasEnabled && !enabled)
    g_freeGpu.store(true, std::memory_order_release);
#else
  (void)wasEnabled;
#endif
}

void KODI::DEBUG_FRAME_TIME::BeginFrame()
{
#if defined(TARGET_ANDROID)
  if (g_freeGpu.exchange(false, std::memory_order_acquire))
    g_gpu.Free();
#endif
  if (!g_enabled.load(std::memory_order_relaxed))
    return;

  g_inFrame = true;
  g_frameStart = std::chrono::steady_clock::now();
#if defined(TARGET_ANDROID)
  g_gpu.Begin();
#endif
}

void KODI::DEBUG_FRAME_TIME::EndFrame()
{
  if (!g_inFrame)
    return;
  g_inFrame = false;

#if defined(TARGET_ANDROID)
  g_gpu.End();
#endif
  const float ms =
      std::chrono::duration<float, std::milli>(std::chrono::steady_clock::now() - g_frameStart)
          .count();
  ++g_stats.frames;
  g_sumMs += static_cast<double>(ms);
  g_stats.maxMs = std::max(g_stats.maxMs, ms);
  const float budgetMs = g_budgetMs.load(std::memory_order_relaxed);
  if (budgetMs > 0.0f && ms > budgetMs)
    ++g_stats.overBudget;
}

void KODI::DEBUG_FRAME_TIME::SetBudget(float ms)
{
  g_budgetMs.store(ms, std::memory_order_relaxed);
}

Stats KODI::DEBUG_FRAME_TIME::Take()
{
  Stats stats = g_stats;
  if (stats.frames > 0)
    stats.averageMs = static_cast<float>(g_sumMs / stats.frames);
#if defined(TARGET_ANDROID)
  if (g_gpu.count > 0)
    stats.gpuMs = static_cast<float>(g_gpu.sumMs / g_gpu.count);
  g_gpu.sumMs = 0.0;
  g_gpu.count = 0;
#endif
  g_stats = {};
  g_sumMs = 0.0;
  return stats;
}

std::chrono::nanoseconds KODI::DEBUG_FRAME_TIME::ThreadCpuTime()
{
#if defined(TARGET_POSIX)
  timespec time{};
  if (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &time) == 0)
    return std::chrono::seconds(time.tv_sec) + std::chrono::nanoseconds(time.tv_nsec);
#endif
  return {};
}
