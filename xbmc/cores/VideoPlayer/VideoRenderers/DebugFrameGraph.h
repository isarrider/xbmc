/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "DebugInfo.h"
#include "utils/Geometry.h"

#include <array>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class CTexture;

/*!
 * \brief Plots the size of each video packet as a dot along the bottom of the
 * player debug overlay, one column per packet, plus a one second average.
 *
 * Column i always shows packet i modulo the width, also in scroll mode, which only
 * moves where the columns are drawn. So a new packet changes a few columns, and only
 * the rectangles of the texture that hold them are redrawn and uploaded again. The
 * graph alternates between two textures, so the GPU can still read the previous
 * frame while the next one is uploaded, and the rectangles a texture missed are
 * replayed when it is used again.
 */
class CDebugFrameGraph
{
public:
  CDebugFrameGraph();
  ~CDebugFrameGraph();

  void SetFrames(const DEBUG_INFO_FRAMES& frames);
  std::string GetLegend() const;
  //! Returns whether parts of the graph were drawn again and uploaded. Without update, new packets
  //! wait for a later call, unless the graph has to be drawn anew.
  bool Render(const CRect& view, bool update = true);
  //! The part of the last Render() spent drawing the pixels, the rest is mostly the upload
  std::chrono::nanoseconds DrawTime() const { return m_drawTime; }
  //! The time the thread actually ran while drawing, see KODI::DEBUG_FRAME_TIME::ThreadCpuTime()
  std::chrono::nanoseconds DrawCpuTime() const { return m_drawCpu; }
  //! How many texture rectangles the last Render() uploaded
  unsigned int UploadedRects() const { return m_uploadedRects; }
  //! How many bytes of texture data the last Render() uploaded
  size_t UploadedBytes() const { return m_uploadedBytes; }
  //! Free the frames, pixels and textures, e.g. when the overlay is closed
  void Reset();

private:
  //! Number of graph textures uploaded to in turn, so the GPU can still read the previous
  //! frame while the next one is uploaded. 3 also works and gives the driver more slack.
  static constexpr size_t BUFFER_COUNT = 2;

  struct Buffer
  {
    std::unique_ptr<CTexture> texture;
    //! Whether this buffer has been uploaded to the GPU at least once
    bool initialized{false};
    //! Columns drawn since this buffer was last uploaded, as inclusive [first, last] pairs
    std::vector<std::pair<int, int>> missed;
  };

  //! The second of video with the most data among the shown packets, marked in the graph
  struct Strongest
  {
    size_t end; //!< index of its last packet in m_frames.frames
    double sum; //!< its bytes
    double rate; //!< in Mb/s
    std::string label;
    int start; //!< column of its first packet
    int labelLeft; //!< column where its label starts, can be outside the texture
    int from; //!< first column of the marker and its label, can be outside the texture
    int to; //!< last column, from <= to
  };
  std::optional<Strongest> FindStrongest() const;

  //! Redraw columns x1 to x2, both included and x1 <= x2
  void Draw(
      int x1, int x2, double linearMax, double audioMax, const std::optional<Strongest>& strongest);
  void DrawChanged();
  //! Upload to the next buffer what it missed and the current changes, and make it the front
  unsigned int UploadChanged();
  //! Upload the given column intervals to one buffer, false if it had to upload everything
  bool UploadBuffer(Buffer& buffer, const std::vector<std::pair<int, int>>& intervals);
  unsigned int AverageWindow() const;
  size_t VisibleCount() const;
  double LinearMax() const;
  //! Upper end of the audio scale in Mb/s, 0 if there is no audio to show
  double AudioScaleMax() const;

  DEBUG_INFO_FRAMES m_frames;
  bool m_logScale{true};
  bool m_sweep{true};
  int m_heightPercent{35};
  int m_audioMode{0}; //!< 0 off, 1 overlay, 2 band
  bool m_redrawAll{true};

  uint64_t m_drawnCount{0}; //!< m_frames.count when the graph was last drawn
  std::chrono::nanoseconds m_drawTime{0};
  std::chrono::nanoseconds m_drawCpu{0};
  unsigned int m_uploadedRects{0};
  size_t m_uploadedBytes{0};
  //! Whether the first partial upload attempt was logged, so the log tells which path is used
  bool m_loggedUploadMode{false};
  double m_drawnLinearMax{0.0};
  double m_drawnAudioMax{0.0};
  //! The strongest second's last packet, counted like m_frames.count, and its marker's columns
  std::optional<uint64_t> m_drawnStrongestEnd;
  int m_drawnStrongestFrom{0};
  int m_drawnStrongestTo{0};

  unsigned int m_width{0};
  unsigned int m_height{0};
  std::vector<uint32_t> m_pixels;
  std::array<Buffer, BUFFER_COUNT> m_buffers;
  //! The buffer that holds the latest graph and is drawn
  size_t m_front{0};
  //! Columns drawn since the last upload, as inclusive [first, last] pairs
  std::vector<std::pair<int, int>> m_dirty;

  //! Cached AudioScaleMax() and FindStrongest() so GetLegend() and DrawChanged() don't scan twice
  mutable uint64_t m_audioMaxSerial{0};
  mutable unsigned int m_audioMaxWidth{0};
  mutable bool m_audioMaxSweep{true};
  mutable int m_audioMaxMode{-1};
  mutable bool m_audioMaxValid{false};
  mutable double m_cachedAudioMax{0.0};

  mutable uint64_t m_strongestSerial{0};
  mutable unsigned int m_strongestWidth{0};
  mutable bool m_strongestSweep{true};
  mutable bool m_strongestValid{false};
  mutable std::optional<Strongest> m_cachedStrongest;
};
