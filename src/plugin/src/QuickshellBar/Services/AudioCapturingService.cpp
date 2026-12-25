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

#include "AudioCapturingService.hpp"



namespace QuickshellBar::Services {

bool AudioCapturingService::sm_isManagedByQMLEngine = false;

AudioCapturingService *AudioCapturingService::instance() {
    AUDIO_DEBUG("Audio capturing service instance accessed. Thread ID = %p, Is main thread? %s", QThread::currentThreadId(), QThread::isMainThread() ? "yes" : "no");

    static bool isInstanceCreated = false;
    static AudioCapturingService *const instance = new AudioCapturingService();

    if (!isInstanceCreated) {
        AUDIO_DEBUG("Registering conditional deleter for audio capturing service... Thread ID = %p, Is main thread? %s", QThread::currentThreadId());
        std::atexit([]() -> void {
            AUDIO_DEBUG("Do we have to delete the audio capturing service manually?. Thread ID = %p, Is main thread? %s", QThread::currentThreadId(), QThread::isMainThread() ? "yes" : "no");
            if (!sm_isManagedByQMLEngine) {
                AUDIO_DEBUG("Yes! Deleting audio capturing service manually... Thread ID = %p, Is main thread? %s", QThread::currentThreadId(), QThread::isMainThread() ? "yes" : "no");
                delete instance;
            }
            else {
                AUDIO_DEBUG("No! Audio capturing service should have been deleted by QML Engine... Thread ID = %p, Is main thread? %s", QThread::currentThreadId(), QThread::isMainThread() ? "yes" : "no");
            }
        });
    }

    isInstanceCreated = true;
    return instance;
}

AudioCapturingService *AudioCapturingService::create(QQmlEngine *const, QJSEngine *const) {
    AUDIO_DEBUG("QML Engine is accessing (\"creating\") audio capturing service... Thread ID = %p, Is main thread? %s", QThread::currentThreadId(), QThread::isMainThread() ? "yes" : "no");

    sm_isManagedByQMLEngine = true;
    return instance();
}

AudioCapturingService::AudioCapturingService() : Service(nullptr),
m_capturingWorker(new AudioCapturingWorker()),
m_isAudioPlaying(false) {
    AUDIO_DEBUG("Creating audio capturing service... Thread ID = %p, Is main thread? %s", QThread::currentThreadId(), QThread::isMainThread() ? "yes" : "no");
}

AudioCapturingService::~AudioCapturingService() {
    AUDIO_DEBUG("Destroying audio capturing service... Thread ID = %p, Is main thread? %s", QThread::currentThreadId(), QThread::isMainThread() ? "yes" : "no");

    if (m_capturingWorker->isRunning()) {
        m_capturingWorker->stop();
        m_capturingWorker->disconnectAllSampleQueues();
    }

    delete m_capturingWorker;
}

bool AudioCapturingService::isAudioPlaying() const {
    return m_isAudioPlaying;
}

void AudioCapturingService::capturingWorkerIsAudioPlayingChanged(const bool isAudioPlaying) {
    m_isAudioPlaying = isAudioPlaying;
    emit isAudioPlayingChanged();
}

void AudioCapturingService::addProcessingService(
    const AudioProcessingService *const processingService,
    const QSharedPointer<AudioSampleQueue> &sampleQueue
) {
    AUDIO_DEBUG("Adding audio processing service to audio capturing service...");
    
    m_capturingWorker->connectSampleQueue(sampleQueue);
    addServiceReference(processingService);
}

void AudioCapturingService::removeProcessingService(
    const AudioProcessingService *const processingService,
    const QSharedPointer<AudioSampleQueue> &sampleQueue
) {
    AUDIO_DEBUG("Removing audio processing service from audio capturing service...");
    
    removeServiceReference(processingService);
    m_capturingWorker->disconnectSampleQueue(sampleQueue);
}

void AudioCapturingService::start() {
    AUDIO_DEBUG("Starting audio capturing service...");

    connect(m_capturingWorker, &AudioCapturingWorker::isAudioPlayingChanged, this, &AudioCapturingService::capturingWorkerIsAudioPlayingChanged, Qt::QueuedConnection);
    m_capturingWorker->start();
}

void AudioCapturingService::stop() {
    AUDIO_DEBUG("Stopping audio capturing service...");

    m_capturingWorker->stop();
    disconnect(m_capturingWorker, &AudioCapturingWorker::isAudioPlayingChanged, this, &AudioCapturingService::capturingWorkerIsAudioPlayingChanged);
}

} // namespace QuickshellBar::Services
