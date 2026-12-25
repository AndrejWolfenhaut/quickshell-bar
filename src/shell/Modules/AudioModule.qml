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
        audioModuleBeatAnimationText.implicitWidth +
        (AudioCapturingService.isAudioPlaying ? Config.moduleInternalXSpacing + audioModuleVisualizationRow.implicitWidth : 0) +
        Config.moduleExternalXSpacing
    )

    Text {
        id: audioModuleBeatAnimationText

        readonly property var animations: {
            let animations = {}

            for (const dancingMood of Object.keys(Config.audioModule.beatAnimation.dancingAnimations)) {
                animations[`dancing_${dancingMood}`] = {
                    frames: Config.audioModule.beatAnimation.dancingAnimations[dancingMood],
                    state: 0
                }
            }

            animations.sleeping = {
                frames: Config.audioModule.beatAnimation.sleepingAnimation,
                state: 0
            }

            return animations
        }

        property bool silenceInitial: true
        property int silenceNumConsecutiveTicks: 0

        property list<string> dancingMoods: Object.keys(Config.audioModule.beatAnimation.dancingAnimations)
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
            animate('sleeping')
        }

        function beatTick(): void {
            silenceNumConsecutiveTicks = 0
            silenceInitial = false

            const getRandomIntZeroBased = (max) => Math.floor(Math.random() * max)
            const getRandomIntOneBased = (max) => getRandomIntZeroBased(max - 1) + 1

            if (getRandomIntOneBased(100) <= 5) {
                dancingMood = dancingMoods[getRandomIntZeroBased(dancingMoods.length)]
            }

            animate(`dancing_${dancingMood}`)
        }

        Timer {
            interval: 500
            running: !AudioCapturingService.isAudioPlaying
            repeat: true
            triggeredOnStart: true

            onTriggered: {
                audioModuleBeatAnimationText.silenceTick()
            }
        }

        Connections {
            target: AudioCapturingService
            
            function onIsAudioPlayingChanged(): void {
                if (AudioCapturingService.isAudioPlaying) {
                    audioModuleBeatAnimationText.beatTick()
                }
            }
        }

        Connections {
            target: AudioTempoService
            
            function onBeatDetected(): void {
                audioModuleBeatAnimationText.beatTick()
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

            Column {
                required property var modelData
                readonly property real barHeight: Config.barHeight - 2 * Config.moduleExternalYSpacing

                Rectangle {
                    width: Config.audioModule.visualization.barWidth
                    height: parent.barHeight - (parent.modelData * parent.barHeight)

                    visible: AudioCapturingService.isAudioPlaying

                    color: 'transparent'
                }

                Rectangle {
                    width: Config.audioModule.visualization.barWidth
                    height: parent.modelData * parent.barHeight

                    visible: AudioCapturingService.isAudioPlaying

                    color: 'black' // TODO: Unify colors
                }
            }
        }
    }

    ServiceReference {
        service: AudioCapturingService
    }

    ServiceReference {
        service: AudioTempoService
    }

    ServiceReference {
        service: AudioVisualizationService
    }
}
