#include "Character.h"
#include "TextureManager.h"
#include "AudioManager.h"
#include <iostream>
#include <algorithm>

Character::Character(const std::string& name, float health, float attack, int defense, float x, float y)
    : Entity(x, y)
    , m_name(name)
    , m_maxHealth(health)
    , m_currentHealth(health)
    , m_attackDamage(attack)
    , m_defense(defense)
    , m_attackCooldown(1.0f)
    , m_attackCooldownTimer(1.0f) // Start ready to attack
    , m_isRanged(false)
{
}

void Character::move(int dx, int dy, float cellSize)
{
    if (m_currentState == State::DEATH || m_currentState == State::ATTACK || m_isStunned) return;

    if (dx != 0 || dy != 0) {
        setState(State::MOVING);
        if (dx > 0) m_facingRight = true;
        else if (dx < 0) m_facingRight = false;
        m_lastMoveDir = { static_cast<float>(dx), static_cast<float>(dy) };
    } else {
        setState(State::IDLE);
    }

    m_position.x += dx * cellSize;
    m_position.y += dy * cellSize;
    m_sprite.setPosition(m_position);
}

void Character::takeDamage(float dmg)
{
    if (m_currentHealth <= 0) return;

    float actualDmg = std::max(1.0f, dmg - (m_defense * 0.5f));
    m_currentHealth -= actualDmg;
    
    if (m_currentHealth <= 0) {
        m_currentHealth = 0;
        setState(State::DEATH);
    } else {
        AudioManager::playSound("hurt", 70.0f);
        setState(State::HURT);
        m_flashTimer = 0.2f;
        // Hit Stutter
        setStunned(0.3f);
    }
}

void Character::heal(float amount)
{
    if (m_currentHealth <= 0) return;
    m_currentHealth = std::min(m_maxHealth, m_currentHealth + amount);
}

void Character::setState(State state)
{
    if (m_currentState == State::DEATH) return;
    if (m_currentState == state) return;
    
    m_currentState = state;
    m_currentFrame = 0;
    m_animationTimer = 0.f;

    if (state == State::DEATH) {
        if (m_name == "Barbarian King") AudioManager::playSound("barb_death", 100.0f);
        else if (m_name == "Archer Queen") AudioManager::playSound("queen_death", 100.0f);
    }

    if (state == State::ATTACK) m_hasSpawnedProjectile = false;
}

void Character::update(float deltaTime)
{
    if (m_flashTimer > 0.f) {
        m_flashTimer -= deltaTime;
        m_sprite.setColor(sf::Color::Red);
    } else {
        m_sprite.setColor(sf::Color::White);
    }

    // Update Attack Cooldown
    m_attackCooldownTimer += deltaTime;

    // --- Hit Stutter (Stun) ---
    if (m_isStunned) {
        m_stunTimer -= deltaTime;
        if (m_stunTimer <= 0.f) {
            m_stunTimer = 0.f;
            m_isStunned = false;
        }
    }

    // --- Barbarian Dash (Combat Rush) ---
    if (m_currentState == State::ATTACK && m_name == "Barbarian King" && m_animationTimer < 0.2f) {
        float dashSpeed = 250.f * 1.2f; // Reduced dash distance
        m_position += m_lastMoveDir * dashSpeed * deltaTime;
        m_sprite.setPosition(m_position);
    }

    // 1. Accumulate Animation Delta Time
    m_animationTimer += deltaTime;

    // 2. State-Based Texture Assignment
    std::string textureKey = "";
    int maxFrames = 1;
    bool loops = true;

    switch (m_currentState) {
        case State::IDLE:
        case State::MOVING:
            textureKey = m_baseTextureName; 
            m_currentFrame = 0;
            maxFrames = 1;
            break;

        case State::ATTACK:
            textureKey = m_prefix + "_attack" + std::to_string(m_currentFrame); 
            maxFrames = m_maxAttackFrames;
            loops = true;
            break;

        case State::HURT:
            textureKey = m_prefix + "_hurt"; 
            m_currentFrame = 0;
            maxFrames = 1;
            if (m_animationTimer >= 0.25f) {
                setState(State::IDLE);
            }
            break;

        case State::DEATH:
            textureKey = m_prefix + "_death" + std::to_string(m_currentFrame);
            maxFrames = m_maxDeathFrames;
            loops = false;
            break;
    }

    // 3. Frame Update Timing (0.15s per frame)
    if (maxFrames > 1 && m_animationTimer >= 0.15f) {
        if (loops || m_currentFrame < maxFrames - 1) {
            m_animationTimer = 0.0f;
            m_currentFrame++;
        }
        
        if (m_currentFrame >= maxFrames) {
            if (loops) {
                m_currentFrame = 0;
                if (m_currentState == State::ATTACK) {
                    setState(State::IDLE); 
                }
            } else {
                m_currentFrame = maxFrames - 1; 
            }
        }
    }

    // 4. Vanishing body logic
    if (m_currentState == State::DEATH && m_currentFrame == maxFrames - 1) {
        if (m_animationTimer >= 1.0f) m_isVisible = false;
    }

    // 5. Texture & Scale Application
    if (!textureKey.empty() && m_isVisible) {
        sf::Texture& currentTex = TextureManager::get(textureKey);
        
        if ((m_baseSize.x == 0 || m_baseSize.y == 0) && !m_baseTextureName.empty()) {
            m_baseSize = TextureManager::get(m_baseTextureName).getSize();
        }

        m_sprite.setTexture(currentTex, true);
        
        if (m_baseSize.x > 0 && m_baseSize.y > 0) {
            float scaleX = (static_cast<float>(m_baseSize.x) / currentTex.getSize().x) * m_sizeScale;
            float scaleY = (static_cast<float>(m_baseSize.y) / currentTex.getSize().y) * m_sizeScale;
            
            if (m_currentState == State::DEATH && m_currentFrame == maxFrames - 1) {
                scaleX *= 0.85f;
                scaleY *= 0.40f; // Significant squash for "laying down" look
            }

            if (!m_facingRight) scaleX = -scaleX;
            m_sprite.setScale({scaleX, scaleY});
            
            float originY = static_cast<float>(currentTex.getSize().y);
            if (m_currentState == State::DEATH && m_currentFrame == maxFrames - 1) {
                originY -= 20.f; // Moves the sprite even lower
            }
            m_sprite.setOrigin({currentTex.getSize().x / 2.f, originY});
        }
    }
}

void Character::drawHealthBar(sf::RenderWindow& window) const
{
    if (!m_isVisible || m_currentHealth <= 0) return;

    const float barWidth = 64.f;
    const float barHeight = 6.f;
    const float yOffset = 10.f;

    sf::RectangleShape background({barWidth, barHeight});
    background.setFillColor(sf::Color(50, 50, 50));
    background.setOrigin({barWidth / 2.f, barHeight});
    background.setPosition({m_position.x, m_position.y - m_baseSize.y - yOffset});

    float healthPercent = m_currentHealth / m_maxHealth;
    sf::RectangleShape foreground({barWidth * healthPercent, barHeight});
    foreground.setFillColor(sf::Color::Green);
    foreground.setOrigin({barWidth / 2.f, barHeight});
    foreground.setPosition({m_position.x, m_position.y - m_baseSize.y - yOffset});

    window.draw(background);
    window.draw(foreground);
}