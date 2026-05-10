#include "Projectile.h"
#include <cmath>

Projectile::Projectile(const sf::Texture& texture, sf::Vector2f pos, sf::Vector2f velocity, float damage, bool isEnemy)
    : m_sprite(texture), m_velocity(velocity), m_damage(damage), m_isEnemy(isEnemy)
{
    m_sprite.setOrigin({texture.getSize().x / 2.f, texture.getSize().y / 2.f});
    m_sprite.setPosition(pos);
    
    // Rotate towards velocity
    float angle = std::atan2(velocity.y, velocity.x) * 180.f / 3.14159f;
    m_sprite.setRotation(sf::degrees(angle));
}

void Projectile::update(float deltaTime)
{
    m_sprite.move(m_velocity * deltaTime);
    m_lifeTime -= deltaTime;
    if (m_lifeTime <= 0.f) m_expired = true;
}

void Projectile::draw(sf::RenderWindow& window)
{
    window.draw(m_sprite);
}
