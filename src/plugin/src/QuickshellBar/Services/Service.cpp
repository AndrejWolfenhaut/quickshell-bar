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
* - From plugin/src/Caelestia/Services/service.cpp
*   - Code for abstract reference-counting service
*
****************/

#include <iostream>

#include <QLoggingCategory>

#include "Service.hpp"



namespace QuickshellBar::Services {

namespace {

Q_LOGGING_CATEGORY(services, "QuickshellBar.Services.Service")

} // namespace

Service::Service(QObject *const parent) : QObject(parent) {}

void Service::addServiceReference(const QObject *const serviceReference) {
    if (serviceReference == nullptr) {
        qCWarning(services) << "Could not add service reference: Service reference is NULL!";
        return;
    }
    if (m_serviceReferences.contains(serviceReference)) {
        qCWarning(services) << "Could not add service reference: Service reference already added!";
        return;
    }

    if (m_serviceReferences.isEmpty()) {
        start();
    }

    const QMetaObject::Connection connection = QObject::connect(serviceReference, &QObject::destroyed, [this](QObject *const serviceReference) -> void {
        removeServiceReference(serviceReference);
    });
    m_serviceReferences.insert(serviceReference, connection);
}

void Service::removeServiceReference(const QObject *const serviceReference) {
    if (serviceReference == nullptr) {
        qCWarning(services) << "Could not remove service reference: Service reference is NULL!";
        return;
    }
    if (!m_serviceReferences.contains(serviceReference)) {
        qCWarning(services) << "Could not add service reference: Service reference not added!";
        return;
    }

    const QMetaObject::Connection connection = m_serviceReferences.take(serviceReference);
    QObject::disconnect(connection);

    if (m_serviceReferences.isEmpty()) {
        stop();
    }
}

} // namespace QuickshellBar::Services
