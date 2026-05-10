#include "AudioManager.h"

// Define static members
std::map<std::string, sf::SoundBuffer> AudioManager::m_buffers;
std::vector<sf::Sound> AudioManager::m_activeSounds;
sf::Music AudioManager::m_currentMusic;
std::string AudioManager::m_currentMusicKey = "";
bool AudioManager::m_musicMuted = false;
bool AudioManager::m_sfxMuted = false;
