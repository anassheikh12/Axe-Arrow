#include "Enemy.h"
#include "TextureManager.h"
#include <cmath>

Enemy::Enemy(const std::string& name, float health, float attack, int defense, float x, float y)
    : Character(name, health, attack, defense, x, y)
{
}

int Enemy::attack(Character& target)
{
    if (!canAttack()) return 0;

    faceTarget(target);
    setState(State::ATTACK);
    resetAttackCooldown();

    // Ranged enemies (Joker, Dragon) handle damage via projectiles in GameEngine
    if (m_isRanged) return 0;

    // Melee enemies (Goblin) deal damage directly if in range
    if (canAttackTarget(target)) {
        target.takeDamage(m_attackDamage);
        return static_cast<int>(m_attackDamage);
    }
    
    return 0;
}

bool Enemy::canAttackTarget(const Character& target) const
{
    sf::Vector2f targetPos = target.getPosition();
    sf::Vector2f pos = getPosition();
    float dx = targetPos.x - pos.x;
    float dy = targetPos.y - pos.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    // Melee range check (approx 1.5 cells)
    if (!m_isRanged) return dist < 100.f;

    // Ranged range check (approx 6 cells)
    return dist < 400.f;
}

void Enemy::draw(sf::RenderWindow& window) const
{
    if (m_isVisible) window.draw(getSprite());
}

void Enemy::drawHealthBar(sf::RenderWindow& window) const
{
    Character::drawHealthBar(window);
}

void Enemy::updateAI(Character* hero, Character* ally, float deltaTime, float cellSize)
{
    if (!isAlive()) return;
    m_moveTimer += deltaTime;

    Character* target = nullptr;
    float minDist = 999999.f;

    auto checkTarget = [&](Character* c) {
        if (c && c->isAlive()) {
            float dx = c->getPosition().x - getPosition().x;
            float dy = c->getPosition().y - getPosition().y;
            float d = std::sqrt(dx * dx + dy * dy);
            if (d < minDist) {
                minDist = d;
                target = c;
            }
        }
    };

    checkTarget(hero);
    checkTarget(ally);

    m_currentTarget = target;

    if (!target) {
        if (m_currentState != State::DEATH) setState(State::IDLE);
        return;
    }

    sf::Vector2f pos = getPosition();
    sf::Vector2f targetPos = target->getPosition();
    float dx = targetPos.x - pos.x;
    float dy = targetPos.y - pos.y;
    float dist = std::sqrt(dx * dx + dy * dy);

    // --- Dragon Specific Stun/Teleport Logic ---
    if (getName() == "Dragon") {
        if (m_isStunned) {
            m_stunTimer -= deltaTime; // Decrement is redundant now but safe
            if (m_stunTimer <= 0.f) {
                m_isStunned = false;
                // Teleport to a distant corner in the UPPER half
                sf::Vector2f winSize = {1920.f, 1080.f};
                float tx = (pos.x < winSize.x / 2.f) ? winSize.x * 0.8f : winSize.x * 0.2f;
                float ty = winSize.y * 0.2f; // Always upper side
                setPosition(tx, ty);
            }
            return; // Stay still while stunned
        }

        // Dragon Blind Spot & Auto-Stun on approach
        if (dist < 100.f) {
            // Force retreat first
            int moveX = (dx > 0) ? -1 : 1;
            int moveY = (dy > 0) ? -1 : 1;
            move(moveX, moveY, cellSize);
            return; // Cannot shoot in blind spot
        }

        if (dist < 150.f) {
            setStunned(4.0f);
            return;
        }
    }

    float preferredRange = 0.f;
    if (getName() == "Dragon") preferredRange = 400.f;
    else if (getName() == "Joker") preferredRange = 300.f;

    // Ranged AI: Keep Away / Kiting
    if (m_isRanged && dist < preferredRange - 50.f)
    {
        if (m_moveTimer >= m_moveInterval) {
            m_moveTimer = 0.f;
            int moveX = (dx > 0) ? -1 : (dx < 0 ? 1 : 0);
            int moveY = (dy > 0) ? -1 : (dy < 0 ? 1 : 0);
            
            // Joker runs away slower (60%)
            float speedMod = (getName() == "Joker") ? 0.3f : 0.5f; 
            
            // Dragon stays upper side
            if (getName() == "Dragon" && pos.y + moveY * 64.f > 450.f) moveY = -1;

            // Boundary Check
            sf::Vector2f nextPos = pos + sf::Vector2f(moveX * 64.f, moveY * 64.f);
            if (nextPos.x > 100 && nextPos.x < 1800 && nextPos.y > 100 && nextPos.y < 1000)
                move(moveX, moveY, cellSize * speedMod); 
        }
        if (canAttack()) this->attack(*target);
        return;
    }

    float attackRange = (m_isRanged) ? preferredRange + 50.f : cellSize * 1.5f;

    if (dist < attackRange)
    {
        if (canAttack()) this->attack(*target);
        if (m_isRanged) return; 
    }

    if (m_moveTimer < m_moveInterval) return;
    m_moveTimer = 0.f;

    if (dist > cellSize * 0.5f)
    {
        int moveX = (dx > 0) ? 1 : (dx < 0 ? -1 : 0);
        int moveY = (dy > 0) ? 1 : (dy < 0 ? -1 : 0);
        
        // Dragon stays upper side
        if (getName() == "Dragon" && pos.y + moveY * 64.f > 450.f) moveY = -1;

        // Boundary Check
        sf::Vector2f nextPos = pos + sf::Vector2f(moveX * 64.f, moveY * 64.f);
        if (nextPos.x > 100 && nextPos.x < 1800 && nextPos.y > 100 && nextPos.y < 1000)
            move(moveX, moveY, cellSize);
    }
}

Goblin::Goblin(float x, float y)
    : Enemy("Goblin", 60, 10, 3, x, y)
{
    m_prefix = "goblin";
    m_baseTextureName = "goblin";
    m_maxAttackFrames = 2;
    m_maxDeathFrames = 3;
    m_attackCooldown = 0.8f;
    m_isRanged = false;
    m_sizeScale = 0.70f;
}

int Goblin::attack(Character& target)
{
    if (!canAttack()) return 0;

    faceTarget(target);
    setState(State::ATTACK);
    resetAttackCooldown();

    float damage = m_attackDamage;
    if (rand() % 100 < 30) damage *= 2; // Critical hit logic
    target.takeDamage(damage);
    return static_cast<int>(damage);
}

Joker::Joker(float x, float y)
    : Enemy("Joker", 80, 18, 8, x, y)
{
    m_prefix = "joker";
    m_baseTextureName = "joker";
    m_maxAttackFrames = 3;
    m_maxDeathFrames = 2;
    m_attackCooldown = 1.0f;
    m_isRanged = true;
}

int Joker::attack(Character& target)
{
    if (!canAttack()) return 0;
    
    faceTarget(target);
    setState(State::ATTACK);
    resetAttackCooldown();
    m_currentTarget = &target;
    
    return 0; // No instant damage
}

Dragon::Dragon(float x, float y)
    : Enemy("Dragon", 600, 50, 20, x, y)
{
    m_prefix = "dragon";
    m_baseTextureName = "dragon";
    m_maxAttackFrames = 2;
    m_maxDeathFrames = 2;
    m_attackCooldown = 3.5f;
    m_isRanged = true;
    m_sizeScale = 3.2f;
}

int Dragon::attack(Character& target)
{
    if (!canAttack()) return 0;

    faceTarget(target);
    setState(State::ATTACK);
    resetAttackCooldown();

    m_currentTarget = &target;
    return 0; // No instant damage
}