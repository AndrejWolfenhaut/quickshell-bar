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
*   - Basic structure of audio visualization service (based on CavaPropvider)
*
****************/

#ifndef QUICKSHELL_BAR_AUDIO_VISUALIZATION_SERVICE_HPP
#define QUICKSHELL_BAR_AUDIO_VISUALIZATION_SERVICE_HPP

#include <qqmlintegration.h>
#include <QList>
#include <QQmlListProperty>

#include "AudioProcessingService.hpp"



namespace QuickshellBar::Services {

class AudioVisualizationService : public AudioProcessingService {
    Q_OBJECT
    Q_DISABLE_COPY_MOVE(AudioVisualizationService)
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QList<qreal> bars READ bars NOTIFY barsChanged)

public:
    explicit AudioVisualizationService(QObject *parent = nullptr);
    virtual ~AudioVisualizationService() override = default;

    [[nodiscard]] QList<qreal> bars() const;

signals:
    void barsChanged();

protected:
    virtual void connectToProcessingWorker(const AudioProcessingWorker *processingWorker) const override final;
    virtual void disconnectFromProcessingWorker(const AudioProcessingWorker *processingWorker) const override final;

private slots:
    void processingWorkerBarsChanged(QList<qreal> bars);

private:
    QList<qreal> m_bars;
};

} // namespace 

#endif