#pragma once
#include <SFML/Graphics.hpp>
#include <unordered_map>
#include <string>
#include <stdexcept>

// ============================================================
//  TextureManager  —  Singleton texture cache
//  Loads each texture once and returns a const reference.
// ============================================================
class TextureManager
{
public:
    // Returns the single global instance
    static TextureManager& getInstance();

    // Load (or retrieve cached) texture by file path
    const sf::Texture& getTexture(const std::string& filePath);

    // Static shorthand: TextureManager::get("barbarian_king")
    static sf::Texture& get(const std::string& key);

    // Explicitly pre-load a texture (optional convenience)
    void preload(const std::string& filePath);

    // Non-copyable
    TextureManager(const TextureManager&)            = delete;
    TextureManager& operator=(const TextureManager&) = delete;

private:
    TextureManager() = default;

    std::unordered_map<std::string, sf::Texture> m_cache;
};
