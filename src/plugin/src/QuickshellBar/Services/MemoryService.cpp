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

#include <QLoggingCategory>
#include <QFile>
#include <QRegularExpression>
#include <QtNumeric>

#include "MemoryService.hpp"



namespace QuickshellBar::Services {

namespace {

Q_LOGGING_CATEGORY(memoryService, "QuickshellBar.Services.MemoryService")

} // namespace

using namespace Qt::StringLiterals;

MemoryService::MemoryService(QObject *const parent) : TickingService(parent),
m_totalBytes(0ll),
m_usedBytes(0ll),
m_usedPercent(static_cast<qreal>(0.0)),
m_availableBytes(0ll),
m_availablePercent(static_cast<qreal>(0.0)) {}

qsizetype MemoryService::totalBytes() const {
    return m_totalBytes;
}

qsizetype MemoryService::usedBytes() const {
    return m_usedBytes;
}

qreal MemoryService::usedPercent() const {
    return m_usedPercent;
}

qsizetype MemoryService::avaialbleBytes() const {
    return m_availableBytes;
}

qreal MemoryService::availablePercent() const {
    return m_availablePercent;
}

void MemoryService::tick() {
    sourceUsage();
}

void MemoryService::sourceUsage() {
    QFile originFile(u"/proc/meminfo"_s);
    if (!originFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qCWarning(memoryService) << "Could not open /proc/meminfo! Disabling relative usage...";
        return;
    }
    const QString originText = QString::fromLatin1(originFile.readAll());
    originFile.close();

    const qsizetype totalBytes = parseValue(originText, u"MemTotal"_s);
    const qsizetype availableBytes = parseValue(originText, u"MemAvailable"_s);

    if (totalBytes < 0ll) {
        qCWarning(memoryService) << "Could not source total memory size! Aborting usage calculation...";
        return;
    }
    else if (totalBytes == 0ll) {
        qCWarning(memoryService) << "Total memory size is reported as zero! Aborting usage calculation...";
        return;
    }
    else if (availableBytes < 0ll) {
        qCWarning(memoryService) << "Could not source available memory size! Aborting usage calculation...";
        return;
    }
    else if (availableBytes == 0ll) {
        qCWarning(memoryService) << "Available memory is reported as zero! Aborting usage calculation...";
        return;
    }
    else if (totalBytes < availableBytes) {
        qCWarning(memoryService) << "Total memory size is reported as less than available memory size! Aborting usage calculation...";
        return;
    }

    const qsizetype usedBytes = totalBytes - availableBytes;
    const qreal usedPercent = static_cast<qreal>(100.0) * (static_cast<qreal>(usedBytes) / static_cast<qreal>(totalBytes));
    const qreal availablePercent = static_cast<qreal>(100.0) * (static_cast<qreal>(availableBytes) / static_cast<qreal>(totalBytes));

    if (m_totalBytes != totalBytes) {
        m_totalBytes = totalBytes;
        emit totalBytesChanged();
    }
    if (m_usedBytes != usedBytes) {
        m_usedBytes = usedBytes;
        emit usedBytesChanged();
    }
    if (!qFuzzyCompare(m_usedPercent + static_cast<qreal>(1.0), usedPercent + static_cast<qreal>(1.0))) {
        m_usedPercent = usedPercent;
        emit usedPercentChanged();
    }
    if (m_availableBytes != availableBytes) {
        m_availableBytes = availableBytes;
        emit availableBytesChanged();
    }
    if (!qFuzzyCompare(m_availablePercent + static_cast<qreal>(1.0), availablePercent + static_cast<qreal>(1.0))) {
        m_availablePercent = availablePercent;
        emit availablePercentChanged();
    }
}

qsizetype MemoryService::parseValue(const QString originText, const QString key) {
    const QRegularExpression keyValueRegex(
        u"^"_s + key +  u":[\\t ]*(\\d+)[\\t ]*kB$"_s,
        QRegularExpression::MultilineOption
    );
    const QRegularExpressionMatch keyValueRegexMatch = keyValueRegex.match(originText);
    if (!keyValueRegexMatch.hasMatch()) {
        qCWarning(memoryService)
            << "Key \""
            << key
            << "\" not found in /proc/meminfo!";
        return -1ll;
    }

    bool valueOK = false;
    const qsizetype value = keyValueRegexMatch.captured(1).toLongLong(&valueOK) << 10;
    if (!valueOK || value < 0ll) {
        qCWarning(memoryService)
            << "Value for key \""
            << key
            << "\" in /proc/meminfo is malformed!";
        return -1ll;
    }

    return value;
}

} // namespace QuickshellBar::Services