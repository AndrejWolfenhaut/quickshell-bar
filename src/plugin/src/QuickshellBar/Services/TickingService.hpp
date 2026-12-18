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
* - From plugin/src/Caelestia/Services/tickingservice.hpp
*   - Code for abstract ticking service
*
****************/

#ifndef QUICKSHELL_BAR_TICKING_SERVICE_HPP
#define QUICKSHELL_BAR_TICKING_SERVICE_HPP

#include <QTimer>

#include "Service.hpp"



namespace QuickshellBar::Services {

class TickingService : public Service {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(TickingService)

    Q_PROPERTY(qint64 intervalMilliseconds READ intervalMilliseconds WRITE setIntervalMilliseconds NOTIFY intervalMillisecondsChanged)

public:
    explicit TickingService(QObject *parent = nullptr, qint64 intervalMilliseconds = 1000ll);
    virtual ~TickingService() override = default;

    [[nodiscard]] qint64 intervalMilliseconds() const;
    void setIntervalMilliseconds(qint64 intervalMilliseconds);

signals:
    void intervalMillisecondsChanged();

protected slots:
    virtual void tick() = 0;

private:
    QTimer m_timer;

    // TODO: Source file headers
    qint64 m_intervalMilliseconds;

    bool m_isRunning;
    
    void start() override final;
    void stop() override final;
};

} // namespace QuickshellBar::Services

#endif
