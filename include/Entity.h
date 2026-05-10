#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// ============================================================
//  Entity  —  Abstract base class for every drawable object
//  in the game world (characters, projectiles, props, etc.).
// ============================================================
class Entity
{
public:
    // Construct with a texture and screen position
    Entity(const sf::Texture& texture, float x = 0.f, float y = 0.f);
    Entity(float x = 0.f, float y = 0.f); // Position only

    virtual ~Entity() = default;

    // ----- Position -----------------------------------------
    void        setPosition(float x, float y);
    sf::Vector2f getPosition() const;

    // Grid-based movement: offsets in cells, scaled by cellSize
    virtual void move(int dx, int dy, float cellSize = 64.f);

    // ----- Rendering ----------------------------------------
    virtual void draw(sf::RenderWindow& window) const = 0;

    // ----- Identity -----------------------------------------
    virtual std::string getName() const = 0;

    // ----- Accessors ----------------------------------------
    sf::Sprite&       getSprite()       { return m_sprite; }
    const sf::Sprite& getSprite() const { return m_sprite; }

protected:
    sf::Sprite   m_sprite;    
    sf::Vector2f m_position;  
    
    // Fallback for SFML 3 sprite requirement
    inline static sf::Texture s_emptyTexture;
    static void ensureEmptyTexture();
};
