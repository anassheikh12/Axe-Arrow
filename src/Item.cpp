#include "Item.h"
#include "TextureManager.h"

// ============================================================
//  Item  —  Abstract base implementation
// ============================================================

Item::Item(const std::string& name, const std::string& texturePath)
    : m_name(name) // Initialize name
    , m_sprite(TextureManager::getInstance().getTexture(texturePath)) // Initialize sprite with texture from manager
{
}

void Item::drawItem(sf::RenderWindow& window, float x, float y) const
{
    sf::Sprite tempSprite = m_sprite;
    tempSprite.setPosition({x, y});
    window.draw(tempSprite);
}

// ============================================================
//  Weapon  —  Attack bonus item
// ============================================================

Weapon::Weapon(const std::string& name,
               const std::string& texturePath,
               int                attackBonus)
    : Item(name, texturePath)
    , m_attackBonus(attackBonus)
{
}

// ============================================================
//  Shield  —  Defense bonus item
// ============================================================

Shield::Shield(const std::string& name,
               const std::string& texturePath,
               int                defenseBonus)
    : Item(name, texturePath)
    , m_defenseBonus(defenseBonus)
{
}

// Definitions removed - already implemented in header as inline

// ============================================================
//  Spell  —  Magic attack item
// ============================================================

Spell::Spell(const std::string& name,
             const std::string& texturePath,
             int                magicDamage,
             int                manaCost)
    : Item(name, texturePath)
    , m_magicDamage(magicDamage)
    , m_manaCost(manaCost)
{
}

// Definitions removed - already implemented in header as inline