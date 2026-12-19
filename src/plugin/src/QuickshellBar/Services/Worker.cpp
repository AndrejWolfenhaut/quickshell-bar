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
* - from plugin/src/Caelestia/Services/audioprovider.cpp
*   - Base idea for worker management (based on management of BeatProcessor, generalized)
*
****************/

#include <iostream>

#include <QLoggingCategory>
#include <QCoreApplication>

#include "Worker.hpp"



namespace QuickshellBar::Services {

namespace {

Q_LOGGING_CATEGORY(worker, "QuickshellBar.Services.Worker")

} // namespace

Worker::Worker() : QObject(nullptr),
m_thread(nullptr),
m_isInterruptionRequested{false} {}

Worker::~Worker() {
    if (isRunning()) {
        qCWarning(worker) << "Warning: tried to destroy still running worker!";
    }
}

void Worker::start() {
    if (isRunning()) {
        return;
    }

    m_thread = new QThread();
    m_thread->start();

    moveToThread(m_thread);

    setInterruptionRequested(false);
    QMetaObject::invokeMethod(this, &Worker::startRunning, Qt::QueuedConnection);
}

void Worker::stop() {
    if (!isRunning()) {
        return;
    }

    setInterruptionRequested(true);
    QMetaObject::invokeMethod(this, &Worker::stopRunningAndMoveToMainThread, Qt::BlockingQueuedConnection);

    m_thread->quit();
    m_thread->wait();
    m_thread->deleteLater();
    m_thread = nullptr;
}

bool Worker::isRunning() const {
    return m_thread != nullptr;
}

void Worker::stopRunningAndMoveToMainThread() {
    stopRunning();
    moveToThread(QCoreApplication::instance()->thread());
}

void Worker::setInterruptionRequested(const bool isInterruptionRequested) {
    m_isInterruptionRequested.store(isInterruptionRequested, std::memory_order_release);
}

bool Worker::isInterruptionRequested() const {
    return m_isInterruptionRequested.load(std::memory_order_acquire);
}

void Worker::doWhileNotRunning(const std::function<void()> &action) {
    const bool wasRunning = isRunning();
    if (wasRunning) {
        stop();
    }

    action();
    
    if (wasRunning) {
        start();
    }
}

} // namespace QuickshellBar::Services
