#pragma once
#include "Entity.h"
#include "Inventory.h"
#include <string>

// ============================================================
//  Character  —  Adds combat stats and inventory to Entity.
//  Hero and Enemy both inherit from Character.
// ============================================================
enum class State { IDLE = 0, MOVING = 1, ATTACK = 2, HURT = 3, DEATH = 4 };

class Character : public Entity
{
public:
    Character(const std::string& name,
              float health,
              float attack,
              int   defense,
              float x = 0.f,
              float y = 0.f);

    virtual ~Character() = default;
    
    // Movement with direction tracking
    virtual void move(int dx, int dy, float cellSize) override;

    // ----- Stats accessors ----------------------------------
    float getHealth()  const { return m_currentHealth; }
    float getMaxHealth() const { return m_maxHealth; }
    float getAttack()  const { return m_attackDamage; }
    int   getDefense() const { return m_defense; }
    bool  isAlive()    const { return m_currentHealth > 0; }

    void takeDamage(float dmg);
    void heal(float amount);

    // ----- Inventory ----------------------------------------
    Inventory&       getInventory()       { return m_inventory; }
    const Inventory& getInventory() const { return m_inventory; }

    // ----- Combat -------------------------------------------
    virtual int attack(Character& target) = 0;
    virtual bool canAttackTarget(const Character& target) const { return true; }
    float getAttackDamage() const { return m_attackDamage; }
    bool isRanged() const { return m_isRanged; }
    bool canAttack() const { return m_attackCooldownTimer >= m_attackCooldown && isAlive(); }
    void resetAttackCooldown() { m_attackCooldownTimer = 0.0f; }
    void setAttackCooldown(float cd) { m_attackCooldown = cd; }

    // ----- Animation & Visuals ------------------------------
    virtual void update(float deltaTime);
    void setState(State state);
    State getState() const { return m_currentState; }
    int getCurrentFrame() const { return m_currentFrame; }
    bool isVisible() const { return m_isVisible; }
    void setHasSpawnedProjectile(bool val) { m_hasSpawnedProjectile = val; }
    bool hasSpawnedProjectile() const { return m_hasSpawnedProjectile; }

    // ----- Identity -----------------------------------------
    virtual std::string getName() const override { return m_name; }

    // Draw an HUD health bar above the sprite
    void drawHealthBar(sf::RenderWindow& window) const;

    void setSizeScale(float s) { m_sizeScale = s; }
    float getSizeScale() const { return m_sizeScale; }
    void setBoss(bool b) { m_isBoss = b; }
    bool isBoss() const { return m_isBoss; }
    void setMaxHealth(float hp) { m_maxHealth = hp; m_currentHealth = hp; }
    void setAttackDamage(float dmg) { m_attackDamage = dmg; }
    void setStunned(float duration) { m_stunTimer = duration; m_isStunned = true; }
    bool isStunned() const { return m_isStunned; }

protected:
    std::string  m_name;
    
    // Combat Stats (Refined)
    float m_maxHealth;
    float m_currentHealth;
    float m_attackDamage;
    float m_attackCooldown;      // Time required between attacks (in seconds)
    float m_attackCooldownTimer; // Tracks elapsed time since last attack
    bool  m_isRanged;            // Melee vs ranged behaviors
    int   m_defense;

    // Animation Data
    State          m_currentState = State::IDLE;
    int            m_currentFrame = 0;
    float          m_animationTimer = 0.f;

    std::string    m_prefix;
    std::string    m_baseTextureName;
    int            m_maxAttackFrames = 1;
    int            m_maxDeathFrames = 1;
    sf::Vector2u   m_baseSize;
    bool           m_facingRight = true;

    void setFacingRight(bool right) { m_facingRight = right; }
    void faceTarget(const Character& target) { m_facingRight = (target.getPosition().x > getPosition().x); }

    // Flash effect
    float          m_flashTimer = 0.f;

    Inventory   m_inventory;
    bool        m_isVisible = true;
    bool        m_hasSpawnedProjectile = false;
    float       m_sizeScale = 1.0f;
    bool        m_isBoss = false;
    float       m_stunTimer = 0.f;
    bool        m_isStunned = false;
    sf::Vector2f m_dashDirection;
    sf::Vector2f m_lastMoveDir = {1.f, 0.f};
};
