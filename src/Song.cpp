#include "Song.hpp"
#include <Geode/binding/FMODAudioEngine.hpp>
#include <Geode/binding/LevelSettingsObject.hpp>
#include <Geode/binding/LevelTools.hpp>
#include <Geode/binding/MusicDownloadManager.hpp>
#include <fmod.hpp>

using namespace geode::prelude;

Result<deco::Beat> song::listen(LevelEditorLayer* lel) {
    auto level = lel->m_level;
    std::string path = level->m_songID > 0
        ? std::string(MusicDownloadManager::sharedState()->pathForSong(level->m_songID))
        : std::string(CCFileUtils::get()->fullPathForFilename(std::string(LevelTools::getAudioFileName(level->m_audioTrack)).c_str(), false));

    std::vector<std::string> paths {path};
#ifdef GEODE_IS_ANDROID
    // The songs of the official levels are inside of the app package there.
    if (level->m_songID <= 0) paths.insert(paths.begin(), "file:///android_asset/" + std::string(LevelTools::getAudioFileName(level->m_audioTrack)));
#endif
    FMOD::Sound* sound = nullptr;
    for (auto& p : paths) {
        if (FMODAudioEngine::get()->m_system->createSound(p.c_str(), FMOD_OPENONLY | FMOD_ACCURATETIME, nullptr, &sound) == FMOD_OK && sound) break;
        sound = nullptr;
    }
    if (!sound) return Err("The song is not on this device. Download it first.");
    struct Release { FMOD::Sound* s; ~Release() { s->release(); } } release {sound};

    FMOD_SOUND_FORMAT format;
    int channels = 0, bits = 0;
    float rate = 0;
    sound->getFormat(nullptr, &format, &channels, &bits);
    sound->getDefaults(&rate, nullptr);
    bool floats = format == FMOD_SOUND_FORMAT_PCMFLOAT;
    if (channels < 1 || rate < 8000 || (!floats && format != FMOD_SOUND_FORMAT_PCM16)) return Err("The song has a format that can't be read.");
    float offset = std::max(0.f, lel->m_levelSettings->m_songOffset);
    if (offset > 0) sound->seekData(unsigned(offset * rate));

    // One minute is enough. Halving the rate halves the work and loses nothing that matters for a beat.
    size_t frames = size_t(rate * 60), frame = size_t(channels) * (floats ? 4 : 2);
    std::vector<char> raw(frames * frame);
    unsigned read = 0;
    auto res = sound->readData(raw.data(), unsigned(raw.size()), &read);
    if (res != FMOD_OK && res != FMOD_ERR_FILE_EOF) return Err("The song could not be read.");
    frames = read / frame;
    std::vector<float> mono(frames / 2);
    auto sample = [&](size_t i) { return floats ? reinterpret_cast<float const*>(raw.data())[i] : reinterpret_cast<int16_t const*>(raw.data())[i] / 32768.f; };
    for (size_t i = 0; i < mono.size(); i++) {
        for (int c = 0; c < channels * 2; c++) mono[i] += sample(i * 2 * channels + c);
        mono[i] /= float(channels * 2);
    }
    auto beat = deco::findBeat(mono, rate / 2);
    if (beat.bpm <= 0) return Err("The song is too short to find a beat.");
    return Ok(beat);
}
