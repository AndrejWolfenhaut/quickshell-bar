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
* - From plugin/src/Caelestia/Services/tickingservice.cpp
*   - Code for abstract ticking service
*
****************/

#include <chrono>
#include <iostream>

#include <QLoggingCategory>

#include "TickingService.hpp"



namespace QuickshellBar::Services {

namespace {

Q_LOGGING_CATEGORY(tickingService, "QuickshellBar.Services.TickingService")

} // namepsace

TickingService::TickingService(QObject *const parent, const qint64 intervalMilliseconds) : Service(parent),
m_timer(this),
m_intervalMilliseconds(std::max(intervalMilliseconds, 1ll)),
m_isRunning(false) {
    if (m_intervalMilliseconds != intervalMilliseconds) {
        qCWarning(tickingService)
            << "Could not initialize interval to requested value "
            << intervalMilliseconds
            << "ms! Fallback to "
            << m_intervalMilliseconds
            << "ms...";
    }

    m_timer.setTimerType(Qt::PreciseTimer);

    connect(&m_timer, &QTimer::timeout, this, &TickingService::tick);
}

qint64 TickingService::intervalMilliseconds() const {
    return m_intervalMilliseconds;
}

void TickingService::setIntervalMilliseconds(const qint64 intervalMilliseconds) {
    if (intervalMilliseconds <= 0ll) {
        qCWarning(tickingService)
            << "Could not set interval to requested value "
            << intervalMilliseconds
            << "ms! Ignoring...";
        return;
    }

    if (intervalMilliseconds == m_intervalMilliseconds) {
        return;
    }

    m_intervalMilliseconds = intervalMilliseconds;
    if (m_isRunning) {
        m_timer.start(std::chrono::milliseconds(m_intervalMilliseconds));
    }

    emit intervalMillisecondsChanged();
}

void TickingService::start() {
    m_isRunning = true;
    m_timer.start(std::chrono::milliseconds(m_intervalMilliseconds));

    // Tick once immediately
    tick();
}

void TickingService::stop() {
    m_timer.stop();
    m_isRunning = false;
}

} // namespace QuickshellBar::Services
