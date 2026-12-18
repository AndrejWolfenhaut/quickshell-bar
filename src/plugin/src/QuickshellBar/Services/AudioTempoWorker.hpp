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
* - from plugin/src/Caelestia/Services/beattracker.hpp
*   - Base idea for audio tempo worker (based on BeatProcessor)
*
****************/

#ifndef QUICKSHELL_BAR_AUDIO_TEMPO_WORKER_HPP
#define QUICKSHELL_BAR_AUDIO_TEMPO_WORKER_HPP

#include <aubio/aubio.h>

#include "Audio.hpp"
#include "AudioProcessingWorker.hpp"

#include <utils/RunningAverage.hpp>



namespace QuickshellBar::Services {

class AudioTempoWorker : public AudioProcessingWorker {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AudioTempoWorker)

public:
    explicit AudioTempoWorker();
    virtual ~AudioTempoWorker() override;

signals:
    void beatDetected(qreal beatTimePointMilliseconds, qreal beatsPerMinute);
    void averageBeatsPerMinuteChanged(qreal averageBeatsPerMinute);

protected:
    virtual void processChunk(const AudioSample *chunk) override final;

private:
    static_assert(std::is_same<AudioSample, smpl_t>::value);

    static const quint32 sm_aubioWindowSize;
    static const quint32 sm_aubioHopSize;

    aubio_tempo_t *const m_aubioTempo;
    fvec_t *const m_aubioInput;
    fvec_t *const m_aubioOutput;

    const bool m_isAubioInitialized;

    Utils::RunningAverage<qreal, 10ll> m_beatsPerMinuteRunningAverage;
};

} // namespace QuickshellBar::Services

#endif
