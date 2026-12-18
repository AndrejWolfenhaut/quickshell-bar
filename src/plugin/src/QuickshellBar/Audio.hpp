/****************
*
* quickshell-bar - A simple desktop bar built with Quickshell that I'm developing mostly for myself :)
* Copyright (C) 2026 The caelestia-shell contributors (see caelestia-shell-contributors.txt), Andrej Wolfenhaut <andrejwolfenhaut@gmail.com>
* 
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
* 
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
* GNU General Public License for more details.
* 
* You should have received a copy of the GNU General Public License
* along with this program. If not, see <http://www.gnu.org/licenses/>.
*
* Some code is reused from the caelestia-shell project (https://github.com/caelestia-dots/shell).
* In the following section of every source file, the relevant reused code and/or ideas is/are described in best effort.
* If there are none, this comment ends here.
*
****************/

#ifndef QUICKSHELL_BAR_AUDIO_HPP
#define QUICKSHELL_BAR_AUDIO_HPP

#include <cstdio>
#include <cstring>

/****************
*
* Copyright (c) 2018 Erik Rigtorp <erik@rigtorp.se>
* 
* Permission is hereby granted, free of charge, to any person obtaining a copy
* of this software and associated documentation files (the "Software"), to deal
* in the Software without restriction, including without limitation the rights
* to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
* copies of the Software, and to permit persons to whom the Software is
* furnished to do so, subject to the following conditions:
* 
* The above copyright notice and this permission notice shall be included in all
* copies or substantial portions of the Software.
* 
* THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
* IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
* FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
* AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
* LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
* OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
* SOFTWARE.
*
****************/
#include <rigtorp/SPSCQueue.h>

#include <QtTypes>



#define AUDIO_DEBUG_ENABLED

#ifdef AUDIO_DEBUG_ENABLED

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wgnu-zero-variadic-macro-arguments"
#define AUDIO_DEBUG(format, ...) std::printf("[Audio Debug at %s:%d] " format "\n", std::strrchr(__FILE__, '/') ? std::strrchr(__FILE__, '/') + 1 : __FILE__, __LINE__, ##__VA_ARGS__)
#pragma clang diagnostic pop

#else

#define AUDIO_DEBUG(format, ...)

#endif



typedef float AudioSample;
typedef rigtorp::SPSCQueue<AudioSample> AudioSampleQueue;

namespace Audio {

    constexpr inline quint32 cx_sampleRateHertz = 44100u;

    [[nodiscard]] qsizetype numSamplesForDurationMilliseconds(qint64 durationMilliseconds);
    [[nodiscard]] qint64 durationMillisecondsForNumSamples(qsizetype numSamples);

} // namespace Audio

#endif
