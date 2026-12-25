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
* - from plugin/src/Caelestia/Services/audiocollector.cpp
*   - Code for PipeWire setup and processing (adjusted)
*
****************/

#include <iostream>

#include <QLoggingCategory>

#include <spa/param/audio/format-utils.h>

#include "AudioCapturingWorker.hpp"



#pragma clang diagnostic ignored "-Wgnu-statement-expression-from-macro-expansion"



#define PW_LOG_TOPIC_DEFAULT &m_pwLogTopic



namespace QuickshellBar::Services {

namespace {

Q_LOGGING_CATEGORY(audioCapturingWorker, "QuickshellBar.Services.AudioCapturingWorker")

} // namespace

const qint64 AudioCapturingWorker::sm_interruptionCheckIntervalMilliseconds = 20ll;

AudioCapturingWorker::AudioCapturingWorker() : Worker(),
m_pwLogTopic{},
m_pwMainLoop(nullptr),
m_pwStream(nullptr) {}

void AudioCapturingWorker::connectSampleQueue(const QSharedPointer<AudioSampleQueue> &sampleQueue) {
    AUDIO_DEBUG("Connecting audio sample queue to audio capturing worker...");

    doWhileNotRunning([this, sampleQueue]() -> void {
        // This shared pointer goes out of scope, but a copy is inserted into the set.
        if (m_sampleQueues.contains(sampleQueue)) {
            qCWarning(audioCapturingWorker) << "Could not connect audio sample queue: Already connected!";
            return;
        }
        m_sampleQueues.insert(sampleQueue);
    });
}

void AudioCapturingWorker::disconnectSampleQueue(const QSharedPointer<AudioSampleQueue> &sampleQueue) {
    AUDIO_DEBUG("Disconnecting audio sample queue from audio capturing worker...");

    doWhileNotRunning([this, sampleQueue]() -> void {
        if (!m_sampleQueues.contains(sampleQueue)) {
            qCWarning(audioCapturingWorker) << "Could not disconnect audio sample queue: Not connected!";
            return;
        }
        m_sampleQueues.remove(sampleQueue);
    });
}

void AudioCapturingWorker::disconnectAllSampleQueues() {
    AUDIO_DEBUG("Disconnecting all audio sample queues from audio capturing worker...");

    doWhileNotRunning([this]() -> void {
        m_sampleQueues.clear();
    });
}

void AudioCapturingWorker::startRunning() {
    AUDIO_DEBUG("Starting audio capturing worker...");

    m_pwLogTopic.version = SPA_VERSION_LOG_TOPIC;
    m_pwLogTopic.topic = "AudioCapturingWorker";
    m_pwLogTopic.level = spa_log_level::SPA_LOG_LEVEL_NONE;
    m_pwLogTopic.has_custom_level = false;

    m_pwMainLoop = nullptr;
    m_pwStream = nullptr;

    pw_log_topic_register(&m_pwLogTopic);

    AUDIO_DEBUG("Initializing PipeWire...");
    pw_init(nullptr, nullptr);

    m_pwMainLoop = pw_main_loop_new(nullptr);
    if (m_pwMainLoop == nullptr) {
        qCWarning(audioCapturingWorker) << "Could not initialize the PipeWire main loop! Aborting...";
        pw_deinit();
        pw_log_topic_unregister(&m_pwLogTopic);
        return;
    }

    pw_loop *const pwLoop = pw_main_loop_get_loop(m_pwMainLoop);
    if (pwLoop == nullptr) {
        qCWarning(audioCapturingWorker) << "Could not get the PipeWire loop from the PipeWire main loop! Aborting...";
        pw_main_loop_destroy(m_pwMainLoop);
        pw_deinit();
        pw_log_topic_unregister(&m_pwLogTopic);
        return;
    }

    pw_properties *const pwStreamProperties = pw_properties_new(
        PW_KEY_MEDIA_TYPE,          "Audio",
        PW_KEY_MEDIA_CATEGORY,      "Capture",
        PW_KEY_MEDIA_ROLE,          "Music",
        PW_KEY_STREAM_CAPTURE_SINK, "true",
        PW_KEY_NODE_PASSIVE,        "true",
        PW_KEY_NODE_VIRTUAL,        "true",
        PW_KEY_STREAM_DONT_REMIX,   "false",
        "channelmix.upmix",         "true",
        nullptr
    );
    if (pwStreamProperties == nullptr) {
        qCWarning(audioCapturingWorker) << "Could not create the PipeWire stream properties! Aborting...";
        pw_main_loop_destroy(m_pwMainLoop);
        pw_deinit();
        pw_log_topic_unregister(&m_pwLogTopic);
        return;
    }

    pw_stream_events pwStreamEvents{};
    pwStreamEvents.state_changed = [](
        void *const data,
        const pw_stream_state pwPrevStreamState,
        const pw_stream_state pwCurrStreamState,
        const char *const pwStreamError
    ) -> void {
        static_cast<AudioCapturingWorker *>(data)->onPWStreamStateChanged(pwPrevStreamState, pwCurrStreamState, pwStreamError);
    };
    pwStreamEvents.process = [](void *const data) -> void {
        static_cast<AudioCapturingWorker *>(data)->onPWStreamProcess();
    };

    m_pwStream = pw_stream_new_simple(pwLoop, "quickshell-bar", pwStreamProperties, &pwStreamEvents, static_cast<void *>(this));
    if (m_pwStream == nullptr) {
        qCWarning(audioCapturingWorker) << "Could not create the PipeWire stream! Aborting...";
        pw_main_loop_destroy(m_pwMainLoop);
        pw_deinit();
        pw_log_topic_unregister(&m_pwLogTopic);
        return;
    }

    // This size should be enough to fit the SPA POD.
    // If it is enough once, it will always be enough.
    quint8 spaPodBuffer[1024];
    spa_pod_builder spaPodBuilder;
    spa_pod_builder_init(&spaPodBuilder, spaPodBuffer, static_cast<quint32>(sizeof(spaPodBuffer) * sizeof(quint8)));

    spa_audio_info_raw spaAudioInfoRawPWStreamFormat{};
    spaAudioInfoRawPWStreamFormat.format = spa_audio_format::SPA_AUDIO_FORMAT_F32;
    spaAudioInfoRawPWStreamFormat.rate = Audio::cx_sampleRateHertz;
    spaAudioInfoRawPWStreamFormat.channels = 1;

    const spa_pod *spaPodsPWStreamParams[1];
    spaPodsPWStreamParams[0] = spa_format_audio_raw_build(&spaPodBuilder, SPA_PARAM_EnumFormat, &spaAudioInfoRawPWStreamFormat);
    if (spaPodsPWStreamParams[0] == nullptr) {
        qCWarning(audioCapturingWorker) << "Could not create the SPA POD for the PipeWire stream parameters! Aborting...";
        pw_stream_destroy(m_pwStream);
        pw_main_loop_destroy(m_pwMainLoop);
        pw_deinit();
        pw_log_topic_unregister(&m_pwLogTopic);
        return;
    }

    const qint32 pwStreamConnectError = pw_stream_connect(
        m_pwStream,
        PW_DIRECTION_INPUT,
        PW_ID_ANY,
        static_cast<pw_stream_flags>(
            static_cast<quint32>(pw_stream_flags::PW_STREAM_FLAG_AUTOCONNECT) |
            static_cast<quint32>(pw_stream_flags::PW_STREAM_FLAG_MAP_BUFFERS) |
            static_cast<quint32>(pw_stream_flags::PW_STREAM_FLAG_RT_PROCESS)
        ),
        spaPodsPWStreamParams,
        static_cast<quint32>(sizeof(spaPodsPWStreamParams) / sizeof(spaPodsPWStreamParams[0]))
    );
    if (pwStreamConnectError != 0) {
        qCWarning(audioCapturingWorker) << "Could not connect to the PipeWire stream! Aborting...";
        pw_stream_destroy(m_pwStream);
        pw_main_loop_destroy(m_pwMainLoop);
        pw_deinit();
        pw_log_topic_unregister(&m_pwLogTopic);
        return;
    }

    timespec pwTimerTimeout = { .tv_sec = 0l, .tv_nsec = static_cast<long>(sm_interruptionCheckIntervalMilliseconds * SPA_NSEC_PER_MSEC) };
    spa_source *const pwTimer = pw_loop_add_timer(
        pwLoop,
        [](void *const data, const uint64_t) -> void {
            static_cast<AudioCapturingWorker *>(data)->onPWTimerExpired();
        },
        static_cast<void *>(this)
    );
    if (pwTimer == nullptr) {
        qCWarning(audioCapturingWorker) << "Could not create the PipeWire timer! Aborting...";
        pw_stream_destroy(m_pwStream);
        pw_main_loop_destroy(m_pwMainLoop);
        pw_deinit();
        pw_log_topic_unregister(&m_pwLogTopic);
        return;
    }
    pw_loop_update_timer(pwLoop, pwTimer, &pwTimerTimeout, &pwTimerTimeout, false);

    // SOMEHOW pw_stream_new_simple sets pw_log_level to 0, which causes PipeWire logging to not work.
    // Set the log level to warn AFTER creating the stream!!!
    pw_log_set_level(spa_log_level::SPA_LOG_LEVEL_WARN);

    // We don't check the return value because we free
    // the resources and deinit PipeWire in any case afterwards.
    AUDIO_DEBUG("Starting PipeWire main loop...");
    pw_main_loop_run(m_pwMainLoop);

    // Hopefully we don't need to explicitly destroy the timer...
    pw_stream_destroy(m_pwStream);
    pw_main_loop_destroy(m_pwMainLoop);
    pw_deinit();
    pw_log_topic_unregister(&m_pwLogTopic);
}

void AudioCapturingWorker::stopRunning() {
    AUDIO_DEBUG("Stopping audio capturing worker...");
}

void AudioCapturingWorker::onPWStreamProcess() const {
    pw_buffer *const pwBuffer = pw_stream_dequeue_buffer(m_pwStream);
    if (pwBuffer == nullptr) {
        pw_log_warn("[AudioCapturingWorker - PipeWire RT Thread] Could not dequeue a PipeWire buffer! Skipping processing...");
        return;
    }

    const spa_buffer *const spaBufferPWBuffer = pwBuffer->buffer;
    const AudioSample *const samples = static_cast<AudioSample *>(spaBufferPWBuffer->datas[0].data);
    if (samples == nullptr) {
        pw_log_warn("[AudioCapturingWorker - PipeWire RT Thread] Could not access the samples of a PipeWire buffer! Skipping processing...");
        return;
    }

    const qsizetype numSamples = spaBufferPWBuffer->datas[0].chunk->size / sizeof(AudioSample);
    for (qsizetype sampleIndex = 0ll; sampleIndex < numSamples; ++sampleIndex) {
        for (const QSharedPointer<AudioSampleQueue> &sampleQueue : std::as_const(m_sampleQueues)) {
            static_cast<void>(sampleQueue->try_emplace(samples[sampleIndex]));
        }
    }

    pw_stream_queue_buffer(m_pwStream, pwBuffer);
}

void AudioCapturingWorker::onPWStreamStateChanged(
    const pw_stream_state pwPrevStreamState,
    const pw_stream_state pwCurrStreamState,
    const char *const pwStreamError
) {
    const bool isPWPrevStreamStateStreaming = pwPrevStreamState == pw_stream_state::PW_STREAM_STATE_STREAMING;
    const bool isPWCurrStreamStateStreaming = pwCurrStreamState == pw_stream_state::PW_STREAM_STATE_STREAMING;

    if (isPWPrevStreamStateStreaming != isPWCurrStreamStateStreaming) {
        emit isAudioPlayingChanged(isPWCurrStreamStateStreaming);
    }

    if (pwCurrStreamState == pw_stream_state::PW_STREAM_STATE_ERROR) {
        if (pwStreamError != nullptr) {
            pw_log_warn("[AudioCapturingWorker - PipeWire Main Loop Thread] Error in the PipeWire stream: \"%s\"! Aborting...", pwStreamError);
        }
        else {
            pw_log_warn("[AudioCapturingWorker - PipeWire Main Loop Thread] Unknown error in the PipeWire stream! Aborting...");
        }

        pw_main_loop_quit(m_pwMainLoop);
    }
}

void AudioCapturingWorker::onPWTimerExpired() const {
    if (isInterruptionRequested()) {
        AUDIO_DEBUG("Audio capturing worker received interruption request! Quitting PipeWire main loop...");
        pw_main_loop_quit(m_pwMainLoop);
    }
}

} // namespace QuickshellBar::Services
