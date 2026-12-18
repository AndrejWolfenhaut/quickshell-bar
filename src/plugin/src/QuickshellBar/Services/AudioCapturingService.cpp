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

#include <iostream>

#include "AudioCapturingService.hpp"



namespace QuickshellBar::Services {

AudioCapturingService &AudioCapturingService::instance() {
    static AudioCapturingService instance;
    return instance;
}

AudioCapturingService::AudioCapturingService() : Service(nullptr),
m_capturingWorker(new AudioCapturingWorker()) {}

AudioCapturingService::~AudioCapturingService() {
    AUDIO_DEBUG("Destroying audio capturing service...");

    if (m_capturingWorker->isRunning()) {
        m_capturingWorker->stop();
        m_capturingWorker->disconnectAllSampleQueues();
    }

    delete m_capturingWorker;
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

    m_capturingWorker->start();
}

void AudioCapturingService::stop() {
    AUDIO_DEBUG("Stopping audio capturing service...");

    m_capturingWorker->stop();
}

} // namespace QuickshellBar::Services
