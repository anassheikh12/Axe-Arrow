#pragma once
#include <SFML/Audio.hpp>
#include <map>
#include <string>
#include <vector>
#include <algorithm>

// ============================================================
//  AudioManager  —  Static system for SFX and Music
// ============================================================
class AudioManager {
private:
    static std::map<std::string, sf::SoundBuffer> m_buffers;
    static std::vector<sf::Sound> m_activeSounds;
    static sf::Music m_currentMusic;
    static std::string m_currentMusicKey;
    static bool m_musicMuted;
    static bool m_sfxMuted;

public:
    // Load short sound effects into memory (RAM)
    static void loadSound(const std::string& key, const std::string& filepath) {
        sf::SoundBuffer buffer;
        if (buffer.loadFromFile(filepath)) {
            m_buffers[key] = buffer;
        }
    }

    // Play short sound effects with a recycled sound pool
    static void playSound(const std::string& key, float volume = 100.0f) {
        if (m_sfxMuted || m_buffers.find(key) == m_buffers.end()) return;

        // Clean up finished sounds to keep memory clear
        m_activeSounds.erase(
            std::remove_if(m_activeSounds.begin(), m_activeSounds.end(),
                [](const sf::Sound& s) { return s.getStatus() == sf::SoundSource::Status::Stopped; }),
            m_activeSounds.end()
        );

        sf::Sound sound(m_buffers[key]);
        sound.setVolume(volume);
        m_activeSounds.push_back(sound);
        m_activeSounds.back().play();
    }

    // Stream large background music files (doesn't load fully into RAM)
    static void playMusic(const std::string& key, const std::string& filepath, bool loop = true) {
        if (m_currentMusicKey == key) return; // Already playing

        m_currentMusic.stop();
        if (m_currentMusic.openFromFile(filepath)) {
            m_currentMusicKey = key;
            m_currentMusic.setLooping(loop);
            m_currentMusic.setVolume(m_musicMuted ? 0.0f : 50.0f); // Default background volume at 50%
            m_currentMusic.play();
        }
    }

    // Toggles
    static void toggleMusic() {
        m_musicMuted = !m_musicMuted;
        m_currentMusic.setVolume(m_musicMuted ? 0.0f : 50.0f);
    }

    static void toggleSFX() {
        m_sfxMuted = !m_sfxMuted;
    }

    static bool isMusicMuted() { return m_musicMuted; }
    static bool isSFXMuted() { return m_sfxMuted; }
};
