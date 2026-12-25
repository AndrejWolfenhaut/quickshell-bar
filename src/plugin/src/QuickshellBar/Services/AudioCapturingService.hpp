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
*   - Base idea for the audio capturing service (based on AudioCollector)
*
****************/

#ifndef QUICKSHELL_BAR_AUDIO_CAPTURING_SERVICE_HPP
#define QUICKSHELL_BAR_AUDIO_CAPTURING_SERVICE_HPP

#include <qqmlintegration.h>
#include <QQmlEngine>
#include <QJSEngine>
#include <QSharedPointer>

#include "Service.hpp"

#include "Audio.hpp"
#include "AudioProcessingService.hpp"
#include "AudioCapturingWorker.hpp"



namespace QuickshellBar::Services {

class AudioCapturingService : public Service {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AudioCapturingService)
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(bool isAudioPlaying READ isAudioPlaying NOTIFY isAudioPlayingChanged)

public:
    [[nodiscard]] static AudioCapturingService *instance();
    [[nodiscard]] static AudioCapturingService *create(QQmlEngine *, QJSEngine *);

    [[nodiscard]] bool isAudioPlaying() const;

    void addProcessingService(
        const AudioProcessingService *processingService,
        const QSharedPointer<AudioSampleQueue> &sampleQueue
    );
    void removeProcessingService(
        const AudioProcessingService *processingService,
        const QSharedPointer<AudioSampleQueue> &sampleQueue
    );

signals:
    void isAudioPlayingChanged();

protected:
    virtual void start() override final;
    virtual void stop() override final;

private slots:
    void capturingWorkerIsAudioPlayingChanged(bool isAudioPlaying);

private:
    static bool sm_isManagedByQMLEngine;

    AudioCapturingWorker *const m_capturingWorker;

    bool m_isAudioPlaying;

    explicit AudioCapturingService();
    virtual ~AudioCapturingService() override;
};

} // namespace QuickshellBar::Services

#endif
