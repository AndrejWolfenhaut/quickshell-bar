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
import Quickshell
import qs.Modules
import qs.Services



Variants {
  model: Quickshell.screens.filter((screen) => Config.barMonitors.includes(screen.name))

  delegate: Component {
    PanelWindow {
      required property var modelData
      
      anchors {
        bottom: true
        left: true
        right: true
      }
      margins.bottom: Config.barBottomYSpacing
      implicitHeight: Math.max(...[moduleGroupLeft, moduleGroupRight].map((child) => child.implicitHeight))

      color: 'transparent'

      screen: modelData
      surfaceFormat.opaque: false

      Spacer {
        id: barExternalSpacerLeft

        anchors.left: parent.left
      }

      ModuleGroup {
        id: moduleGroupLeft
      
        anchors.left: barExternalSpacerLeft.right

        ProcessorModule {
          moduleColor: 'red'
          moduleBorderColor: 'blue'
        }

        MemoryModule {
          moduleColor: 'red'
          moduleBorderColor: 'blue'
        }
      }
      
      ModuleGroup {
        id: moduleGroupRight
      
        anchors.right: barExternalSpacerRight.left

        AudioModule {
          moduleColor: 'red'
          moduleBorderColor: 'blue'
        }

        VolumeModule {
          moduleColor: 'red'
          moduleBorderColor: 'blue'
        }

        SystemTrayModule {
          moduleColor: 'red'
          moduleBorderColor: 'blue'
        }

        ClockModule {
          moduleColor: 'red'
          moduleBorderColor: 'blue'
        }
      }

      Spacer {
        id: barExternalSpacerRight

        anchors.right: parent.right

        // DEBUG
        MouseArea {
          anchors.fill: parent

          onClicked: {
            Qt.quit()
          }
        }
      }
    }
  }
}
