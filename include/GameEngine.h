#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "AudioManager.h"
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
        SPLASH,
        LOADING,
        MAIN_MENU,
        MODE_SELECTION,
        HERO_SELECTION,
        PLAYING,
        SETTINGS,
        CODEX,
        PAUSED,
        GAME_OVER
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
    void initCodex();
    void initSettings();
    void initPause();

    // State-specific handlers
    void handleMenuInput(const sf::Event& event);
    void handleModeSelectionInput(const sf::Event& event);
    void handleHeroSelectionInput(const sf::Event& event);
    void handleSettingsInput(const sf::Event& event);
    void handleCodexInput(const sf::Event& event);
    void handlePauseInput(const sf::Event& event);
    void selectHero();
    void updateCursor(bool hovering);
    void updateMenuStyles();
    void updateModeStyles();
    void updateSelectionStyles();
    void updateSettingsStyles();
    void updatePauseStyles();
    void drawMenu();
    void drawHeroSelection();
    void drawBackground();
    void updateView(); // Letterboxing logic
    void startTransition(GameState nextState);
    void updateBackgroundTexture(const std::string& textureKey);

    void renderSettings();
    void renderCodex();
    void renderPause();
    void renderGameOverSummary();
    void renderLoading(); // New loading screen render logic
    void renderSplash();  // New splash screen render logic
    void initLoading();   // New loading screen init logic
    void initSplash();    // New splash screen init logic

    sf::RenderWindow m_window;
    sf::View         m_view;
    sf::Clock        m_clock;
    GameState        m_nextState;

    // Game Entities
    std::unique_ptr<Hero>  m_hero;
    std::unique_ptr<Hero>  m_ally;
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    std::unique_ptr<sf::Sprite>  m_backgroundSprite;

    GameState m_currentState;
    bool      m_isSolo;
    bool      m_pickingTeammate;
    bool      m_isTurnBased; // For future combat logic expansion

    // Menu UI elements
    sf::Font                     m_font;
    std::unique_ptr<sf::Sprite>  m_menuLogo;
    std::unique_ptr<sf::Text>    m_startButton;
    std::unique_ptr<sf::Text>    m_startButtonShadow;
    std::unique_ptr<sf::Text>    m_codexButton;
    std::unique_ptr<sf::Text>    m_codexShadow;
    std::unique_ptr<sf::Text>    m_settingsButton;
    std::unique_ptr<sf::Text>    m_settingsShadow;
    std::unique_ptr<sf::Text>    m_exitButton;
    std::unique_ptr<sf::Text>    m_exitShadow;
    
    // Settings UI elements
    std::unique_ptr<sf::Text>    m_settingsTitle;
    std::unique_ptr<sf::Text>    m_musicToggleText;
    std::unique_ptr<sf::Text>    m_sfxToggleText;
    std::unique_ptr<sf::Text>    m_difficultyToggleText;
    std::unique_ptr<sf::Text>    m_controlsListText;
    std::unique_ptr<sf::Text>    m_settingsBackButton;
    bool                         m_isMusicOn = true;
    bool                         m_isHardMode = false;
    float                        m_difficultyMultiplier = 1.0f;

    struct CodexEntry {
        std::string name;
        std::string tier;
        std::string hp;
        std::string damage;
        std::string cooldown;
        std::string type;
        std::string description;
        std::string textureKey;
        float scale;
    };

    // Codex UI elements
    std::vector<CodexEntry>      m_codexEntries;
    int                          m_codexIndex = 0;
    std::unique_ptr<sf::Sprite>  m_codexSprite;
    std::unique_ptr<sf::Text>    m_codexNameText;
    std::unique_ptr<sf::Text>    m_codexTierText;
    std::unique_ptr<sf::Text>    m_codexStatsText;
    std::unique_ptr<sf::Text>    m_codexLoreText;
    std::unique_ptr<sf::Text>    m_codexPromptText;
    sf::RectangleShape           m_codexSpriteBox;

    // Pause UI elements
    sf::RectangleShape           m_pauseOverlay;
    std::unique_ptr<sf::Text>    m_pauseTitle;
    std::unique_ptr<sf::Text>    m_resumeButton;
    std::unique_ptr<sf::Text>    m_pauseSettingsButton;
    std::unique_ptr<sf::Text>    m_quitToMenuButton;
    std::unique_ptr<sf::Text>    m_pauseExitButton;
    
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
    int m_wavesCleared = 0; // Fixed tracker for wave statistics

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
    
    // Summary Screen
    std::unique_ptr<sf::Text>    m_summaryCoinsText;
    std::unique_ptr<sf::Text>    m_summaryWavesText;
    std::unique_ptr<sf::Text>    m_summaryPromptText;
    sf::RectangleShape           m_summaryOverlay;
    int                          m_maxWaveSurvived = 0;
    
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
    
    // Loading Screen
    float m_loadingTimer = 0.0f;
    const float m_maxLoadingTime = 3.5f;
    std::unique_ptr<sf::Sprite> m_loadingBackground;
    sf::RectangleShape m_progressBarOuter;
    sf::RectangleShape m_progressBarInner;
    std::unique_ptr<sf::Text> m_loadingText;
    bool m_introSoundPlayed = false;

    // Splash Screen
    float m_splashTimer = 0.0f;
    const float m_maxSplashTime = 1.5f;
    std::unique_ptr<sf::Sprite> m_splashSprite;
    
    // SFML 3.0 Cursors are handled via sf::Cursor
    // sf::Cursor               m_handCursor; // Note: sf::Cursor doesn't have a default constructor in 3.0
};
