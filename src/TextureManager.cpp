#include "TextureManager.h"

// ============================================================
//  TextureManager  —  Singleton texture cache implementation
// ============================================================

TextureManager& TextureManager::getInstance()
{
    static TextureManager instance;
    return instance;
}

const sf::Texture& TextureManager::getTexture(const std::string& filePath)
{
    // Check if already loaded
    auto it = m_cache.find(filePath);
    if (it != m_cache.end())
    {
        return it->second;
    }

    // Load from file
    sf::Texture tex;
    if (!tex.loadFromFile(filePath))
    {
        // Try fallback to pics/ if not already there
        std::string fallback = "pics/" + filePath;
        if (!tex.loadFromFile(fallback)) {
             throw std::runtime_error("Failed to load texture: " + filePath);
        }
        m_cache[filePath] = std::move(tex);
        return m_cache[filePath];
    }

    m_cache[filePath] = std::move(tex);
    return m_cache[filePath];
}

sf::Texture& TextureManager::get(const std::string& key)
{
    // Add pics/ prefix and .png suffix
    std::string path = "pics/" + key + ".png";
    return const_cast<sf::Texture&>(getInstance().getTexture(path));
}

void TextureManager::preload(const std::string& filePath)
{
    // Force load (ignores return value)
    getTexture(filePath);
}