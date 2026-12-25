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
import Quickshell.Services.SystemTray
import qs.Services



Module {
    id: systemTrayModule

    implicitWidth: systemTrayRow.implicitWidth + 2 * Config.moduleExternalXSpacing

    Row {
        id: systemTrayRow

        spacing: Config.moduleInternalXSpacing
        anchors.centerIn: systemTrayModule

        Repeater {
            model: SystemTray.items
            
            Image {
                required property var modelData
                
                readonly property int systemTrayEntryIndex: Positioner.index

                width: Config.barHeight - Config.moduleExternalYSpacing
                height: width
                
                source: modelData.icon
                mipmap: true

                MouseArea {
                    anchors.fill: parent

                    acceptedButtons: Qt.LeftButton | Qt.MiddleButton | Qt.RightButton
                    onClicked: mouseEvent => {
                        const systemTrayEntry = parent.modelData
                        const systemTrayEntryIndex = parent.systemTrayEntryIndex

                        switch (mouseEvent.button) {
                            case Qt.LeftButton:
                                if (!systemTrayEntry.onlyMenu) {
                                    systemTrayEntry.activate()
                                }
                                break;
                            case Qt.MiddleButton:
                                if (!systemTrayEntry.onlyMenu) {
                                    systemTrayEntry.secondaryActivate()
                                }
                                break;
                            case Qt.RightButton:
                                if (systemTrayEntry.hasMenu) {
                                    const platformMenuRelativeX = (
                                        mapToGlobal(0, 0).x -
                                        systemTrayEntryIndex * (parent.width + Config.moduleInternalXSpacing) -
                                        Config.moduleExternalXSpacing -
                                        Config.moduleBorderWidth
                                    )
                                    const platformMenuRelativeY = -10

                                    systemTrayEntry.display(QsWindow.window, platformMenuRelativeX, platformMenuRelativeY)
                                }
                                break;
                            default:
                                break;
                        }
                    }
                }
            }
        }
    }
}
