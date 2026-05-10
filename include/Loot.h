#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// ============================================================
//  LootType Enum
// ============================================================
enum class LootType {
    COIN_SINGLE,
    COIN_BAG,
    COIN_BOX,
    HEAL_POTION,
    SPEED_POTION,
    STRENGTH_POTION
};

// ============================================================
//  Loot Entity
// ============================================================
class Loot
{
public:
    Loot(LootType type, float x, float y, const sf::Texture& texture);

    void update(float deltaTime);
    void draw(sf::RenderWindow& window) const;

    sf::FloatRect getGlobalBounds() const { return m_sprite.getGlobalBounds(); }
    LootType getType() const { return m_type; }
    bool isExpired() const { return m_isExpired; }

private:
    LootType m_type;
    sf::Sprite m_sprite;
    sf::Vector2f m_position;
    
    float m_lifetimeTimer;
    float m_maxLifetime;
    bool m_isExpired;
    bool m_isVisible;
};
