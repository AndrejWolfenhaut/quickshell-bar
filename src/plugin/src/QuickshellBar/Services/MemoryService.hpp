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

#ifndef QUICKSHELL_BAR_MEMORY_SERVICE_HPP
#define QUICKSHELL_BAR_MEMORY_SERVICE_HPP

#include <QHash>
#include <QSet>
#include <QString>

#include <qqmlintegration.h>

#include "TickingService.hpp"



namespace QuickshellBar::Services {

class MemoryService : public TickingService {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(MemoryService)
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(qsizetype totalBytes READ totalBytes NOTIFY totalBytesChanged)
    Q_PROPERTY(qsizetype usedBytes READ usedBytes NOTIFY usedBytesChanged)
    Q_PROPERTY(qreal usedPercent READ usedPercent NOTIFY usedPercentChanged)
    Q_PROPERTY(qsizetype avaialbleBytes READ avaialbleBytes NOTIFY availableBytesChanged)
    Q_PROPERTY(qreal availablePercent READ availablePercent NOTIFY availablePercentChanged)

public:
    explicit MemoryService(QObject *parent = nullptr);
    virtual ~MemoryService() override = default;

    [[nodiscard]] qsizetype totalBytes() const;
    [[nodiscard]] qsizetype usedBytes() const;
    [[nodiscard]] qreal usedPercent() const;
    [[nodiscard]] qsizetype avaialbleBytes() const;
    [[nodiscard]] qreal availablePercent() const;

signals:
    void totalBytesChanged();
    void usedBytesChanged();
    void usedPercentChanged();
    void availableBytesChanged();
    void availablePercentChanged();

protected:
    void tick() override final;

private:
    static qsizetype parseValue(QString originText, QString key);

    qsizetype m_totalBytes;
    qsizetype m_usedBytes;
    qreal m_usedPercent;
    qsizetype m_availableBytes;
    qreal m_availablePercent;

    void sourceUsage();
};

} // namespace QuickshellBar::Services

#endif
