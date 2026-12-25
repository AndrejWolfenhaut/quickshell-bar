#################
#
# quickshell-bar - A simple desktop bar built with Quickshell that I'm developing mostly for myself :)
# Copyright (C) 2026 The caelestia-shell contributors (see caelestia-shell-contributors.txt), Andrej Wolfenhaut <andrejwolfenhaut@gmail.com>
# 
# This program is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 3 of the License, or
# (at your option) any later version.
# 
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
# GNU General Public License for more details.
# 
# You should have received a copy of the GNU General Public License
# along with this program. If not, see <http://www.gnu.org/licenses/>.
#
# Some code is reused from the caelestia-shell project (https://github.com/caelestia-dots/shell).
# In the following section of every source file, the relevant reused code and/or ideas is/are described in best effort.
# If there are none, this comment ends here.
#
#################

qml_module(quickshell-bar-services
    URI QuickshellBar.Services
    INCLUDE_PREFIX services
    SOURCES
        Service.cpp
        ServiceReference.cpp
        TickingService.cpp
        Worker.cpp
        Audio.cpp
        AudioCapturingService.cpp
        AudioCapturingWorker.cpp
        AudioProcessingService.cpp
        AudioProcessingWorker.cpp
        AudioTempoService.cpp
        AudioTempoWorker.cpp
        AudioVisualizationService.cpp
        AudioVisualizationWorker.cpp
        MemoryService.cpp
        ProcessorService.cpp
        ProcessorState.cpp
        Sensors.cpp
    LIBRARIES
        quickshell-bar-utils
        PkgConfig::Pipewire
        PkgConfig::Aubio
        PkgConfig::Cava
        Sensors::Sensors
)
