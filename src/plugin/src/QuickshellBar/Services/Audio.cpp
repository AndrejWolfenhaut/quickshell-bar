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

#include <cmath>

#include "Audio.hpp"



namespace QuickshellBar::Services::Audio {

qsizetype numSamplesForDurationMilliseconds(const qint64 durationMilliseconds) {
    return static_cast<qsizetype>(std::ceil(static_cast<double>(durationMilliseconds) * (static_cast<double>(cx_sampleRateHertz) / 1000.0)));
}

qint64 durationMillisecondsForNumSamples(const qsizetype numSamples) {
    return static_cast<qint64>(std::floor(1000.0 * (static_cast<double>(numSamples) / static_cast<double>(cx_sampleRateHertz))));
}

} // namespace QuickshellBar::Services::Audio
