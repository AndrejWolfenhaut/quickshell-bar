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
* - from plugin/src/Caelestia/Services/audioprovider.hpp
*   - Base idea for audio processing worker (based on AudioProcessor)
*
****************/

#ifndef QUICKSHELL_BAR_AUDIO_PROCESSING_WORKER_HPP
#define QUICKSHELL_BAR_AUDIO_PROCESSING_WORKER_HPP

#include <iostream>

#include <QTimer>
#include <QThread>
#include <QSharedPointer>

#include "Worker.hpp"

#include "Audio.hpp"

#include <utils/RunningAverage.hpp>



namespace QuickshellBar::Services {

class AudioProcessingWorker : public Worker {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AudioProcessingWorker)

public:
    const qsizetype m_chunkSize;
    const qsizetype m_sampleQueueSize;

    // The sample queue size is determined as follows:
    // - It must fit twice the chunk size
    // - It must fit twice the amout of samples that are emitted during one idle interval
    //
    template <typename T>
    explicit AudioProcessingWorker(const T desiredChunkSize) : Worker(),
    m_chunkSize(toChunkSize(desiredChunkSize)),
    m_sampleQueueSize(std::max(2ll * m_chunkSize, 2ll * Audio::numSamplesForDurationMilliseconds(sm_idleIntervalMilliseconds))),
    m_chunk(new AudioSample[static_cast<size_t>(m_chunkSize)]),
    m_sampleQueue(
        new AudioSampleQueue(static_cast<size_t>(m_sampleQueueSize)),
        [](AudioSampleQueue *const sampleQueue) -> void {
            AUDIO_DEBUG("Destroying sample queue!");
            delete sampleQueue;
        }
    ),
    m_processingIntervalMilliseconds(Audio::durationMillisecondsForNumSamples(m_chunkSize)),
    m_processingTimer(this),
    m_isIdle(false) {}
    virtual ~AudioProcessingWorker() override;

    [[nodiscard]] const QSharedPointer<AudioSampleQueue> &sampleQueue() const;

protected:
    virtual void processChunk(const AudioSample *chunk) = 0;

private slots:
    void readAndProcessChunk();

private:
    static const qint64 sm_maxChunkDurationMilliseconds;
    static const qint64 sm_idleIntervalMilliseconds;
    static const qint64 sm_interruptionCheckIntervalMilliseconds;

    // The desired chunk size is validated as follows:
    // - It must be safely castable to qsizetype. After casting, it must be...
    // - ...positive.
    // - ...at least the number of samples within one millisecond
    //   (otherwise the timer resolution woudn't suffice).
    // - ...safely multipliable by 2, because the sample queue size must be at least twice the chunk size.
    //
    template <typename T>
    [[nodiscard]] static qsizetype toChunkSize(const T desiredChunkSize) {
        static_assert(std::is_integral<T>::value);
        static_assert(!std::is_same<T, bool>::value);

        constexpr T zero = static_cast<T>(0);
        qsizetype safeChunkSize;

        if (std::is_signed<T>::value) {
            if (sizeof(T) <= sizeof(qsizetype)) {
                if (desiredChunkSize <= zero) {
                    throw std::runtime_error("Desired chunk size is signed and non-positive!");
                }

                safeChunkSize = static_cast<qsizetype>(desiredChunkSize);
            }
            else {
                if (desiredChunkSize <= zero) {
                    throw std::runtime_error("Desired chunk size is signed and non-positive!");
                }
                if (desiredChunkSize > static_cast<T>(std::numeric_limits<qsizetype>::max())) {
                    throw std::runtime_error("Desired chunk size is signed and too large!");
                }

                safeChunkSize = static_cast<qsizetype>(desiredChunkSize);
            }
        }
        else {
            if (sizeof(T) < sizeof(qsizetype)) {
                if (desiredChunkSize == zero) {
                    throw std::runtime_error("Desired chunk size is unsigned and zero!");
                }

                safeChunkSize = static_cast<qsizetype>(desiredChunkSize);
            }
            else {
                if (desiredChunkSize == zero) {
                    throw std::runtime_error("Desired chunk size is unsigned and zero");
                }
                if (desiredChunkSize > static_cast<T>(std::numeric_limits<qsizetype>::max())) {
                    throw std::runtime_error("Desired chunk size is unsigned and too large!");
                }

                safeChunkSize = static_cast<qsizetype>(desiredChunkSize);
            }
        }

        if (safeChunkSize < Audio::numSamplesForDurationMilliseconds(1ll)) {
            throw std::runtime_error("Desired chunk size is less than the number of samples within one millisecond!");
        }
        if (2ll * safeChunkSize < 0ll) {
            throw std::runtime_error("Desired chunk size is not safely multipliable by 2!");
        }

        return safeChunkSize;
    }
    
    AudioSample *const m_chunk;
    const QSharedPointer<AudioSampleQueue> m_sampleQueue;
    
    const qint64 m_processingIntervalMilliseconds;
    QTimer m_processingTimer;
    bool m_isIdle;

#ifdef AUDIO_DEBUG_ENABLED
    Utils::RunningAverage<qint64, 50ll> m_runningAverage;
#endif

    virtual void startRunning() override final;
    virtual void stopRunning() override final;
};

} // namespace QuickshellBar::Services

#endif
