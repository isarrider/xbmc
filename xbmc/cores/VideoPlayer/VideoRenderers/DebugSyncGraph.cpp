/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#include "DebugSyncGraph.h"

#include "DebugEvents.h"
#include "DebugInfo.h"
#include "guilib/GUITexture.h"
#include "guilib/Texture.h"
#include "guilib/TextureFormats.h"
#include "utils/StringUtils.h"

#include <algorithm>
#include <cmath>
#include <string>
#include <string_view>

namespace
{
constexpr auto SAMPLE_INTERVAL = std::chrono::seconds(1);
// Longer gaps mean the overlay was hidden, so the history would have a hole
constexpr auto MAX_SAMPLE_GAP = std::chrono::seconds(3);
// Between the samples of the Threads and Cores lines, see DebugThreadUsage.cpp
constexpr auto SAMPLE_PHASE = std::chrono::milliseconds(200);
constexpr size_t HISTORY_SAMPLES = 60;

constexpr uint32_t COLOR_BACKDROP = 0xAA000000;
constexpr uint32_t COLOR_TRACK = 0x26FFFFFF;
constexpr uint32_t COLOR_TEXT = 0xFFE6E6E6;
constexpr uint32_t COLOR_LOW = 0xFF3DDC84;
constexpr uint32_t COLOR_MEDIUM = 0xFFFFB547;
constexpr uint32_t COLOR_HIGH = 0xFFE5484D;
constexpr uint32_t COLOR_LINE = 0xE6FFFFFF;
constexpr uint32_t COLOR_ZERO = 0x73FFFFFF;

// Sizes for a 1080 pixel high screen, as wide as the frame time graphic so their seconds line up
constexpr float MARGIN = 8.0f;
constexpr float PADDING = 12.0f;
constexpr float PLOT_WIDTH = 300.0f;
constexpr float PLOT_HEIGHT = 96.0f;
constexpr float TOTAL_WIDTH = 30.0f;
constexpr float FONT = 2.0f;

// The scale and colours when audio is resampled, which has no limit for corrections
constexpr float DEFAULT_LIMIT_MS = 50.0f;
// The plot goes this far beyond the limit
constexpr float RANGE = 1.5f;

//! 5x7 pixel glyphs, one row per entry, bit 4 is the left column
constexpr std::string_view GLYPH_CHARS = "0123456789+-/AVmsfixed";
constexpr int GLYPH_WIDTH = 5;
constexpr int GLYPH_HEIGHT = 7;
constexpr std::array<std::array<uint8_t, GLYPH_HEIGHT>, GLYPH_CHARS.size()> GLYPHS = {{
    {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E}, // 0
    {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E}, // 1
    {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F}, // 2
    {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E}, // 3
    {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02}, // 4
    {0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E}, // 5
    {0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E}, // 6
    {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08}, // 7
    {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, // 8
    {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C}, // 9
    {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00}, // +
    {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00}, // -
    {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10}, // /
    {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11}, // A
    {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04}, // V
    {0x00, 0x00, 0x1A, 0x15, 0x15, 0x15, 0x15}, // m
    {0x00, 0x00, 0x0F, 0x10, 0x0E, 0x01, 0x1E}, // s
    {0x06, 0x09, 0x08, 0x1C, 0x08, 0x08, 0x08}, // f
    {0x04, 0x00, 0x0C, 0x04, 0x04, 0x04, 0x0E}, // i
    {0x00, 0x00, 0x11, 0x0A, 0x04, 0x0A, 0x11}, // x
    {0x00, 0x00, 0x0E, 0x11, 0x1F, 0x10, 0x0E}, // e
    {0x01, 0x01, 0x0F, 0x11, 0x11, 0x11, 0x0F}, // d
}};
constexpr float LABEL_WIDTH = 3 * (GLYPH_WIDTH + 1) * FONT;

uint32_t Blend(uint32_t dst, uint32_t src)
{
  const uint32_t a = src >> 24;
  const uint32_t da = dst >> 24;
  const uint32_t outA = a + da * (255 - a) / 255;
  if (outA == 0)
    return 0;

  uint32_t out = outA << 24;
  for (int shift = 0; shift < 24; shift += 8)
  {
    const uint32_t s = (src >> shift) & 0xFF;
    const uint32_t d = (dst >> shift) & 0xFF;
    out |= ((s * a + d * da * (255 - a) / 255) / outA) << shift;
  }
  return out;
}

//! Up to half the limit is fine, from the limit on the player corrects its clock
uint32_t ErrorColor(float errorMs, float limitMs)
{
  const float error = std::abs(errorMs);
  if (error > limitMs)
    return COLOR_HIGH;
  return error > limitMs / 2 ? COLOR_MEDIUM : COLOR_LOW;
}
} // namespace

CDebugSyncGraph::CDebugSyncGraph(CDebugDrawThread& drawThread) : m_drawThread(drawThread)
{
}

CDebugSyncGraph::~CDebugSyncGraph()
{
  m_job.Wait();
}

void CDebugSyncGraph::Update(const DEBUG_INFO_AUDIO_SYNC& sync, Clock::time_point now)
{
  if (now < m_nextSample)
    return;

  using KODI::DEBUG_EVENTS::Graph;
  const uint8_t events = KODI::DEBUG_EVENTS::Take(Graph::AUDIO_SYNC) &
                         ~static_cast<uint8_t>(KODI::DEBUG_EVENTS::DIALOG);
  if (now - m_lastSample > MAX_SAMPLE_GAP)
  {
    // The first call only starts the first second
    m_history.clear();
    m_lastSample = now;
    m_nextSample = now + SAMPLE_PHASE;
    m_corrections = sync.corrections;
    return;
  }
  m_lastSample = now;
  m_nextSample = now + SAMPLE_INTERVAL;

  // A new stream counts from zero again
  const bool corrected = sync.corrections > m_corrections;
  m_corrections = sync.corrections;
  m_limitMs = sync.limitMs;
  // After a correction the error is near zero, so that second shows the one that was corrected
  m_history.push_back({corrected ? sync.correctedMs : sync.errorMs, corrected, events});
  if (m_history.size() > HISTORY_SAMPLES)
    m_history.erase(m_history.begin());
  m_changed = true;
}

CSize CDebugSyncGraph::Prepare(const CRect& view, float size, float maxScale, float maxHeight)
{
  m_redrew = false;
  if (m_history.empty() || view.IsEmpty())
    return {};

  constexpr float width = 4 * PADDING + LABEL_WIDTH + PLOT_WIDTH + TOTAL_WIDTH;
  constexpr float height = 2.5f * PADDING + GLYPH_HEIGHT * FONT + PLOT_HEIGHT;
  const float scale =
      std::min({maxScale > 0.0f ? maxScale : std::max(view.Height() / 1080.0f, 0.5f) * size,
                (view.Width() - 2 * MARGIN) / width, maxHeight / height});
  if (scale <= 0.0f)
    return {};
  const auto w = static_cast<unsigned int>(std::lround(width * scale));
  const auto h = static_cast<unsigned int>(std::lround(height * scale));

  // A finished drawing goes to the texture that isn't shown, unless the size changed since
  if (m_job.TakeDone() && m_drawing.width == m_width && m_drawing.height == m_height &&
      m_textures[0])
  {
    m_front = (m_front + 1) % m_textures.size();
    m_textures[m_front]->Update(m_width, m_height, m_width * 4, XB_FMT_A8R8G8B8,
                                reinterpret_cast<const unsigned char*>(m_pixels.data()), false);
    m_uploaded = true;
    m_redrew = true;
  }

  // The textures and pixels are only replaced while no drawing runs
  if ((w != m_width || h != m_height || !m_textures[0]) && !m_job.Busy())
  {
    m_width = w;
    m_height = h;
    m_uploaded = false;
    m_front = 0;
    m_changed = true;
    for (auto& texture : m_textures)
    {
      texture = CTexture::CreateTexture(w, h, XB_FMT_A8R8G8B8);
      if (!texture)
      {
        m_textures = {};
        return {};
      }
    }
  }
  if (!m_textures[m_front])
    return {};

  if (m_changed && !m_job.Busy() && w == m_width && h == m_height)
  {
    m_drawing = {m_history, m_limitMs, m_corrections, w, h, scale};
    m_job.Start(m_drawThread, [this] { Draw(); });
    m_changed = false;
  }
  return {static_cast<float>(w), static_cast<float>(h)};
}

void CDebugSyncGraph::RenderAt(const CPoint& position) const
{
  const auto& texture = m_textures[m_front];
  if (!texture || !m_uploaded)
    return;

  const CRect rect(position.x, position.y, position.x + static_cast<float>(m_width),
                   position.y + static_cast<float>(m_height));
  // The texture may be padded, e.g. to a power of two
  const CRect texCoords(
      0.0f, 0.0f, static_cast<float>(m_width) / static_cast<float>(texture->GetTextureWidth()),
      static_cast<float>(m_height) / static_cast<float>(texture->GetTextureHeight()));
  CGUITexture::DrawQuad(rect, 0xFFFFFFFF, texture.get(), &texCoords, -1.0f);
}

void CDebugSyncGraph::Reset()
{
  m_job.Wait();
  m_job.TakeDone();
  m_drawing = {};
  m_pixels = std::vector<uint32_t>();
  m_lastSample = {};
  m_nextSample = {};
  m_history = {};
  m_corrections = 0;
  m_changed = false;
  m_redrew = false;
  m_width = 0;
  m_height = 0;
  m_textures = {};
  m_front = 0;
  m_uploaded = false;
}

void CDebugSyncGraph::Draw()
{
  const auto& history = m_drawing.history;
  const float scale = m_drawing.scale;
  const int w = static_cast<int>(m_drawing.width);
  const int h = static_cast<int>(m_drawing.height);
  const auto px = [scale](float value) { return static_cast<int>(std::lround(value * scale)); };
  const int font = std::max(1, px(FONT));

  m_pixels.assign(static_cast<size_t>(w) * h, COLOR_BACKDROP);

  const auto fill = [&](int x1, int y1, int x2, int y2, uint32_t color)
  {
    for (int y = std::max(y1, 0); y < std::min(y2, h); ++y)
    {
      uint32_t* const row = m_pixels.data() + static_cast<size_t>(y) * w;
      for (int x = std::max(x1, 0); x < std::min(x2, w); ++x)
        row[x] = (color >> 24) == 0xFF ? color : Blend(row[x], color);
    }
  };
  const auto textWidth = [&](const std::string& text)
  { return static_cast<int>(text.size()) * (GLYPH_WIDTH + 1) * font - font; };
  const auto text = [&](int x, int y, const std::string& str)
  {
    for (const char c : str)
    {
      const auto glyph = GLYPH_CHARS.find(c);
      if (glyph != std::string_view::npos)
      {
        for (int row = 0; row < GLYPH_HEIGHT; ++row)
          for (int col = 0; col < GLYPH_WIDTH; ++col)
            if (GLYPHS[glyph][row] & (0x10 >> col))
              fill(x + col * font, y + row * font, x + (col + 1) * font, y + (row + 1) * font,
                   COLOR_TEXT);
      }
      x += (GLYPH_WIDTH + 1) * font;
    }
  };

  const int padding = px(PADDING);
  const int textHeight = GLYPH_HEIGHT * font;
  const int plotX = padding + px(LABEL_WIDTH) + padding;
  const int plotWidth = w - plotX - padding - px(TOTAL_WIDTH) - padding;
  const int top = padding + textHeight + padding / 2;
  const int bottom = h - padding;
  const int line = std::max(1, px(2.0f));

  const float limitMs = m_drawing.limitMs > 0.0f ? m_drawing.limitMs : DEFAULT_LIMIT_MS;
  const auto toY = [&](float ms)
  {
    const float share = std::clamp(ms / (RANGE * limitMs), -1.0f, 1.0f);
    return top + static_cast<int>(std::lround((bottom - top - line) * (1.0f - share) / 2));
  };
  // Newest sample at the right edge
  const auto sampleX = [&](size_t index)
  {
    return static_cast<int>(
        std::lround(static_cast<float>(index + HISTORY_SAMPLES - history.size()) *
                    static_cast<float>(plotWidth - 1) / (HISTORY_SAMPLES - 1)));
  };

  // What the newest measurement was and how often the player corrected its clock
  const auto latest = std::find_if(history.rbegin(), history.rend(),
                                   [](const Sample& sample) { return sample.errorMs.has_value(); });
  text(padding, padding,
       latest == history.rend() ? "A/V -"
                                : StringUtils::Format("A/V {:+.0f} ms", *latest->errorMs));
  const std::string corrections = StringUtils::Format("{} fixed", m_drawing.corrections);
  text(w - padding - textWidth(corrections), padding, corrections);

  fill(plotX, top, plotX + plotWidth, bottom, COLOR_TRACK);
  fill(plotX, toY(0.0f), plotX + plotWidth, toY(0.0f) + std::max(1, px(1.0f)), COLOR_ZERO);
  const auto label = [&](float ms, const std::string& value)
  {
    text(plotX - padding / 2 - textWidth(value),
         std::clamp(toY(ms) - textHeight / 2, top, bottom - textHeight), value);
  };
  label(0.0f, "0");
  if (m_drawing.limitMs > 0.0f)
  {
    for (const float limit : {limitMs, -limitMs})
    {
      const int dash = std::max(1, px(6.0f));
      const int gap = std::max(1, px(4.0f));
      for (int x = 0; x < plotWidth; x += dash + gap)
        fill(plotX + x, toY(limit), plotX + std::min(x + dash, plotWidth),
             toY(limit) + std::max(1, px(1.5f)), COLOR_LINE);
      label(limit, StringUtils::Format("{:+.0f}", limit));
    }
  }

  // Corrections and events through the second they happened in, below the curve
  for (size_t i = 0; i < history.size(); ++i)
  {
    if (!history[i].corrected && !history[i].events)
      continue;
    const int x = plotX + std::min(sampleX(i), plotWidth - line);
    fill(x, top, x + line, bottom,
         history[i].corrected ? COLOR_HIGH : KODI::DEBUG_EVENTS::Color(history[i].events));
  }

  for (size_t i = 0; i < history.size(); ++i)
  {
    if (!history[i].errorMs)
      continue;
    const float to = *history[i].errorMs;
    // The curve starts over where nothing was measured
    const bool joined = i > 0 && history[i - 1].errorMs;
    const float from = joined ? *history[i - 1].errorMs : to;
    const int x2 = sampleX(i);
    const int x1 = joined ? sampleX(i - 1) : x2;
    int previousY = toY(from);
    for (int x = x1; x <= x2; ++x)
    {
      const float ms =
          x2 > x1 ? from + (to - from) * static_cast<float>(x - x1) / static_cast<float>(x2 - x1)
                  : to;
      const int y = toY(ms);
      fill(plotX + x, std::min(previousY, y), plotX + x + 1, std::max(previousY, y) + line,
           ErrorColor(ms, limitMs));
      previousY = y;
    }
  }
}
