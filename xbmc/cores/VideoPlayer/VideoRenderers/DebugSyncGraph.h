/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "DebugDrawThread.h"
#include "utils/Geometry.h"

#include <array>
#include <chrono>
#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

class CTexture;
struct DEBUG_INFO_AUDIO_SYNC;

/*!
 * \brief How far the audio was ahead of the player's clock over the last minute, with the limit
 * from which the player corrects its clock and a mark for each correction.
 */
class CDebugSyncGraph
{
public:
  using Clock = std::chrono::steady_clock;

  explicit CDebugSyncGraph(CDebugDrawThread& drawThread);
  ~CDebugSyncGraph();

  //! Take a sample if the last one is a second old. Call while the graphic is shown.
  void Update(const DEBUG_INFO_AUDIO_SYNC& sync, Clock::time_point now = Clock::now());
  //! Draw the graphic at size (1 = normal) on the draw thread if it changed, at most at maxScale (0
  //! for no limit) to line up with the graphics above, and at most maxHeight high, and upload it
  //! once drawn. Returns its size on screen, empty if there is nothing to show.
  CSize Prepare(const CRect& view, float size, float maxScale, float maxHeight);
  //! Whether the last Prepare() uploaded a newly drawn graphic
  bool Redrew() const { return m_redrew; }
  //! Show the prepared graphic with its top left corner at position
  void RenderAt(const CPoint& position) const;
  //! Free the samples, pixels and textures, e.g. when the overlay is closed
  void Reset();

private:
  struct Sample
  {
    std::optional<float> errorMs; //!< positive when the audio is ahead, empty if not measured
    bool corrected; //!< the player moved its clock in this second
    uint8_t events; //!< KODI::DEBUG_EVENTS in this second
  };
  //! What the draw thread draws from
  struct Drawing
  {
    std::vector<Sample> history;
    float limitMs{0.0f};
    int corrections{0};
    unsigned int width{0};
    unsigned int height{0};
    float scale{0.0f};
  };

  //! Runs on the draw thread, from m_drawing into m_pixels
  void Draw();

  CDebugDrawThread& m_drawThread;
  CDebugDrawJob m_job;
  // Owned by the running job, set before it starts
  Drawing m_drawing;
  std::vector<uint32_t> m_pixels;

  Clock::time_point m_lastSample;
  Clock::time_point m_nextSample;
  std::vector<Sample> m_history; //!< oldest first, at most one minute
  float m_limitMs{0.0f};
  int m_corrections{0};
  bool m_changed{false};
  bool m_redrew{false};

  unsigned int m_width{0};
  unsigned int m_height{0};
  std::array<std::unique_ptr<CTexture>, 2> m_textures;
  size_t m_front{0};
  bool m_uploaded{false}; //!< the front texture holds a drawn graphic
};
