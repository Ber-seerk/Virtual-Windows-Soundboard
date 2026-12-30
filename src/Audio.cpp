#include "Audio.hpp"

ma_device_config AudioDevice::_setup_device_config(AudioDeviceType device_type, data_callback_t data_callback) {
    ma_device_config cfg = ma_device_config_init(static_cast<ma_device_type>(device_type));
    cfg.playback.format = ma_format_f32;
    cfg.playback.channels = 1;
    cfg.sampleRate = 48000;
    cfg.dataCallback = data_callback;
    cfg.pUserData = nullptr;

    return cfg;
}

AudioDevice::AudioDevice(AudioDeviceType device_type, data_callback_t data_callback):
    m_cfg(_setup_device_config(device_type, data_callback))
{
    if (auto code = ma_device_init(NULL, &m_cfg, &m_device); code != MA_SUCCESS) {
        std::cerr << std::format("Failed to initialize audio device. Error code: {}", static_cast<int>(code));
        std::terminate();
    }
    ma_device_start(&m_device);
}

AudioDevice::~AudioDevice() {
    ma_device_uninit(&m_device);
}

///////////////////
// AUDIO CONTEXT //
///////////////////

AudioContext& AudioContext::Get() {
    static AudioContext ctx{};
    return ctx;
}

AudioContext::AudioContext() {
    if (auto code = ma_context_init(NULL, 0, NULL, &m_ctx); code != MA_SUCCESS) {
        std::cerr << std::format("Failed to initialize audio context. Error code: {}", static_cast<int>(code));
        std::terminate();
    }
}

AudioContext::~AudioContext() {
    ma_context_uninit(&m_ctx);
}

void AudioContext::_updateInfoLists() {
    if (auto code = ma_context_get_devices(&m_ctx, &m_pPlaybackInfos, &m_playbackCount, &m_pCaptureInfos, &m_captureCount); code != MA_SUCCESS) {
        std::cerr << std::format("Failed to update audio context info lists. Error code: {}", static_cast<int>(code));
    }
}

std::vector<ma_device_info> AudioContext::GetPlaybackInfos() {
    std::vector<ma_device_info> devices;
    _updateInfoLists();
    devices.reserve(m_playbackCount);

    for (ma_uint32 iDevice = 0; iDevice < m_playbackCount; iDevice += 1) {
        devices.push_back(m_pPlaybackInfos[iDevice]);
    }

    return devices;
}

std::vector<ma_device_info> AudioContext::GetCaptureInfos() {
    std::vector<ma_device_info> devices;
    _updateInfoLists();
    devices.reserve(m_captureCount);

    for (ma_uint32 iDevice = 0; iDevice < m_captureCount; iDevice += 1) {
        devices.push_back(m_pCaptureInfos[iDevice]);
    }

    return devices;
}
