#pragma once
#include "MiniMath.h"
#include <vector>

struct IXAudio2;
struct IXAudio2SourceVoice;

// أصوات متواصلة عبر XAudio2 (ضمن Windows SDK)، ومستواها حسب القطاع
class Audio {
public:
    Audio() = default;
    ~Audio();
    Audio(const Audio&) = delete;
    Audio& operator=(const Audio&) = delete;
    void start();                       // فشل الصوت لا يوقف البرنامج
    void update(const mm::vec3& listener);
    void toggleMute() { m_muted = !m_muted; }
    void changeVolume(float delta) { m_volume = mm::clamp(m_volume + delta, 0.0f, 1.0f); }
    float volume() const { return m_muted ? 0.0f : m_volume; }

private:
    IXAudio2* m_engine = nullptr;
    IXAudio2SourceVoice* m_voices[4] = {};
    std::vector<char> m_data[4];
    float m_volume = 0.6f;
    bool m_muted = false;
};
