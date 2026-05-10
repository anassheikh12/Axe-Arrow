#include "Entity.h"

void Entity::ensureEmptyTexture()
{
    if (s_emptyTexture.getSize().x == 0) {
        s_emptyTexture.resize({1, 1});
    }
}

Entity::Entity(const sf::Texture& texture, float x, float y)
    : m_sprite(texture)
    , m_position(x, y)
{
    m_sprite.setPosition(m_position);
}

Entity::Entity(float x, float y)
    : m_sprite(s_emptyTexture) // Initialize with empty texture for SFML 3
    , m_position(x, y)
{
    ensureEmptyTexture();
    m_sprite.setTexture(s_emptyTexture);
    m_sprite.setPosition(m_position);
}

void Entity::setPosition(float x, float y)
{
    m_position.x = x;
    m_position.y = y;
    m_sprite.setPosition(m_position);
}

sf::Vector2f Entity::getPosition() const
{
    return m_position;
}

void Entity::move(int dx, int dy, float cellSize)
{
    m_position.x += static_cast<float>(dx) * cellSize;
    m_position.y += static_cast<float>(dy) * cellSize;
    m_sprite.setPosition({m_position.x, m_position.y});
}