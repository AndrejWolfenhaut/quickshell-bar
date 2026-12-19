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
*   - Code for detecting audio tempo using Aubio (adjusted)
*
****************/

#include <iostream>

#include <QLoggingCategory>
#include <QtNumeric>

#include "AudioTempoWorker.hpp"



namespace QuickshellBar::Services {

namespace {

Q_LOGGING_CATEGORY(audioTempoWorker, "QuickshellBar.Services.AudioTempoWorker")

} // namespace

const quint32 AudioTempoWorker::sm_aubioWindowSize = 4096u;
const quint32 AudioTempoWorker::sm_aubioHopSize = 512u;

AudioTempoWorker::AudioTempoWorker() : AudioProcessingWorker(sm_aubioHopSize),
m_aubioTempo(new_aubio_tempo("default", sm_aubioWindowSize, sm_aubioHopSize, Audio::cx_sampleRateHertz)),
m_aubioInput(new_fvec(sm_aubioHopSize)),
m_aubioOutput(new_fvec(1u)),
m_isAubioInitialized(m_aubioTempo != nullptr && m_aubioInput != nullptr && m_aubioOutput != nullptr),
m_beatsPerMinuteRunningAverage(static_cast<qreal>(120.0)) {
    if (!m_isAubioInitialized) {
        qCWarning(audioTempoWorker) << "Error initializing Aubio! Disabling tempo analysis...";
    }
}

AudioTempoWorker::~AudioTempoWorker() {
    AUDIO_DEBUG("Destroying audio tempo worker...");

    if (m_aubioTempo != nullptr) {
        del_aubio_tempo(m_aubioTempo);
    }
    if (m_aubioInput != nullptr) {
        del_fvec(m_aubioInput);
    }
    if (m_aubioOutput != nullptr) {
        del_fvec(m_aubioOutput);
    }
}

void AudioTempoWorker::processChunk(const AudioSample *const chunk) {
    if (!m_isAubioInitialized) {
        return;
    }

    for (qsizetype sampleIndex = 0; sampleIndex < m_chunkSize; ++sampleIndex) {
        m_aubioInput->data[sampleIndex] = chunk[sampleIndex];
    }

    aubio_tempo_do(m_aubioTempo, m_aubioInput, m_aubioOutput);

    if (!qFuzzyIsNull(m_aubioOutput->data[0])) {
        const qreal beatsPerMinute = static_cast<qreal>(aubio_tempo_get_bpm(m_aubioTempo));

        emit beatDetected(static_cast<qreal>(aubio_tempo_get_last_ms(m_aubioTempo)), beatsPerMinute);

        const qreal prevAverageBeatsPerMinute = m_beatsPerMinuteRunningAverage.get();
        const qreal currAverageBeatsPerMinute = m_beatsPerMinuteRunningAverage.add(beatsPerMinute).get();

        if (qRound(prevAverageBeatsPerMinute) != qRound(currAverageBeatsPerMinute)) {
            emit averageBeatsPerMinuteChanged(currAverageBeatsPerMinute);
        }
    }
}

} // namespace QuickshellBar::Services
