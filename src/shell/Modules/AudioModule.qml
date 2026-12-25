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

import QtQuick
import QuickshellBar.Services
import qs.Services



Module {
    id: audioModule

    implicitWidth: (
        Config.moduleExternalXSpacing +
        audioModuleAnimationText.implicitWidth +
        Config.moduleInternalXSpacing +
        audioModuleVisualizationRow.implicitWidth +
        Config.moduleExternalXSpacing
    )

    Text {
        id: audioModuleAnimationText

        readonly property var animations: ({
            dancingHappy: {
                frames: ['(~^∇^ )~', '~( ^∇^~)'],
                state: 0
            },
            dancingChill: {
                frames: ['(~‾⌣‾)~', '~(‾⌣‾)~', '~(‾⌣‾~)', '~(‾⌣‾)~'],
                state: 0
            },
            sleeping: {
                frames: ['(◡‿◡) Zzz', '(◡‿◡) Zzz', '(◡‿◡) zZz', '(◡‿◡) zZz', '(◡‿◡) zzZ', '(◡‿◡) zzZ'],
                state: 0
            },
            confused: {
                frames: ['(°⌢°) ?'],
                state: 0
            }
        })

        property bool silenceInitial: true
        property int silenceNumConsecutiveTicks: 0

        property list<string> dancingMoods: Object
            .keys(animations)
            .filter((animationName) => animationName.startsWith('dancing'))
            .map((animationName) => animationName.replace(/^dancing/, ''))
        property string dancingMood: dancingMoods[0]

        anchors.left: audioModule.left
        anchors.leftMargin: Config.moduleExternalXSpacing
        anchors.verticalCenter: audioModule.verticalCenter

        function animate(animationName: string): void {
            const animation = animations[animationName]

            text = animation.frames[animation.state]
            animation.state = animation.state < animation.frames.length - 1 ? animation.state + 1 : 0
        }

        function silenceTick(): void {
            silenceNumConsecutiveTicks++

            if (silenceInitial || silenceNumConsecutiveTicks > 10) {
                animate('sleeping')
            }
            else if (silenceNumConsecutiveTicks > 3) {
                animate('confused')
            }
        }

        function beatTick(): void {
            silenceNumConsecutiveTicks = 0
            silenceInitial = false

            const getRandomIntZeroBased = (max) => Math.floor(Math.random() * max)
            const getRandomIntOneBased = (max) => getRandomIntZeroBased(max - 1) + 1

            if (getRandomIntOneBased(100) <= 5) {
                dancingMood = dancingMoods[getRandomIntZeroBased(dancingMoods.length)]
            }

            animate(`dancing${dancingMood}`)
        }

        Timer {
            interval: 500
            running: true
            repeat: true

            onTriggered: {
                audioModuleAnimationText.silenceTick()
            }
        }

        Connections {
            target: AudioTempoService
            
            function onBeatDetected(): void {
                audioModuleAnimationText.beatTick()
            }
        }
    }

    Row {
        id: audioModuleVisualizationRow

        anchors.right: audioModule.right
        anchors.rightMargin: Config.moduleExternalXSpacing
        anchors.verticalCenter: audioModule.verticalCenter

        Repeater {
            model: AudioVisualizationService.bars

            Text {
                required property var modelData

                readonly property real bar: modelData
                readonly property list<string> barCharacters: ['█', '▁', '▂', '▃', '▄', '▅', '▆', '▇', '█']
                readonly property int barCharacterIndex: {
                    const clamp = (x, min, max) => Math.min(max, Math.max(min, x))
                    return clamp(0, barCharacters.length - 1, Math.floor(clamp(bar, 0, 1) * barCharacters.length))
                }

                text: barCharacters[barCharacterIndex]
                color: barCharacterIndex === 0 ? 'transparent' : 'black' // TODO: Unify the colors
            }
        }
    }

    ServiceReference {
        service: AudioTempoService
    }

    ServiceReference {
        service: AudioVisualizationService
    }
}
