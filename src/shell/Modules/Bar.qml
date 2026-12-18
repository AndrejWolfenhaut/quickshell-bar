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

import Quickshell
import QtQuick
import qs.Modules
import qs.Services
import QuickshellBar.Services



PanelWindow {
  anchors {
    bottom: true
    left: true
    right: true
  }

  implicitHeight: Math.max(...[barExternalSpacerLeft, moduleGroupLeft, moduleGroupRight, barExternalSpacerLeft].map((child) => child.implicitHeight))

  ServiceReference {
    id: audioTempoServiceReference
    service: AudioTempoService
  }

  Rectangle {
    id: barExternalSpacerLeft

    color: 'green'

    anchors.left: parent.left

    implicitWidth: Config.barExternalSpacing
    implicitHeight: Config.barHeight

    MouseArea {
      anchors.fill: parent

      onClicked: {
        console.log('Quitting...');
        Qt.quit()
      }
    }
  }

  ModuleGroup {
    id: moduleGroupLeft
  
    anchors.left: barExternalSpacerLeft.right
  }
  
  ModuleGroup {
    id: moduleGroupRight
  
    anchors.right: barExternalSpacerRight.left


    VolumeModule {
      moduleColor: 'red'
      moduleBorderColor: 'blue'
    }

    ClockModule {
      moduleColor: 'red'
      moduleBorderColor: 'blue'
    }

    Connections {
      target: AudioTempoService
      function onBeatDetected(beatTimePointMilliseconds, beatsPerMinute) {
        console.log(`Beat detected! (${beatTimePointMilliseconds.toFixed(3)}ms, ${beatsPerMinute.toFixed(3)}bpm)`)
      }
      function onAverageBeatsPerMinuteChanged() {
        console.log(`Average BPM changed! (${AudioTempoService.averageBeatsPerMinute.toFixed(3)}bpm)`)
      }
    }

    Timer {
      interval: 500
      running: false;
      repeat: true
      onTriggered: {
        console.log('Booping AudioTempoService...')
        if (audioTempoServiceReference.service === AudioTempoService) {
          audioTempoServiceReference.service = null
        }
        else {
          audioTempoServiceReference.service = AudioTempoService
        }
      }
    }
  }


  Rectangle {
    id: barExternalSpacerRight

    color: 'green'

    anchors.right: parent.right

    implicitWidth: Config.barExternalSpacing
    implicitHeight: Config.barHeight

    MouseArea {
      anchors.fill: parent

      onClicked: {
        console.log('Booping AudioTempoService manually...')
        if (audioTempoServiceReference.service === AudioTempoService) {
          audioTempoServiceReference.service = null
        }
        else {
          audioTempoServiceReference.service = AudioTempoService
        }
      }
    }
  }
}
