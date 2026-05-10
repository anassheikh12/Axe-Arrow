#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

// ============================================================
//  Item  —  Abstract base for all collectible / equippable
//  objects that live inside an Inventory.
// ============================================================
class Item
{
public:
    explicit Item(const std::string& name,
                  const std::string& texturePath);

    virtual ~Item() = default;

    virtual std::string getType() const = 0; // "Weapon" / "Shield" / "Spell"

    const std::string& getName()        const { return m_name; }
    const sf::Sprite&  getSprite()      const { return m_sprite; }
    void               drawItem(sf::RenderWindow& window,
                                float x, float y) const;

protected:
    std::string m_name; // Name of the item
    sf::Sprite  m_sprite; // Sprite for rendering the item
};

// ============================================================
//  Weapon
// ============================================================
class Weapon : public Item
{
public:
    Weapon(const std::string& name,
           const std::string& texturePath,
           int                attackBonus);

    std::string getType()        const override { return "Weapon"; }
    int         getAttackBonus() const          { return m_attackBonus; }

private:
    int m_attackBonus;
};

// ============================================================
//  Shield
// ============================================================
class Shield : public Item
{
public:
    Shield(const std::string& name,
           const std::string& texturePath,
           int                defenseBonus);

    std::string getType()         const override { return "Shield"; }
    int         getDefenseBonus() const          { return m_defenseBonus; }

private:
    int m_defenseBonus;
};

// ============================================================
//  Spell
// ============================================================
class Spell : public Item
{
public:
    Spell(const std::string& name,
          const std::string& texturePath,
          int                magicDamage,
          int                manaCost);

    std::string getType()       const override { return "Spell"; }
    int         getMagicDamage() const          { return m_magicDamage; }
    int         getManaCost()    const          { return m_manaCost;    }

private:
    int m_magicDamage;
    int m_manaCost;
};
