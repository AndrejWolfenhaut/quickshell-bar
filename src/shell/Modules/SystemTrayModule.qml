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
