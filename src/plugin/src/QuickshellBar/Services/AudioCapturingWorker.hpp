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
* - from plugin/src/Caelestia/Services/audiocollector.hpp
*   - Base idea for audio capturing worker (based on PipeWireWorker)
*
****************/

#ifndef QUICKSHELL_BAR_AUDIO_CAPTURING_WORKER_HPP
#define QUICKSHELL_BAR_AUDIO_CAPTURING_WORKER_HPP

#include <pipewire/pipewire.h>

#include <QSet>
#include <QSharedPointer>

#include "Worker.hpp"

#include "Audio.hpp"



namespace QuickshellBar::Services {

class AudioCapturingWorker : public Worker {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AudioCapturingWorker)

public:
    static const qint64 sm_interruptionCheckIntervalMilliseconds;

    explicit AudioCapturingWorker();
    virtual ~AudioCapturingWorker() override = default;

    void connectSampleQueue(const QSharedPointer<AudioSampleQueue> &sampleQueue);
    void disconnectSampleQueue(const QSharedPointer<AudioSampleQueue> &sampleQueue);
    void disconnectAllSampleQueues();

signals:
    void isAudioPlayingChanged(bool isAudioPlaying);

private:
    spa_log_topic m_pwLogTopic;
    
    pw_main_loop *m_pwMainLoop;
    pw_stream *m_pwStream;

    QSet<QSharedPointer<AudioSampleQueue>> m_sampleQueues;

    virtual void startRunning() override final;
    virtual void stopRunning() override final;

    void onPWStreamProcess() const;
    void onPWStreamStateChanged(pw_stream_state pwPrevStreamState, pw_stream_state pwCurrStreamState, const char *pwStreamError);
    void onPWTimerExpired() const;
};

} // namespace QuickshellBar::Services

#endif
