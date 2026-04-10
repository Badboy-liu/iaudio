#pragma execution_character_set("utf-8")
#define SOUND_TOUCH_DLL

#include <iostream>
#include <vector>

extern "C"{
#include "RtAudio.h"
#include "soundtouch/SoundTouch.h"
}


using namespace std;
using namespace soundtouch;

int audioCallback(void* outputBuffer, void* inputBuffer,
                  unsigned int nFrames, double /*streamTime*/,
                  RtAudioStreamStatus status, void* userData)
{
    if (status);
    // if (status) std::cout << "Stream underflow/overflow detected!" << std::endl;

    float* in = static_cast<float*>(inputBuffer);
    float* out = static_cast<float*>(outputBuffer);

    SoundTouch* soundTouch = static_cast<SoundTouch*>(userData);

    soundTouch->putSamples(in, nFrames);
    int n = soundTouch->receiveSamples(out, nFrames);

    for (unsigned int i = n; i < nFrames; ++i)
        out[i] = 0.0f;

    return 0;
}

int main()
{
    RtAudio dac;
    if (dac.getDeviceCount() < 1) {
        cerr << "No audio devices found!" << endl;
        return 1;
    }
    dac.showWarnings(true);
    SoundTouch soundTouch;
    soundTouch.setSampleRate(44100);
    soundTouch.setChannels(1);
    soundTouch.setPitchSemiTones(5.0f);
    soundTouch.setTempo(1.0f);

    RtAudio::StreamParameters iParams, oParams;
    iParams.deviceId = dac.getDefaultInputDevice();
    iParams.nChannels = 1;
    iParams.firstChannel = 0;

    oParams.deviceId = dac.getDefaultOutputDevice();
    oParams.nChannels = 1;
    oParams.firstChannel = 0;

    unsigned int sampleRate = 44100;
    unsigned int bufferFrames = 512;

    dac.openStream(&oParams, &iParams, RTAUDIO_FLOAT32,
                   sampleRate, &bufferFrames, &audioCallback, &soundTouch);

    dac.startStream();
    cout << "变声开始：按回车停止..." << endl;
    cin.get();

    dac.stopStream();
    dac.closeStream();

    return 0;
}