#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include <optional>
#include "Hero.h"
#include "Enemy.h"
#include "Projectile.h"
#include "Loot.h"
#include <vector>
#include <memory>
#include "Item.h"

// ============================================================
//  GameEngine  —  Manages the game window, loop, and entities.
// ============================================================
class GameEngine
{
public:
    enum class GameState
    {
        MENU,
        MODE_SELECTION,
        HERO_SELECTION,
        GAMEPLAY,
        // Add other states like PAUSE, GAME_OVER later if needed
    };

    GameEngine();
    ~GameEngine();

    // The main game loop
    void run();

private:
    // Game loop stages
    void processInput();
    void update(float deltaTime);
    void render();

    // Initialization helpers
    void initWindow();
    void initWorld();
    void initMenu();

    // State-specific handlers
    void handleMenuInput(const sf::Event& event);
    void handleModeSelectionInput(const sf::Event& event);
    void handleHeroSelectionInput(const sf::Event& event);
    void selectHero();
    void updateCursor(bool hovering);
    void updateMenuStyles();
    void updateModeStyles();
    void updateSelectionStyles();
    void drawMenu();
    void drawHeroSelection();
    void drawBackground();
    void updateView(); // Letterboxing logic
    void startTransition(GameState nextState);

    sf::RenderWindow m_window;
    sf::View         m_view;
    sf::Clock        m_clock;
    GameState        m_nextState;

    // Game Entities
    std::unique_ptr<Hero>  m_hero;
    std::unique_ptr<Hero>  m_ally;
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    std::unique_ptr<class Map>   m_map;

    GameState m_currentState;
    bool      m_isSolo;
    bool      m_pickingTeammate;
    bool      m_isTurnBased; // For future combat logic expansion

    // Menu UI elements
    sf::Font                     m_font;
    std::unique_ptr<sf::Sprite>  m_menuLogo;
    std::unique_ptr<sf::Text>    m_startButton;
    std::unique_ptr<sf::Text>    m_startButtonShadow;
    std::unique_ptr<sf::Text>    m_exitButton;
    std::unique_ptr<sf::Text>    m_exitShadow;
    
    // Hero Selection UI elements
    std::unique_ptr<sf::Text>    m_selectionTitle;
    std::unique_ptr<sf::Text>    m_bkButton; // Barbarian King
    std::unique_ptr<sf::Text>    m_bkShadow;
    std::unique_ptr<sf::Text>    m_aqButton; // Archer Queen
    std::unique_ptr<sf::Text>    m_aqShadow;
    
    // Mode Selection UI elements
    std::unique_ptr<sf::Text>    m_modeTitle;
    std::unique_ptr<sf::Text>    m_soloButton;
    std::unique_ptr<sf::Text>    m_soloShadow;
    std::unique_ptr<sf::Text>    m_teamButton;
    std::unique_ptr<sf::Text>    m_teamShadow;

    // Preview sprites for selection
    std::unique_ptr<sf::Sprite>  m_bkPreview;
    std::unique_ptr<sf::Sprite>  m_aqPreview;

    // Control Indicator
    std::vector<std::unique_ptr<Projectile>> m_projectiles;
    sf::Texture m_arrowTex;
    sf::Texture m_knifeTex;
    sf::Texture m_fireballTex;
    sf::Texture m_explosionTex;

    struct Explosion {
        sf::Sprite sprite;
        float timer;
        bool dealtDamage;
        Explosion(const sf::Texture& tex) : sprite(tex), timer(0.5f), dealtDamage(false) {}
    };
    std::vector<Explosion> m_explosions;

    std::vector<std::unique_ptr<Loot>> m_lootDrops;
    int m_gold = 0;

    void spawnProjectile(Character* shooter, Character* target, const std::string& type);
    void spawnExplosion(sf::Vector2f pos);
    void spawnEnemy(const std::string& type, float x, float y, float sizeScale = -1.0f, float hpScale = 1.0f, bool isBoss = false);
    void startNextWave();
    void updateWaveLogic(float deltaTime);
    void drawHUD();
    void drawBossHPBar(sf::RenderWindow& window, const Enemy& boss, float topOffset = 20.f);
    void spawnLoot(const std::string& enemyName, sf::Vector2f pos, bool isBoss);
    void collectLoot(LootType type);
    void resetGameState();

    sf::ConvexShape              m_controlIndicator;

    int                          m_selectedMenuItem; // 0: Start, 1: Exit OR 0: BK, 1: AQ
    
    // Transition and UI Effects
    float                        m_transitionTimer;
    float                        m_totalTime; // For background animations
    bool                         m_isTransitioning;
    sf::RectangleShape           m_fadeOverlay;
    float                        m_fadeAlpha;
    std::unique_ptr<sf::Text>    m_gameOverText;
    std::unique_ptr<sf::Text>    m_victoryText;
    std::unique_ptr<sf::Text>    m_waveClearedText;
    float                        m_gameOverTimer = 0.f;
    float                        m_waveTimer = 0.f;
    float                        m_spawnTimer = 0.f;
    int                          m_currentWave = 0;
    int                          m_enemiesSpawned = 0;
    int                          m_waveQuota = 0;
    bool                         m_isGameOver = false;
    bool                         m_isVictory = false;
    bool                         m_waveTransitionActive = false;
    bool                         m_waveStarting = true;
    sf::Vector2f                 m_shakeOffset;
    
    // Boss HUD Elements
    sf::RectangleShape           m_bossBarBG;
    sf::RectangleShape           m_bossBarFill;
    std::unique_ptr<sf::Text>    m_bossLabel;
    
    // Menu Decorative Scene
    struct BackgroundDecoration {
        std::unique_ptr<sf::Sprite> sprite;
        sf::Vector2f basePos;
        bool isFlying;
        float hoverOffset;
    };
    std::vector<BackgroundDecoration> m_menuDecorations;
    
    // Audio and Input
    sf::Music                    m_menuMusic;
    sf::Music                    m_battleMusic;
    // SFML 3.0 Cursors are handled via sf::Cursor
    // sf::Cursor               m_handCursor; // Note: sf::Cursor doesn't have a default constructor in 3.0
};
