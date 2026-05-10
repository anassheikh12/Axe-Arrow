#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Map
{
public:
    Map(int width, int height, float pathY = -1.f);
    ~Map() = default;

    void draw(sf::RenderWindow& window);

    // Getters for map dimensions
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

    // Check if a tile is an obstacle
    bool isObstacle(int x, int y) const;

private:
    int m_width;
    int m_height;
    float m_pathY;
    std::vector<std::vector<int>> m_tiles;
    sf::Texture                   m_tileSet;
    std::unique_ptr<sf::Sprite>   m_tileSprite;

    void generateRandomMap();
};
