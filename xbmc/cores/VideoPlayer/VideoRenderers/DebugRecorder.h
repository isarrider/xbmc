/*
 *  Copyright (C) 2026 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include "DebugFrameTime.h"
#include "DebugSession.h"
#include "threads/CriticalSection.h"
#include "threads/Event.h"
#include "threads/Thread.h"

#include <chrono>
#include <deque>
#include <memory>
#include <string>
#include <variant>
#include <vector>

namespace XFILE
{
class CFile;
}

/*!
 * \brief Records every rendered frame and once a second the system state to a CSV file, while
 * the player debug overlay is shown, to find the cause of slow frames afterwards.
 *
 * The file goes next to the video, or to special://temp/ where that can't be written. The render
 * thread only collects compact entries. A thread of its own formats and writes them once a
 * minute, when the overlay is closed and when playback stops, so the render thread never waits
 * for the disk or the network.
 *
 * All functions except the destructor must be called from the render thread.
 */
class CDebugRecorder : private CThread
{
public:
  CDebugRecorder();
  ~CDebugRecorder() override;

  /*!
   * \brief Start recording, or continue in the same file if this file was recorded before in this
   * playback.
   * \param mediaPath the video being played, the file is written next to it
   * \param header lines written once at the top of the file, without the leading "# "
   */
  void Start(const std::string& mediaPath, const std::vector<std::string>& header);
  //! Write what was recorded and wait for Start(), e.g. when the overlay is closed
  void Pause();
  //! Write what was recorded and close the file, e.g. when playback stopped
  void Stop();
  bool IsRecording() const { return m_recording; }
  //! Collect the frames recorded since the last call, and write once a minute
  void Update();
  //! Once a second: values as "name=value", written as one row
  //! second: the same for the summary, which is written when the file is closed
  void AddSecond(const std::vector<std::string>& values, const CDebugSession::Second& second);
  //! A line of its own, e.g. when a setting changed
  void AddNote(const std::string& note);

private:
  using Entry = std::variant<KODI::DEBUG_FRAME_TIME::FrameRecord, std::string>;
  //! What the render thread hands to the writer
  struct Batch
  {
    std::string target; //!< the file next to the video, empty if it can't be written there
    std::string fallback; //!< in special://temp/
    std::vector<std::string> header;
    std::chrono::steady_clock::time_point start; //!< of the recording, t_ms is counted from here
    std::vector<Entry> entries;
    bool close{false};
  };

  void Process() override;
  //! Hand the collected entries to the writer
  void Dump(bool close);
  void WriteQueued();
  //! Open the target or the fallback, and write the header
  bool Open(const Batch& batch);
  std::string Format(const Batch& batch) const;

  // Render thread
  bool m_recording{false};
  bool m_session{false}; //!< a file was started in this playback and not closed yet
  std::string m_mediaPath;
  Batch m_current;
  CDebugSession m_summary;
  std::chrono::steady_clock::time_point m_lastDump;

  // Shared with the writer
  CCriticalSection m_section;
  CEvent m_wake;
  std::deque<Batch> m_queue;

  // Writer thread
  std::unique_ptr<XFILE::CFile> m_file;
  //! The session the open file belongs to, also kept when opening failed, so it is tried once
  std::string m_openTarget;
};
