#include "Loot.h"
#include <cmath>

Loot::Loot(LootType type, float x, float y, const sf::Texture& texture)
    : m_type(type), m_sprite(texture), m_position(x, y), m_lifetimeTimer(0.f), m_maxLifetime(15.f), m_isExpired(false), m_isVisible(true)
{
    // Center the origin
    m_sprite.setOrigin({ texture.getSize().x / 2.f, texture.getSize().y / 2.f });
    m_sprite.setPosition(m_position);
    
    // Scale down a bit depending on image sizes to fit the game scale
    m_sprite.setScale({0.25f, 0.25f});
}

void Loot::update(float deltaTime)
{
    if (m_isExpired) return;

    m_lifetimeTimer += deltaTime;

    // Hovering effect
    float hoverY = std::sin(m_lifetimeTimer * 4.f) * 5.f;
    m_sprite.setPosition({ m_position.x, m_position.y + hoverY });

    // Expiration blinking logic
    if (m_lifetimeTimer >= m_maxLifetime) {
        m_isExpired = true;
    } else if (m_lifetimeTimer >= m_maxLifetime - 3.f) {
        // Blink fast in the last 3 seconds
        int blinkCycle = static_cast<int>(m_lifetimeTimer * 10.f);
        m_isVisible = (blinkCycle % 2 == 0);
    }
}

void Loot::draw(sf::RenderWindow& window) const
{
    if (m_isVisible && !m_isExpired) {
        window.draw(m_sprite);
    }
}
