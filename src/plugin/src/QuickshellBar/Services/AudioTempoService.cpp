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
* - from plugin/src/Caelestia/Services/beattracker.cpp
*   - Idea for tempo signals (beatDetected, averageBeatsPerMinuteChanged)
*
****************/

#include "AudioTempoWorker.hpp"
#include "AudioTempoService.hpp"



namespace QuickshellBar::Services {

AudioTempoService::AudioTempoService(QObject *const parent) : AudioProcessingService(new AudioTempoWorker(), parent),
m_averageBeatsPerMinute(static_cast<qreal>(0.0)) {}

qreal AudioTempoService::averageBeatsPerMinute() const {
    return m_averageBeatsPerMinute;
}

void AudioTempoService::connectToProcessingWorker(const AudioProcessingWorker *const processingWorker) const {
    AUDIO_DEBUG("Connecting audio tempo service to audio tempo worker...");

    const AudioTempoWorker *const tempoWorker = dynamic_cast<const AudioTempoWorker *>(processingWorker);

    connect(tempoWorker, &AudioTempoWorker::beatDetected, this, &AudioTempoService::processingWorkerBeatDetected);
    connect(tempoWorker, &AudioTempoWorker::averageBeatsPerMinuteChanged, this, &AudioTempoService::processingWorkerAverageBeatsPerMinuteChanged);
}

void AudioTempoService::disconnectFromProcessingWorker(const AudioProcessingWorker *const processingWorker) const {
    AUDIO_DEBUG("Disconnecting audio tempo service from audio tempo worker...");

    const AudioTempoWorker *const tempoWorker = dynamic_cast<const AudioTempoWorker *>(processingWorker);

    disconnect(tempoWorker, &AudioTempoWorker::beatDetected, this, &AudioTempoService::processingWorkerBeatDetected);
    disconnect(tempoWorker, &AudioTempoWorker::averageBeatsPerMinuteChanged, this, &AudioTempoService::processingWorkerAverageBeatsPerMinuteChanged);
}

void AudioTempoService::processingWorkerBeatDetected(const qreal beatTimePointMilliseconds, const qreal beatsPerMinute) {
    emit beatDetected(beatTimePointMilliseconds, beatsPerMinute);
}

void AudioTempoService::processingWorkerAverageBeatsPerMinuteChanged(const qreal averageBeatsPerMinute) {
    m_averageBeatsPerMinute = averageBeatsPerMinute;
    emit averageBeatsPerMinuteChanged();
}

} // namespace QuickshellBar::Services
