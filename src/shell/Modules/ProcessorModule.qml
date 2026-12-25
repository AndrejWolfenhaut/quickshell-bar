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
    id: processorModule

    implicitWidth: (
        Config.moduleExternalXSpacing +
        processorModuleUsageText.implicitWidth +
        Config.moduleInternalXSpacing +
        processorModuleTemperatureText.implicitWidth +
        Config.moduleExternalXSpacing
    )

    Text {
        id: processorModuleUsageText

        anchors.left: processorModule.left
        anchors.leftMargin: Config.moduleExternalXSpacing
        anchors.verticalCenter: processorModule.verticalCenter

        text: ` ${Math.round(ProcessorService.cpuState.usedPercent)}%`
    }

    Text {
        id: processorModuleTemperatureText

        anchors.right: processorModule.right
        anchors.rightMargin: Config.moduleExternalXSpacing
        anchors.verticalCenter: processorModule.verticalCenter

        text: `${Math.round(ProcessorService.cpuTemperature)}°C`
    }

    ServiceReference {
        service: ProcessorService
    }
}
