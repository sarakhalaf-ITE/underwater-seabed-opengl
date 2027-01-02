#include "Audio.h"
#include <windows.h>
#include <xaudio2.h>
#include <fstream>
#include <iostream>
#include <iterator>

Audio::~Audio() {
    if (m_engine) m_engine->Release();   // يحرر كل الأصوات التابعة
}

void Audio::start() {
    CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    IXAudio2MasteringVoice* master = nullptr;
    if (FAILED(XAudio2Create(&m_engine, 0, XAUDIO2_DEFAULT_PROCESSOR)) ||
        FAILED(m_engine->CreateMasteringVoice(&master))) {
        std::cerr << "Audio unavailable\n";
        return;
    }
    WAVEFORMATEX format = {};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 1;
    format.nSamplesPerSec = 22050;
    format.wBitsPerSample = 16;
    format.nBlockAlign = 2;
    format.nAvgBytesPerSec = 44100;

    const char* files[4] = { "Sounds/ambient.wav", "Sounds/bubbles.wav", "Sounds/reef.wav", "Sounds/cave.wav" };
    for (int k = 0; k < 4; ++k) {
        std::ifstream in(files[k], std::ios::binary);
        std::vector<char> all((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        if (all.size() <= 44) { std::cerr << "Missing sound: " << files[k] << "\n"; continue; }
        m_data[k].assign(all.begin() + 44, all.end());   // تخطي ترويسة WAV
        if (FAILED(m_engine->CreateSourceVoice(&m_voices[k], &format))) continue;
        XAUDIO2_BUFFER buffer = {};
        buffer.AudioBytes = static_cast<UINT32>(m_data[k].size());
        buffer.pAudioData = reinterpret_cast<const BYTE*>(m_data[k].data());
        buffer.LoopCount = XAUDIO2_LOOP_INFINITE;
        m_voices[k]->SubmitSourceBuffer(&buffer);
        m_voices[k]->SetVolume(0.0f);
        m_voices[k]->Start(0);
    }
}

void Audio::update(const mm::vec3& p) {
    // تلاش تدريجي بين القطاعات
    const float reef = mm::clamp((p.x - 6.0f) / 14.0f, 0.0f, 1.0f);
    const float cave = mm::clamp((-p.x - 8.0f) / 14.0f, 0.0f, 1.0f);
    const float mix[4] = { 0.8f, 0.6f - 0.3f * cave, reef, cave };
    for (int k = 0; k < 4; ++k)
        if (m_voices[k]) m_voices[k]->SetVolume(mix[k] * volume());
}
