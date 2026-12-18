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
*   - Idea for timer-scheduled reading of audio samples
*
****************/

#include <iostream>
#include <chrono>

#include <QCoreApplication>

#include "AudioProcessingWorker.hpp"



namespace QuickshellBar::Services {

const qint64 AudioProcessingWorker::sm_maxChunkDurationMilliseconds = 50ll;
const qint64 AudioProcessingWorker::sm_idleIntervalMilliseconds = 200ll;
const qint64 AudioProcessingWorker::sm_interruptionCheckIntervalMilliseconds = 20ll;

AudioProcessingWorker::~AudioProcessingWorker() {
    AUDIO_DEBUG("Destroying audio processing worker...");

    delete[] m_chunk;
}

const QSharedPointer<AudioSampleQueue> &AudioProcessingWorker::sampleQueue() const {
    return m_sampleQueue;
}

void AudioProcessingWorker::startRunning() {
    AUDIO_DEBUG("Starting audio processing worker...");

    m_isIdle = false;

    AUDIO_DEBUG("Connecting timeout signal...");
    connect(&m_processingTimer, &QTimer::timeout, this, &AudioProcessingWorker::readAndProcessChunk);

    AUDIO_DEBUG("Configuring and starting timer to trigger every %lldms...", m_processingIntervalMilliseconds);
    m_processingTimer.setTimerType(Qt::PreciseTimer);
    m_processingTimer.setInterval(std::chrono::milliseconds(m_processingIntervalMilliseconds));
    m_processingTimer.start();

    AUDIO_DEBUG("Eating up the sample queue to catch up...");
    if (m_sampleQueue->front() != nullptr) {
        while (m_sampleQueue->front() != nullptr) {
            m_sampleQueue->pop();
        }
    }
}

void AudioProcessingWorker::stopRunning() {
    AUDIO_DEBUG("Stopping audio processing worker...");

    AUDIO_DEBUG("Stopping timer...");
    m_processingTimer.stop();

    AUDIO_DEBUG("Disconnecting timeout signal...");
    if (disconnect(&m_processingTimer, &QTimer::timeout, this, &AudioProcessingWorker::readAndProcessChunk)) {
        AUDIO_DEBUG("...Successful.");
    }
    else {
        AUDIO_DEBUG("...Failed.");
    }
}

void AudioProcessingWorker::readAndProcessChunk() {
    using namespace std::chrono;

    static const milliseconds maxChunkDurationChrono = milliseconds(std::max(sm_maxChunkDurationMilliseconds, Audio::durationMillisecondsForNumSamples(m_chunkSize)));
    static const milliseconds idleIntervalChrono = milliseconds(sm_idleIntervalMilliseconds);
    const auto startTimePointChrono = high_resolution_clock::now();

    if (isInterruptionRequested()) {
        AUDIO_DEBUG(
            "Nope, no processing after interruption! (%lldus from start)",
            m_sampleQueue->size(),
            duration_cast<microseconds>(high_resolution_clock::now() - startTimePointChrono).count()
        );
        return;
    }

    if (m_isIdle) {
        if (m_sampleQueue->front() != nullptr) {
            AUDIO_DEBUG("Waking up! Sample queue has %llu samples. Gobbling...", m_sampleQueue->size());

            while (m_sampleQueue->front() != nullptr) {
                m_sampleQueue->pop();
            }

            m_processingTimer.setInterval(milliseconds(m_processingIntervalMilliseconds));
            m_isIdle = false;
        }
        else {
            AUDIO_DEBUG(
                "Snoooore mimimimimi... Sample queue has %llu samples. (%lldus from start)",
                m_sampleQueue->size(),
                duration_cast<microseconds>(high_resolution_clock::now() - startTimePointChrono).count()
            );
            return;
        }
    }

    qsizetype sampleIndex = 0ll;
    const std::function<void(AudioSample)> readSample = [this, &sampleIndex](const AudioSample sample) -> void {
        m_chunk[sampleIndex++] = sample;
    };

    qsizetype numElapsedInterruptionCheckIntervals = 0ll;

    while (sampleIndex < m_chunkSize) { 
        while (!m_sampleQueue->try_consume(readSample)) {
            const auto elapsedDurationChrono = high_resolution_clock::now() - startTimePointChrono;
            const qsizetype currNumElapsedInterruptionCheckIntervals = duration_cast<milliseconds>(elapsedDurationChrono).count() / sm_interruptionCheckIntervalMilliseconds;

            if (currNumElapsedInterruptionCheckIntervals > numElapsedInterruptionCheckIntervals) {
                numElapsedInterruptionCheckIntervals = currNumElapsedInterruptionCheckIntervals;

                if (isInterruptionRequested()) {
                    AUDIO_DEBUG(
                        "Audio processing thread received interruption request! Skedaddling... (%lldus from start)",
                        m_sampleQueue->size(),
                        duration_cast<microseconds>(elapsedDurationChrono).count()
                    );
                    return;
                }
            }

            if (elapsedDurationChrono > maxChunkDurationChrono) {
                AUDIO_DEBUG(
                    "Falling asleep :3 Sample queue has %llu samples. (%lldus from start)",
                    m_sampleQueue->size(),
                    duration_cast<microseconds>(elapsedDurationChrono).count()
                );
                m_processingTimer.setInterval(idleIntervalChrono);
                m_isIdle = true;
                return;
            }
        }
    }

#ifdef AUDIO_DEBUG_ENABLED
    const size_t numSamples = m_sampleQueue->size();
    const qint64 latencyMilliseconds = Audio::durationMillisecondsForNumSamples(static_cast<qsizetype>(numSamples));
    const qreal averageLatencyMilliseconds = m_runningAverage.add(latencyMilliseconds).get();

    AUDIO_DEBUG(
        "I hear you loud and clear! Sample queue has %4llu samples. Latency is %3lldms. Average latency is %.2lfms. (%5lldus from start)",
        numSamples,
        latencyMilliseconds,
        averageLatencyMilliseconds,
        duration_cast<microseconds>(high_resolution_clock::now() - startTimePointChrono).count()
    );
#endif

    processChunk(m_chunk);
}

} // namespace QuickshellBar::Services
