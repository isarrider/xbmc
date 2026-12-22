/*
 *  Copyright (C) 2005-2021 Team Kodi
 *  This file is part of Kodi - https://kodi.tv
 *
 *  SPDX-License-Identifier: GPL-2.0-or-later
 *  See LICENSES/README.md for more information.
 */

#pragma once

#include <chrono>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

struct DEBUG_INFO_AUDIO_SYNC
{
  //! How far the audio is ahead of the player's clock, averaged over about a second, empty if not
  //! measured
  std::optional<float> errorMs;
  float limitMs{0.0f}; //!< the error the player corrects its clock from, 0 if it doesn't
  int corrections{0}; //!< since the audio stream was opened
  float correctedMs{0.0f}; //!< the error of the last correction
};

//! The speeds are in bytes per second and 0 if not known
struct DEBUG_INFO_NETWORK
{
  bool cached{false}; //!< the file is read through a file cache, without one nothing is known
  double rate{0.0}; //!< the source's speed in the last measurement
  double lowestRate{0.0}; //!< in the last seconds
  double fileRate{0.0}; //!< the file's average
  double stalledSeconds{0.0}; //!< without data although the cache has room
};

struct DEBUG_INFO_PLAYER
{
  std::string audio;
  std::string video;
  std::string player;
  std::string audioOutput; //!< what goes to the audio device, empty without audio
  std::string vsync;
  std::string contentGeometry; //!< served rect, source and live gate state; empty without video
  std::string cadence; //!< refreshes per picture against the expected pattern, empty if unknown
  std::string decoder; //!< the video decoder and the wait for it per picture, empty without video
  std::string hdr; //!< the HDR format and where it goes, two lines, empty without video
  std::string network; //!< the source's speed, empty without a file cache
  DEBUG_INFO_NETWORK networkState;
  //! The Video Debug Info's lines, separated by newlines, only filled when its line is shown
  std::string renderer;
  // For the debug recorder
  int64_t cacheBytes{0}; //!< read ahead of the current position
  double cacheLevel{0.0}; //!< 0 to 1
  double cacheTime{0.0}; //!< seconds of playback in the cache
  uint32_t readRate{0}; //!< average read rate in bytes per second, 0 if not known
  DEBUG_INFO_AUDIO_SYNC audioSync;
  // For the network line
  uint64_t sourceBytes{0}; //!< read from the file's source, 0 without a file cache
  std::chrono::nanoseconds sourceReadTime{0}; //!< spent in those reads
  double fileRate{0.0}; //!< the file's average in bytes per second, 0 if not known
  bool cacheFull{false}; //!< or read to the end of the file
};

struct DEBUG_INFO_VIDEO
{
  std::string videoSource;
  std::string metaPrim;
  std::string metaLight;
  std::string shader;
  std::string render;
};

struct DEBUG_INFO_RENDER
{
  std::string renderFlags;
  std::string videoOutput;
};

constexpr unsigned int DEBUG_INFO_FRAMES_MAX = 3840;

struct DEBUG_INFO_FRAME
{
  uint32_t size;
  char type; //!< 'I', 'P', 'B', or 0 if unknown
  uint8_t events; //!< KODI::DEBUG_EVENTS raised since the previous packet
  double time; //!< decode time stamp in seconds, NAN if unknown
};

struct DEBUG_INFO_FRAMES
{
  std::vector<DEBUG_INFO_FRAME> frames; //!< most recent video packets, oldest first
  uint64_t count{0}; //!< packets since the video codec was opened
  uint64_t serial{0}; //!< changes whenever frames changes
  float fps{0.0f};
  //! Audio bitrate in Mb/s over the second up to each frame, NAN where unknown
  std::vector<float> audioRates;
};
