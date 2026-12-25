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
* - from plugin/src/Caelestia/Services/cavaprovider.hpp
*   - Basic structure of audio visualization worker (based on CavaProcessor)
*
****************/

#ifndef QUICKSHELL_BAR_AUDIO_VISUALIZATION_WORKER_HPP
#define QUICKSHELL_BAR_AUDIO_VISUALIZATION_WORKER_HPP

#include <cava/cavacore.h>

#include <QList>

#include "AudioProcessingWorker.hpp"



namespace QuickshellBar::Services {

class AudioVisualizationWorker : public AudioProcessingWorker {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AudioVisualizationWorker)

public:
    explicit AudioVisualizationWorker();
    virtual ~AudioVisualizationWorker() override;

signals:
    void barsChanged(QList<qreal> bars);

protected:
    virtual void processChunk(const AudioSample *chunk) override final;

private:
    static_assert(std::is_floating_point<AudioSample>::value);

    static const qint32 sm_cavaNumberOfBars;
    static const quint32 sm_cavaRate;
    static const qint32 sm_cavaChannels;
    static const qint32 sm_cavaAutosens;
    static const double sm_cavaNoiseReduction;
    static const qint32 sm_cavaLowCutOff;
    static const qint32 sm_cavaHighCutOff;
    static const qint32 sm_cavaNewSamples;

    struct cava_plan *const m_cavaPlan;
    double *const m_cavaIn;
    double *const m_cavaOut;
    double *const m_monstercatBuffer;

    const bool m_isCavaInitialized;

    QList<qreal> m_bars;

    void applyMonstercatFilter() const;

public:
    static const qsizetype sm_numBars;
};

} // namespace 

#endif