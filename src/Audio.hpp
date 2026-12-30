#include <exception>
#include <format>
#include <iostream>
#include <vector>
#include <optional>
#include "miniaudio.h"

enum class AudioDeviceType {
    PLAYBACK = ma_device_type_playback,
    CAPTURE,
    DUPLEX,
    LOOPBACK
};

struct AudioDevice {
public:
    using data_callback_t = ma_device_data_proc;

    AudioDevice(AudioDeviceType device_type, data_callback_t data_callback);
    ~AudioDevice();

private:
    static ma_device_config _setup_device_config(AudioDeviceType device_type, data_callback_t data_callback);

    ma_device_config m_cfg;
    ma_device m_device;
};

struct AudioContext {
public:
    static AudioContext& Get();

    std::vector<ma_device_info> GetPlaybackInfos();
    std::vector<ma_device_info> GetCaptureInfos();
private:
    AudioContext();
    ~AudioContext();

    void _updateInfoLists();

    ma_context m_ctx;

    ma_device_info* m_pPlaybackInfos;
    ma_uint32 m_playbackCount;
    ma_device_info* m_pCaptureInfos;
    ma_uint32 m_captureCount;
};
