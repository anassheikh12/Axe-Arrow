#pragma once
#include "Character.h"
#include <string>

// ============================================================
//  Hero  —  Player-controlled character.
//  Concrete subtypes: BarbarianKing, ArcherQueen
// ============================================================
class Hero : public Character
{
public:
    Hero(const std::string& name,
         float health  = 200,
         float attack  = 35,
         int   defense = 20,
         float x       = 100.f,
         float y       = 100.f);

    virtual ~Hero() = default;
    
    // Hero-specific: attacks deal bonus damage when health < 50%
    int attack(Character& target) override;

    // Movement with boundaries
    void move(int x_dir, int y_dir, float cellSize) override;

    // ----- Buffs & Effects -----
    void update(float deltaTime) override;
    void applySpeedBuff(float duration);
    void applyStrengthBuff(float duration);
    float getSpeedMultiplier() const { return m_speedMultiplier; }

    // Draw the hero sprite
    void draw(sf::RenderWindow& window) const override;

    // Draw an HUD health bar above the sprite
    void drawHealthBar(sf::RenderWindow& window) const;

    // Ally AI: move toward target (player) if too far, or attack enemy
    void updateAI(const sf::Vector2f& heroPos, Character* enemy, float deltaTime, float cellSize = 64.f);

    // Range Check
    bool canAttackTarget(const Character& target) const override;

protected:
    float m_moveTimer    = 0.f;
    float m_moveInterval = 0.6f; 

    // Buff tracking
    float m_speedBuffTimer = 0.0f;
    float m_strengthBuffTimer = 0.0f;
    bool m_isSpeedBuffActive = false;
    bool m_isStrengthBuffActive = false;
    float m_speedMultiplier = 1.0f;
    float m_baseDamage; 
};

// ============================================================
//  BarbarianKing  —  Heavy melee hero
// ============================================================
class BarbarianKing : public Hero
{
public:
    BarbarianKing(float x = 0.f, float y = 0.f);
    virtual void move(int dx, int dy, float speed) override;
    virtual int attack(Character& target) override;

    std::string getName() const override { return "Barbarian King"; }
};

// ============================================================
//  ArcherQueen  —  Ranged hero
// ============================================================
class ArcherQueen : public Hero
{
public:
    ArcherQueen(float x = 0.f, float y = 0.f);
    virtual void move(int dx, int dy, float speed) override;
    virtual int attack(Character& target) override;

    std::string getName() const override { return "Archer Queen"; }
};
