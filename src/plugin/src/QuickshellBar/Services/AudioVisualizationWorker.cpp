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
* - from plugin/src/Caelestia/Services/cavaprovider.cpp
*   - Basic idea of how to use Cava
*   - Cava parameters
*   - Code for applying monstercat filter
*
****************/

#include <QLoggingCategory>

#include "AudioVisualizationWorker.hpp"



namespace QuickshellBar::Services {

namespace {

Q_LOGGING_CATEGORY(audioVisualizationWorker, "QuickshellBar.Services.AudioVisualizationWorker")

} // namespace

const qint32 AudioVisualizationWorker::sm_cavaNumberOfBars = 12;
const quint32 AudioVisualizationWorker::sm_cavaRate = Audio::cx_sampleRateHertz;
const qint32 AudioVisualizationWorker::sm_cavaChannels = 1;
const qint32 AudioVisualizationWorker::sm_cavaAutosens = 1;
const double AudioVisualizationWorker::sm_cavaNoiseReduction = 0.85;
const qint32 AudioVisualizationWorker::sm_cavaLowCutOff = 50;
const qint32 AudioVisualizationWorker::sm_cavaHighCutOff = 10000;
const qint32 AudioVisualizationWorker::sm_cavaNewSamples = 512;

const qsizetype AudioVisualizationWorker::sm_numBars = sm_cavaChannels * sm_cavaNumberOfBars;

AudioVisualizationWorker::AudioVisualizationWorker() : AudioProcessingWorker(sm_cavaNewSamples),
m_cavaPlan(cava_init(
    sm_cavaNumberOfBars,
    sm_cavaRate,
    sm_cavaChannels,
    sm_cavaAutosens,
    sm_cavaNoiseReduction,
    sm_cavaLowCutOff,
    sm_cavaHighCutOff
)),
m_cavaIn(new double[static_cast<size_t>(sm_cavaChannels * sm_cavaNewSamples)]),
m_cavaOut(new double[static_cast<size_t>(sm_numBars)]),
m_monstercatBuffer(new double[static_cast<size_t>(sm_numBars)]),
m_isCavaInitialized(m_cavaPlan != nullptr),
m_bars(sm_numBars, static_cast<qreal>(0.0)) {
    if (!m_isCavaInitialized) {
        qCWarning(audioVisualizationWorker) << "Error initializing Cava! Disabling audio visualization...";
    }
}

AudioVisualizationWorker::~AudioVisualizationWorker() {
    delete[] m_cavaIn;
    delete[] m_cavaOut;

    if (m_isCavaInitialized) {
        cava_destroy(m_cavaPlan);
    }

    delete[] m_monstercatBuffer;
}

void AudioVisualizationWorker::processChunk(const AudioSample *const chunk) {
    if (!m_isCavaInitialized) {
        return;
    }

    for (qsizetype sampleIndex = 0ll; sampleIndex < m_chunkSize; ++sampleIndex) {
        m_cavaIn[sampleIndex] = static_cast<double>(chunk[sampleIndex]);
    }

    cava_execute(m_cavaIn, sm_cavaNewSamples, m_cavaOut, m_cavaPlan);
    applyMonstercatFilter();

    bool isBarsChanged = false;
    for (qsizetype barIndex = 0ll; barIndex < sm_numBars; ++barIndex) {
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wfloat-equal"
        // Here we compare floating-point numbers with !=, which is generally unsafe.
        // However we simply want to detect whether ANYTHING changed.
        // It's OK if we sometimes detect a change even if nothing meaningful changed.
        // Much more importantly, we always detect a change if something changed!
        if (m_bars.value(barIndex) != static_cast<qreal>(m_cavaOut[barIndex])) {
#pragma clang diagnostic pop
            isBarsChanged = true;
            break;
        }
    }

    if (isBarsChanged) {
        for (qsizetype barIndex = 0ll; barIndex < sm_numBars; ++barIndex) {
            m_bars.replace(barIndex, static_cast<qreal>(m_cavaOut[barIndex]));
        }

        emit barsChanged(m_bars);
    }
}

void AudioVisualizationWorker::applyMonstercatFilter() const {
    constexpr double twoThirds = 1.0 / 1.5;
    double carry = 0.0;
    for (qsizetype barIndex = 0ll; barIndex < sm_numBars; ++barIndex) {
        carry = std::max(m_cavaOut[barIndex], carry * twoThirds);
        m_monstercatBuffer[barIndex] = carry;
    }

    carry = 0.0;
    for (qsizetype barIndex = sm_numBars - 1ll; barIndex >= 0ll; --barIndex) {
        carry = std::max(m_cavaOut[barIndex], carry * twoThirds);
        m_cavaOut[barIndex] = std::max(m_monstercatBuffer[barIndex], carry);
    }
}

} // namespace 