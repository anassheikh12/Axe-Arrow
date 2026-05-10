#ifndef PROJECTILE_H
#define PROJECTILE_H

#include <SFML/Graphics.hpp>
#include <string>
#include "Character.h"

class Projectile {
public:
    Projectile(const sf::Texture& texture, sf::Vector2f pos, sf::Vector2f velocity, float damage, bool isEnemy);
    virtual ~Projectile() = default;

    void update(float deltaTime);
    void draw(sf::RenderWindow& window);
    sf::Vector2f getPosition() const { return m_sprite.getPosition(); }
    bool isExpired() const { return m_expired; }
    void expire() { m_expired = true; }
    bool isEnemy() const { return m_isEnemy; }
    float getDamage() const { return m_damage; }
    sf::FloatRect getBounds() const { return m_sprite.getGlobalBounds(); }

protected:
    sf::Sprite m_sprite;
    sf::Vector2f m_velocity;
    float m_damage;
    bool m_isEnemy;
    bool m_expired = false;
    float m_lifeTime = 2.0f;
};

class Arrow : public Projectile {
public:
    Arrow(const sf::Texture& texture, sf::Vector2f pos, sf::Vector2f velocity, float damage, bool isEnemy)
        : Projectile(texture, pos, velocity, damage, isEnemy) {
        m_sprite.setScale({1.2f, 1.2f});
    }
};

class Knife : public Projectile {
public:
    Knife(const sf::Texture& texture, sf::Vector2f pos, sf::Vector2f velocity, float damage, bool isEnemy)
        : Projectile(texture, pos, velocity, damage, isEnemy) {
        m_sprite.setScale({1.2f, 1.2f});
    }
};

class Fireball : public Projectile {
public:
    Fireball(const sf::Texture& texture, sf::Vector2f pos, sf::Vector2f velocity, float damage, bool isEnemy)
        : Projectile(texture, pos, velocity, damage, isEnemy) {
        m_sprite.setScale({1.8f, 1.8f});
    }
};

#endif
