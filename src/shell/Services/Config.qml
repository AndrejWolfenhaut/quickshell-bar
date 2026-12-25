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

pragma Singleton

import Quickshell



Singleton {
    //
    // Bar
    //

    readonly property list<string> barMonitors: ['DP-1']

    readonly property real barHeight: 30

    readonly property real barExternalXSpacing: 20
    readonly property real barBottomYSpacing: 10

    readonly property real barInternalXSpacing: 10

    //
    // Modules (General)
    //

    readonly property real moduleBorderWidth: 2
    readonly property real moduleBorderRadius: barHeight / 2

    readonly property real moduleExternalXSpacing: 15
    readonly property real moduleExternalYSpacing: 0.4 * moduleExternalXSpacing
    
    readonly property real moduleInternalXSpacing: 10

    //
    // Audio Module
    //

    readonly property var audioModule: ({
        beatAnimation: {
            dancingAnimations: {
                happy: ['(~^∇^ )~', '~( ^∇^~)'],
                chill: ['(~‾⌣‾)~', '~(‾⌣‾)~', '~(‾⌣‾~)', '~(‾⌣‾)~']
            },
            sleepingAnimation: [
                '(◡‿◡) Zzz',
                '(◡‿◡) Zzz',
                '(◡‿◡) zZz',
                '(◡‿◡) zZz',
                '(◡‿◡) zzZ',
                '(◡‿◡) zzZ'
            ]
        },
        visualization: {
            barWidth: 12
        }
    })

    //
    // Volume module
    //

    readonly property var volumeModule: ({
        sinkVolumeThresholds: {
            silent: 0.0,
            quiet: 0.25,
            medium: 0.75,
            loud: 1.0
        },
        sinkVolumeIcons: {
            muted: '',
            silent: '',
            quiet: '',
            medium: '',
            loud: ''
        },

        sourceVolumeThresholds: {
            silent: 0.0,
            quiet: 0.25,
            medium: 0.75,
            loud: 1.0
        },
        sourceVolumeIcons: {
            muted: '',
            silent: '',
            quiet: '',
            medium: '',
            loud: ''
        }
    })
}
