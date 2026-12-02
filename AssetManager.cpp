#include "AssetManager.hpp"
#include <iostream>
#include <utility>

using namespace sf;
using namespace std;


AssetManager::AssetManager() : music(nullptr) {}


AssetManager& AssetManager::getInstance() {
    static AssetManager instance;
    return instance;
}


Font& AssetManager::getFont(const string& name) {
    auto it = fonts.find(name);
    if (it != fonts.end()) {
        return it->second;
    }

    Font font;
    vector<string> candidates = {
        name,
        "assets/fonts/" + name,
        "assets/fonts/" + name + ".ttf",
        "assets/fonts/" + name + ".otf",
        "assets/fonts/PressStart2P-Regular.ttf"
    };

    bool loaded = false;
    for (size_t i = 0; i < candidates.size(); i++) {
        if (font.openFromFile(candidates[i])) {
            loaded = true;
            break;
        }
    }

    if (!loaded) {
        cerr << "Warning: Could not load font '" << name << "'" << endl;
    }

    fonts[name] = move(font);
    return fonts[name];
}


void AssetManager::playSound(const string& name) {
    for (size_t i = 0; i < activeSounds.size(); ) {
        if (activeSounds[i].getStatus() == Sound::Status::Stopped) {
            activeSounds.erase(activeSounds.begin() + i);
        } else {
            i++;
        }
    }

    auto it = soundBuffers.find(name);
    if (it == soundBuffers.end()) {
        SoundBuffer buffer;
        vector<string> candidates = {
            name,
            "assets/sounds/" + name,
            "assets/sounds/" + name + ".mp3",
            "assets/sounds/" + name + ".wav",
            "assets/sounds/" + name + ".ogg"
        };

        bool loaded = false;
        for (size_t i = 0; i < candidates.size(); i++) {
            if (buffer.loadFromFile(candidates[i])) {
                loaded = true;
                break;
            }
        }

        if (!loaded) {
            cerr << "Warning: Could not load sound '" << name << "'" << endl;
            return;
        }

        soundBuffers[name] = move(buffer);
        it = soundBuffers.find(name);
    }

    activeSounds.emplace_back(it->second);
    activeSounds.back().play();
}


void AssetManager::playMusic(const string& name, bool loop) {
    auto newMusic = make_unique<Music>();
    vector<string> candidates = {
        name,
        "assets/music/" + name,
        "assets/music/" + name + ".mp3",
        "assets/music/" + name + ".ogg",
        "assets/music/" + name + ".wav",
        "assets/music/bg.mp3"
    };

    bool loaded = false;
    for (size_t i = 0; i < candidates.size(); i++) {
        if (newMusic->openFromFile(candidates[i])) {
            loaded = true;
            break;
        }
    }

    if (!loaded) {
        cerr << "Warning: Could not load music '" << name << "'" << endl;
        return;
    }

    if (music) {
        music->stop();
    }

    music = move(newMusic);
    music->setLooping(loop);
    music->play();
}


void AssetManager::stopMusic() {
    if (music) {
        music->stop();
    }
}
