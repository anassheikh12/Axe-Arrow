#pragma once
#include "Character.h"
#include <string>

// ============================================================
//  Enemy  —  AI-controlled opponent.
//  Concrete subtypes: Goblin, Joker, Dragon
// ============================================================
class Enemy : public Character
{
public:
    Enemy(const std::string& name,
          float health  = 80,
          float attack  = 15,
          int   defense = 5,
          float x       = 500.f,
          float y       = 300.f);

    virtual ~Enemy() = default;

    // Base enemy attack: straightforward damage calculation
    int attack(Character& target) override;

    // Draw the enemy sprite
    void draw(sf::RenderWindow& window) const override;

    // Draw an HUD health bar above the sprite
    void drawHealthBar(sf::RenderWindow& window) const;

    // Simple AI: move toward the closest target (hero or ally)
    void updateAI(Character* hero, Character* ally, float deltaTime, float cellSize = 64.f);
    Character* getCurrentTarget() const { return m_currentTarget; }

    // Range check for AI
    bool canAttackTarget(const Character& target) const override;

protected:
    float m_moveTimer    = 0.f;
    float m_moveInterval = 0.5f; 
    Character* m_currentTarget = nullptr;
};


// ============================================================
//  Goblin  —  Fast, weak melee enemy
// ============================================================
class Goblin : public Enemy
{
public:
    Goblin(float x = 600.f, float y = 300.f);

    // Sneaky strike: small chance (30 %) to deal triple damage
    int attack(Character& target) override;

    std::string getName() const override { return "Goblin"; }
};

// ============================================================
//  Joker  —  Unpredictable trickster enemy
// ============================================================
class Joker : public Enemy
{
public:
    Joker(float x = 700.f, float y = 300.f);

    // Wild card: random damage between 5 and 50
    int attack(Character& target) override;

    std::string getName() const override { return "Joker"; }
};

// ============================================================
//  Dragon  —  Powerful boss enemy
// ============================================================
class Dragon : public Enemy
{
public:
    Dragon(float x = 800.f, float y = 250.f);

    // Fire breath: ignores all defense, deals heavy damage
    int attack(Character& target) override;

    std::string getName() const override { return "Dragon"; }
};
