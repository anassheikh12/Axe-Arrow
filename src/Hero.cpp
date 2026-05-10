#include "Hero.h"
#include "TextureManager.h"
#include <cmath>

// ============================================================
//  Hero  —  Player-controlled character implementation
// ============================================================

Hero::Hero(const std::string& name, float health, float attack, int defense, float x, float y)
    : Character(name, health, attack, defense, x, y)
{
    m_position = { x, y };
    m_sprite.setPosition(m_position);
    m_baseDamage = attack;
}

int Hero::attack(Character& target)
{
    if (!canAttack()) return 0;

    faceTarget(target);
    setState(State::ATTACK);
    resetAttackCooldown();

    float damage = m_attackDamage;
    
    // Bonus damage when health is below 50%
    if (m_currentHealth < m_maxHealth * 0.5f)
    {
        damage *= 1.5f;
    }
    
    // Only deal damage if target is within melee range
    if (canAttackTarget(target)) {
        target.takeDamage(damage);

        // --- KNOCKBACK LOGIC ---
        if (getName() == "Barbarian King") {
            sf::Vector2f tPos = target.getPosition();
            sf::Vector2f hPos = getPosition();
            sf::Vector2f dir = tPos - hPos;
            float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
            if (len > 0.1f) {
                dir /= len;
                // push back by ~90 pixels
                target.setPosition(tPos.x + dir.x * 90.f, tPos.y + dir.y * 90.f);
            }
        }

        return static_cast<int>(damage);
    }
    
    return 0; // Missed swing
}

void Hero::draw(sf::RenderWindow& window) const
{
    if (m_isVisible) window.draw(getSprite());
}

void Hero::drawHealthBar(sf::RenderWindow& window) const
{
    Character::drawHealthBar(window);
}

void Hero::move(int dx, int dy, float cellSize)
{
    // Pass the multiplier! Oh wait, cellSize already comes multiplied from GameEngine?
    // Let's multiply here just in case GameEngine didn't multiply it, but actually GameEngine does the 250*deltaTime.
    // So we just multiply cellSize by m_speedMultiplier.
    Character::move(dx, dy, cellSize * m_speedMultiplier);
}

void Hero::update(float deltaTime)
{
    // First run the base class animation and timer updates
    Character::update(deltaTime);

    // Speed Buff Logic
    if (m_isSpeedBuffActive) {
        m_speedBuffTimer -= deltaTime;
        if (m_speedBuffTimer <= 0.0f) {
            m_isSpeedBuffActive = false;
            m_speedMultiplier = 1.0f;
            m_sprite.setColor(sf::Color::White);
        } else {
            // Light blue tint
            m_sprite.setColor(sf::Color(100, 150, 255));
        }
    }

    // Strength Buff Logic
    if (m_isStrengthBuffActive) {
        m_strengthBuffTimer -= deltaTime;
        if (m_strengthBuffTimer <= 0.0f) {
            m_isStrengthBuffActive = false;
            m_attackDamage = m_baseDamage;
            if (!m_isSpeedBuffActive) m_sprite.setColor(sf::Color::White);
        } else {
            // Fiery orange/red tint (overrides speed tint if both active)
            m_sprite.setColor(sf::Color(255, 120, 100));
        }
    }
}

void Hero::applySpeedBuff(float duration)
{
    m_isSpeedBuffActive = true;
    m_speedBuffTimer = duration;
    m_speedMultiplier = 1.5f;
}

void Hero::applyStrengthBuff(float duration)
{
    m_isStrengthBuffActive = true;
    m_strengthBuffTimer = duration;
    m_attackDamage = m_baseDamage * 2.0f;
}

bool Hero::canAttackTarget(const Character& target) const
{
    sf::Vector2f pos = getPosition();
    sf::Vector2f targetPos = target.getPosition();
    float dx = targetPos.x - pos.x;
    float dy = targetPos.y - pos.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    if (getName() == "Barbarian King")
    {
        // Melee: increased to account for dash (150px)
        return dist < 150.f;
    }
    else if (getName() == "Archer Queen")
    {
        // Ranged: 6 blocks range (approx 400px)
        return dist < 400.f;
    }
    return false;
}

void Hero::updateAI(const sf::Vector2f& heroPos, Character* enemy, float deltaTime, float cellSize)
{
    m_moveTimer += deltaTime;
    sf::Vector2f pos = getPosition();

    if (enemy && enemy->isAlive())
    {
        if (canAttackTarget(*enemy))
        {
            if (canAttack())
            {
                this->attack(*enemy);
            }
            return;
        }

        // Smooth continuous movement (matches player speed: 250.f)
        sf::Vector2f targetPos = enemy->getPosition();
        sf::Vector2f dir = targetPos - pos;
        float moveSpeed = 250.f * deltaTime;
        
        int moveX = (dir.x > 5.f) ? 1 : (dir.x < -5.f ? -1 : 0);
        int moveY = (dir.y > 5.f) ? 1 : (dir.y < -5.f ? -1 : 0);
        
        if (moveX != 0 || moveY != 0) {
            move(moveX, moveY, moveSpeed);
        } else {
            setState(State::IDLE);
        }
    }
}

// ============================================================
//  BarbarianKing  —  Heavy melee hero implementation
// ============================================================

BarbarianKing::BarbarianKing(float x, float y)
    : Hero("Barbarian King", 300, 40, 20, x, y)
{
    m_prefix = "barbarian";
    m_baseTextureName = "barbarian_king";
    m_maxAttackFrames = 4;
    m_maxDeathFrames = 2;
    m_attackCooldown = 0.5f;
    m_isRanged = false;
}

int BarbarianKing::attack(Character& target)
{
    return Hero::attack(target);
}

void BarbarianKing::move(int dx, int dy, float speed)
{
    Hero::move(dx, dy, speed);
}

// ============================================================
//  ArcherQueen  —  Ranged hero implementation
// ============================================================

ArcherQueen::ArcherQueen(float x, float y)
    : Hero("Archer Queen", 180, 25, 5, x, y)
{
    m_prefix = "queen";
    m_baseTextureName = "archer_queen";
    m_maxAttackFrames = 3;
    m_maxDeathFrames = 3;
    m_attackCooldown = 0.9f;
    m_isRanged = true;
}

int ArcherQueen::attack(Character& target)
{
    if (!canAttack()) return 0;
    
    faceTarget(target);
    setState(State::ATTACK);
    resetAttackCooldown();
    
    // Projectile logic handled in GameEngine, but we return damage for HUD
    return static_cast<int>(m_attackDamage);
}

void ArcherQueen::move(int dx, int dy, float speed)
{
    Hero::move(dx, dy, speed);
}