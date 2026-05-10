#include "Map.h"
#include <iostream>
#include <cmath>

Map::Map(int width, int height, float pathY)
    : m_width(width)
    , m_height(height)
    , m_pathY(pathY)
{
    // Load the tileset once
    if (!m_tileSet.loadFromFile("pics/map_tileset.png"))
    {
        std::cerr << "Error: Could not load pics/map_tileset.png" << std::endl;
    }
    
    // Disable smoothing to prevent gaps/seams between tiles
    m_tileSet.setSmooth(false);

    m_tileSprite = std::make_unique<sf::Sprite>(m_tileSet);
    
    m_tiles.resize(m_height, std::vector<int>(m_width, 0));
    generateRandomMap();
}

void Map::generateRandomMap()
{
    // 0: Grass, 1: Stone (Path), 2: Dirt
    // Reset to Grass/Dirt
    for (int y = 0; y < m_height; ++y)
        for (int x = 0; x < m_width; ++x)
            m_tiles[y][x] = (std::rand() % 20 == 0) ? 2 : 0;

    // Curvy Path (ID 1) - 3 tiles wide
    for (int x = 0; x < m_width; ++x)
    {
        // Use provided pathY if valid, otherwise use center of map
        float midY = (m_pathY >= 0.f) ? (m_pathY / 64.f) : (m_height / 2.0f);
        float amplitude = 3.0f; // Fixed amplitude for visual consistency
        float freq = 0.3f;
        int centerY = static_cast<int>(midY + amplitude * std::sin(freq * x));

        // Draw 3 tiles wide
        for (int dy = -1; dy <= 1; ++dy)
        {
            int drawY = centerY + dy;
            if (drawY >= 0 && drawY < m_height)
            {
                m_tiles[drawY][x] = 1;
            }
        }
    }
}

void Map::draw(sf::RenderWindow& window)
{
    if (!m_tileSprite) return;

    const float tileSize = 64.f;

    for (int y = 0; y < m_height; ++y)
    {
        for (int x = 0; x < m_width; ++x)
        {
            int tileID = m_tiles[y][x];
            
            // Slicing logic for 2x2 tileset
            sf::IntRect textureRect;
            switch (tileID)
            {
                case 1: textureRect = sf::IntRect({64, 0}, {64, 64}); break;  // Stone
                case 2: textureRect = sf::IntRect({0, 64}, {64, 64}); break;  // Dirt
                case 3: textureRect = sf::IntRect({64, 64}, {64, 64}); break; // Dark Brick
                case 0: 
                default: textureRect = sf::IntRect({0, 0}, {64, 64}); break;   // Grass
            }

            m_tileSprite->setTextureRect(textureRect);
            m_tileSprite->setPosition({x * tileSize, y * tileSize});
            window.draw(*m_tileSprite);
        }
    }
}

bool Map::isObstacle(int x, int y) const
{
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) return true;
    return (m_tiles[y][x] == 3);
}
