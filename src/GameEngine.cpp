#include "GameEngine.h"
#include "TextureManager.h"
#include "Character.h"
#include <iostream>
#include <ctime>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <random>

// ============================================================
//  GameEngine  —  Main game loop implementation
// ============================================================

GameEngine::GameEngine()
    : m_window(sf::VideoMode::getFullscreenModes()[0], "RPG Battle Game", sf::State::Fullscreen)
    , m_view(sf::FloatRect({0.f, 0.f}, {static_cast<float>(m_window.getSize().x), static_cast<float>(m_window.getSize().y)}))
    , m_currentState(GameState::SPLASH)
    , m_nextState(GameState::SPLASH)
    , m_isSolo(true)
    , m_pickingTeammate(false)
    , m_selectedMenuItem(0)
    , m_transitionTimer(0.f)
    , m_totalTime(0.f)
    , m_isTransitioning(false)
    , m_fadeAlpha(0.f)
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    initWindow();
    initSplash();
    initLoading();
    initWorld();
    initMenu(); 
    initCodex();
    initSettings();
    initPause();
    
    m_fadeOverlay.setSize(sf::Vector2f(m_window.getSize()));
    m_fadeOverlay.setFillColor(sf::Color(0, 0, 0, 0));
    
    // Load short sound effects
    AudioManager::loadSound("hurt", "audio/classic_hurt.wav");
    AudioManager::loadSound("coin", "audio/coinpickup.wav");
    AudioManager::loadSound("potion", "audio/potionpickup.wav");
    AudioManager::loadSound("explosion", "audio/explosion.wav");
    AudioManager::loadSound("barb_death", "audio/barbdeath.wav");
    AudioManager::loadSound("queen_death", "audio/queendeath.wav");

    // Start Menu Music (will be triggered after loading)

    m_arrowTex = TextureManager::get("queen_arrow");
    m_knifeTex = TextureManager::get("joker_dagger");
    m_fireballTex = TextureManager::get("dragon_fireball");
    m_explosionTex = TextureManager::get("explosion");
    updateBackgroundTexture("bg1");
}

GameEngine::~GameEngine() {}

void GameEngine::initWindow()
{
    m_window.setVerticalSyncEnabled(true);
    m_view.setSize(sf::Vector2f(m_window.getSize()));
    m_view.setCenter(sf::Vector2f(m_window.getSize()) / 2.f);
    m_window.setView(m_view);

    if (!m_font.openFromFile("fonts/medieval.ttf")) m_font.openFromFile("fonts/arial.ttf");
    
    m_gameOverText = std::make_unique<sf::Text>(m_font, "DEFEAT", 120);
    m_gameOverText->setFillColor(sf::Color(220, 20, 60)); // Crimson Red
    m_gameOverText->setOutlineColor(sf::Color::Black);
    m_gameOverText->setOutlineThickness(4.f);
    
    m_controlIndicator.setOutlineColor(sf::Color::Black);

    m_victoryText = std::make_unique<sf::Text>(m_font, "VICTORY!", 120);
    m_victoryText->setFillColor(sf::Color(255, 215, 0)); // Gold
    m_victoryText->setOutlineColor(sf::Color::Black);
    m_victoryText->setOutlineThickness(4.f);
    
    // Summary Screen UI
    m_summaryOverlay.setSize(sf::Vector2f(m_window.getSize()));
    m_summaryOverlay.setFillColor(sf::Color(0, 0, 0, 150));
    
    m_summaryCoinsText = std::make_unique<sf::Text>(m_font, "", 48);
    m_summaryCoinsText->setFillColor(sf::Color(255, 215, 0));
    m_summaryCoinsText->setOutlineColor(sf::Color::Black);
    m_summaryCoinsText->setOutlineThickness(2.f);
    
    m_summaryWavesText = std::make_unique<sf::Text>(m_font, "", 40);
    m_summaryWavesText->setFillColor(sf::Color::White);
    m_summaryWavesText->setOutlineColor(sf::Color::Black);
    m_summaryWavesText->setOutlineThickness(2.f);
    
    m_summaryPromptText = std::make_unique<sf::Text>(m_font, "Press [R] to Restart  |  [ESC] to Exit", 30);
    m_summaryPromptText->setFillColor(sf::Color(200, 200, 200));
    m_summaryPromptText->setOutlineColor(sf::Color::Black);
    m_summaryPromptText->setOutlineThickness(1.f);
    
    m_waveClearedText = std::make_unique<sf::Text>(m_font, "WAVE CLEARED", 80);
    m_waveClearedText->setFillColor(sf::Color(255, 215, 0)); // Bright Gold
    m_waveClearedText->setOutlineColor(sf::Color::Black);
    m_waveClearedText->setOutlineThickness(3.f);

    m_bossLabel = std::make_unique<sf::Text>(m_font, "", 24);
    m_bossLabel->setFillColor(sf::Color::White);

    m_bossBarBG.setFillColor(sf::Color(40, 40, 40));
    m_bossBarBG.setSize({600.f, 30.f});
    m_bossBarFill.setFillColor(sf::Color(200, 0, 0));

    try {
        TextureManager::get("barbarian_king");
        TextureManager::get("archer_queen");
        TextureManager::get("goblin");
        TextureManager::get("joker");
        TextureManager::get("dragon");
        TextureManager::get("heading");
        TextureManager::get("map_tileset");
        
        // Preload Attack frames
        for(int i=0; i<4; ++i) TextureManager::get("barbarian_attack" + std::to_string(i));
        for(int i=0; i<3; ++i) TextureManager::get("queen_attack" + std::to_string(i));
        for(int i=0; i<2; ++i) TextureManager::get("goblin_attack" + std::to_string(i));
        for(int i=0; i<3; ++i) TextureManager::get("joker_attack" + std::to_string(i));
        for(int i=0; i<2; ++i) TextureManager::get("dragon_attack" + std::to_string(i));

        // Preload Death frames
        for(int i=0; i<2; ++i) TextureManager::get("barbarian_death" + std::to_string(i));
        for(int i=0; i<3; ++i) TextureManager::get("queen_death" + std::to_string(i));
        for(int i=0; i<3; ++i) TextureManager::get("goblin_death" + std::to_string(i));
        for(int i=0; i<2; ++i) TextureManager::get("joker_death" + std::to_string(i));
        for(int i=0; i<2; ++i) TextureManager::get("dragon_death" + std::to_string(i));

        // Preload Hurt frames
        TextureManager::get("barbarian_hurt");
        TextureManager::get("queen_hurt");
        TextureManager::get("goblin_hurt");
        TextureManager::get("joker_hurt");
        TextureManager::get("dragon_hurt");

    } catch (...) {}
}

void GameEngine::startTransition(GameState nextState) { m_nextState = nextState; m_isTransitioning = true; m_transitionTimer = 0.4f; m_fadeAlpha = 0.f; }

void GameEngine::initWorld()
{
    sf::Vector2f sz = sf::Vector2f(m_window.getSize());
    // m_map = std::make_unique<Map>(60, 40, sz.y / 2.f); // Removed for single-image background
    
    m_enemies.clear();
    m_currentWave = 0;
    m_isGameOver = false;
    m_isVictory = false;
    m_waveTransitionActive = false;
    m_waveStarting = true;
    m_waveTimer = 3.0f;
}

void GameEngine::initMenu()
{
    sf::Vector2f windowSize = sf::Vector2f(m_window.getSize());
    float centerX = windowSize.x / 2.f;
    float leftShiftX = windowSize.x * 0.28f; // Move UI to the left to clear the barbarian on the right

    m_menuLogo = std::make_unique<sf::Sprite>(TextureManager::getInstance().getTexture("pics/heading.png"));
    m_menuLogo->setScale({1.1f, 1.1f}); m_menuLogo->setOrigin({m_menuLogo->getLocalBounds().size.x / 2.f, m_menuLogo->getLocalBounds().size.y / 2.f});
    m_menuLogo->setPosition(sf::Vector2f(leftShiftX, windowSize.y * 0.25f));

    auto setupTextWithShadow = [&](std::unique_ptr<sf::Text>& text, std::unique_ptr<sf::Text>& shadow, const std::string& str, int size, sf::Vector2f pos, sf::Color color) {
        shadow = std::make_unique<sf::Text>(m_font, str, size);
        shadow->setFillColor(sf::Color(0, 0, 0, 200)); shadow->setOrigin({shadow->getLocalBounds().size.x / 2.f, shadow->getLocalBounds().size.y / 2.f});
        shadow->setPosition(pos + sf::Vector2f(4.f, 4.f));
        text = std::make_unique<sf::Text>(m_font, str, size);
        text->setFillColor(color); text->setOrigin({text->getLocalBounds().size.x / 2.f, text->getLocalBounds().size.y / 2.f});
        text->setPosition(pos);
    };

    setupTextWithShadow(m_startButton, m_startButtonShadow, "START ADVENTURE", 50, sf::Vector2f(leftShiftX, windowSize.y * 0.45f), sf::Color::White);
    setupTextWithShadow(m_codexButton, m_codexShadow, "CHARACTERS & LOOT", 50, sf::Vector2f(leftShiftX, windowSize.y * 0.55f), sf::Color::White);
    setupTextWithShadow(m_settingsButton, m_settingsShadow, "SETTINGS", 50, sf::Vector2f(leftShiftX, windowSize.y * 0.65f), sf::Color::White);
    setupTextWithShadow(m_exitButton, m_exitShadow, "EXIT TO DESKTOP", 50, sf::Vector2f(leftShiftX, windowSize.y * 0.75f), sf::Color::White);

    m_modeTitle = std::make_unique<sf::Text>(m_font, "SELECT GAME MODE", 80);
    m_modeTitle->setFillColor(sf::Color::White); 
    m_modeTitle->setOutlineColor(sf::Color::Black);
    m_modeTitle->setOutlineThickness(3.f);
    m_modeTitle->setOrigin({m_modeTitle->getLocalBounds().size.x / 2.f, m_modeTitle->getLocalBounds().size.y / 2.f});
    m_modeTitle->setPosition(sf::Vector2f(centerX, windowSize.y * 0.25f));

    setupTextWithShadow(m_soloButton, m_soloShadow, "GO SOLO", 60, sf::Vector2f(centerX, windowSize.y * 0.5f), sf::Color::White);
    setupTextWithShadow(m_teamButton, m_teamShadow, "TEAM UP", 60, sf::Vector2f(centerX, windowSize.y * 0.65f), sf::Color::White);

    m_selectionTitle = std::make_unique<sf::Text>(m_font, "CHOOSE YOUR HERO", 90);
    m_selectionTitle->setFillColor(sf::Color::White);
    m_selectionTitle->setOutlineColor(sf::Color::Black);
    m_selectionTitle->setOutlineThickness(3.f);
    m_selectionTitle->setOrigin({m_selectionTitle->getLocalBounds().size.x / 2.f, m_selectionTitle->getLocalBounds().size.y / 2.f});
    m_selectionTitle->setPosition(sf::Vector2f(centerX, windowSize.y * 0.2f));

    setupTextWithShadow(m_bkButton, m_bkShadow, "BARBARIAN KING", 40, sf::Vector2f(centerX - 280.f, windowSize.y * 0.75f), sf::Color::White);
    setupTextWithShadow(m_aqButton, m_aqShadow, "ARCHER QUEEN", 40, sf::Vector2f(centerX + 280.f, windowSize.y * 0.75f), sf::Color::White);

    m_bkPreview = std::make_unique<sf::Sprite>(TextureManager::getInstance().getTexture("pics/barbarian_king.png"));
    m_bkPreview->setScale({1.7f, 1.7f}); m_bkPreview->setOrigin({m_bkPreview->getLocalBounds().size.x / 2.f, m_bkPreview->getLocalBounds().size.y / 2.f});
    m_bkPreview->setPosition(sf::Vector2f(windowSize.x / 2.f - 280.f, windowSize.y * 0.55f));

    m_aqPreview = std::make_unique<sf::Sprite>(TextureManager::getInstance().getTexture("pics/archer_queen.png"));
    m_aqPreview->setScale({1.7f, 1.7f}); m_aqPreview->setOrigin({m_aqPreview->getLocalBounds().size.x / 2.f, m_aqPreview->getLocalBounds().size.y / 2.f});
    m_aqPreview->setPosition(sf::Vector2f(windowSize.x / 2.f + 280.f, windowSize.y * 0.55f));

    m_menuDecorations.clear();

    updateMenuStyles();
}

void GameEngine::initCodex()
{
    m_codexEntries = {
        {"Barbarian King", "HERO", "300", "40", "0.5s", "Melee", "Heavy melee fighter with combat rush dash.", "pics/barbarian_king.png", 3.0f},
        {"Archer Queen", "HERO", "180", "25", "0.9s", "Ranged", "Ranged expert with rapid arrow fire.", "pics/archer_queen.png", 3.0f},
        {"Goblin", "ENEMY", "60", "10", "0.8s", "Melee", "Weak but fast melee unit. Small crit chance.", "pics/goblin.png", 3.0f},
        {"Joker", "ENEMY", "80", "18", "1.0s", "Ranged", "Ranged trickster that throws daggers.", "pics/joker.png", 3.0f},
        {"Dragon", "BOSS", "600", "50", "3.5s", "Ranged", "Massive fire-breathing boss. Avoid its fireballs!", "pics/dragon.png", 5.0f},
        {"Heal Potion", "LOOT", "N/A", "N/A", "N/A", "Pickup", "Restores a significant amount of Health.", "pics/heal_potion.png", 1.0f},
        {"Speed Potion", "LOOT", "N/A", "N/A", "N/A", "Pickup", "Increases movement speed by 1.5x.", "pics/speed_potion.png", 1.0f},
        {"Strength Potion", "LOOT", "N/A", "N/A", "N/A", "Pickup", "Doubles attack damage for a duration.", "pics/strength_potion.png", 1.0f},
        {"Gold Chest", "LOOT", "N/A", "N/A", "N/A", "Pickup", "Contains a large amount of Gold.", "pics/coin_box.png", 1.0f}
    };

    sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
    
    m_codexSpriteBox.setSize({400.f, 400.f});
    m_codexSpriteBox.setFillColor(sf::Color(30, 30, 30));
    m_codexSpriteBox.setOutlineColor(sf::Color::White);
    m_codexSpriteBox.setOutlineThickness(2.f);
    m_codexSpriteBox.setOrigin({200.f, 200.f});
    m_codexSpriteBox.setPosition({winSize.x * 0.3f, winSize.y * 0.5f});

    m_codexSprite = std::make_unique<sf::Sprite>(TextureManager::getInstance().getTexture("pics/heading.png"));
    
    m_codexNameText = std::make_unique<sf::Text>(m_font, "", 60);
    m_codexNameText->setFillColor(sf::Color(255, 215, 0));
    m_codexNameText->setPosition({winSize.x * 0.55f, winSize.y * 0.25f});

    m_codexTierText = std::make_unique<sf::Text>(m_font, "", 30);
    m_codexTierText->setFillColor(sf::Color(200, 200, 200));
    m_codexTierText->setPosition({winSize.x * 0.55f, winSize.y * 0.33f});

    m_codexStatsText = std::make_unique<sf::Text>(m_font, "", 35);
    m_codexStatsText->setFillColor(sf::Color::White);
    m_codexStatsText->setPosition({winSize.x * 0.55f, winSize.y * 0.45f});

    m_codexLoreText = std::make_unique<sf::Text>(m_font, "", 28);
    m_codexLoreText->setFillColor(sf::Color(180, 180, 180));
    m_codexLoreText->setPosition({winSize.x * 0.55f, winSize.y * 0.65f});

    m_codexPromptText = std::make_unique<sf::Text>(m_font, "Use Arrow Keys to Cycle | [ESC] Back to Menu", 24);
    m_codexPromptText->setFillColor(sf::Color::White);
    m_codexPromptText->setOrigin({m_codexPromptText->getLocalBounds().size.x / 2.f, 0.f});
    m_codexPromptText->setPosition({winSize.x / 2.f, winSize.y * 0.9f});
}

void GameEngine::initSettings()
{
    sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
    float centerX = winSize.x / 2.f;

    m_settingsTitle = std::make_unique<sf::Text>(m_font, "SETTINGS", 80);
    m_settingsTitle->setFillColor(sf::Color::White);
    m_settingsTitle->setOrigin({m_settingsTitle->getLocalBounds().size.x / 2.f, 0.f});
    m_settingsTitle->setPosition({centerX, winSize.y * 0.15f});

    m_musicToggleText = std::make_unique<sf::Text>(m_font, "Music: ON", 50);
    m_musicToggleText->setPosition({centerX, winSize.y * 0.35f});

    m_sfxToggleText = std::make_unique<sf::Text>(m_font, "SFX: ON", 50);
    m_sfxToggleText->setPosition({centerX, winSize.y * 0.43f});

    m_difficultyToggleText = std::make_unique<sf::Text>(m_font, "Difficulty: NORMAL", 50);
    m_difficultyToggleText->setPosition({centerX, winSize.y * 0.51f});

    std::string ctrlStr = "CONTROLS\n\nW, A, S, D  -  Move\nSPACE  -  Attack / Dash\nESC  -  Pause Game";
    m_controlsListText = std::make_unique<sf::Text>(m_font, ctrlStr, 30);
    m_controlsListText->setFillColor(sf::Color(200, 200, 200));
    m_controlsListText->setOrigin({m_controlsListText->getLocalBounds().size.x / 2.f, 0.f});
    m_controlsListText->setPosition({centerX, winSize.y * 0.6f});

    m_settingsBackButton = std::make_unique<sf::Text>(m_font, "BACK TO MENU", 40);
    m_settingsBackButton->setPosition({centerX, winSize.y * 0.85f});

    updateSettingsStyles();
}

void GameEngine::initPause()
{
    sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
    float centerX = winSize.x / 2.f;

    m_pauseOverlay.setSize(winSize);
    m_pauseOverlay.setFillColor(sf::Color(0, 0, 0, 150));

    m_pauseTitle = std::make_unique<sf::Text>(m_font, "PAUSED", 100);
    m_pauseTitle->setFillColor(sf::Color::White);
    m_pauseTitle->setOrigin({m_pauseTitle->getLocalBounds().size.x / 2.f, 0.f});
    m_pauseTitle->setPosition({centerX, winSize.y * 0.2f});

    m_resumeButton = std::make_unique<sf::Text>(m_font, "RESUME GAME", 50);
    m_resumeButton->setPosition({centerX, winSize.y * 0.45f});

    m_pauseSettingsButton = std::make_unique<sf::Text>(m_font, "SETTINGS", 50);
    m_pauseSettingsButton->setPosition({centerX, winSize.y * 0.55f});

    m_quitToMenuButton = std::make_unique<sf::Text>(m_font, "QUIT TO MENU", 50);
    m_quitToMenuButton->setPosition({centerX, winSize.y * 0.65f});

    m_pauseExitButton = std::make_unique<sf::Text>(m_font, "EXIT TO DESKTOP", 50);
    m_pauseExitButton->setPosition({centerX, winSize.y * 0.75f});

    updatePauseStyles();
}

void GameEngine::updateCursor(bool hovering) { static std::optional<sf::Cursor> hand = sf::Cursor::createFromSystem(sf::Cursor::Type::Hand), arrow = sf::Cursor::createFromSystem(sf::Cursor::Type::Arrow); if (hand && arrow) m_window.setMouseCursor(hovering ? *hand : *arrow); }

void GameEngine::handleMenuInput(const sf::Event& event)
{
    if (m_isTransitioning) return;
    bool hovering = false;
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if(k->code==sf::Keyboard::Key::W||k->code==sf::Keyboard::Key::Up) m_selectedMenuItem = (m_selectedMenuItem + 3) % 4;
        else if(k->code==sf::Keyboard::Key::S||k->code==sf::Keyboard::Key::Down) m_selectedMenuItem = (m_selectedMenuItem + 1) % 4;
        else if(k->code==sf::Keyboard::Key::Enter||k->code==sf::Keyboard::Key::Space){
            if(m_selectedMenuItem==0) startTransition(GameState::MODE_SELECTION);
            else if(m_selectedMenuItem==1) startTransition(GameState::CODEX);
            else if(m_selectedMenuItem==2) { m_selectedMenuItem = 0; startTransition(GameState::SETTINGS); }
            else m_window.close();
        } else if(k->code==sf::Keyboard::Key::Escape) m_window.close();
        updateMenuStyles();
    }
    if (const auto* m = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f p = m_window.mapPixelToCoords(m->position);
        if(m_startButton->getGlobalBounds().contains(p)){m_selectedMenuItem=0;hovering=true;}
        else if(m_codexButton->getGlobalBounds().contains(p)){m_selectedMenuItem=1;hovering=true;}
        else if(m_settingsButton->getGlobalBounds().contains(p)){m_selectedMenuItem=2;hovering=true;}
        else if(m_exitButton->getGlobalBounds().contains(p)){m_selectedMenuItem=3;hovering=true;}
        updateMenuStyles(); updateCursor(hovering);
    }
    if (const auto* c = event.getIf<sf::Event::MouseButtonPressed>()) {
        if(c->button==sf::Mouse::Button::Left){
            sf::Vector2f p = m_window.mapPixelToCoords(c->position);
            if(m_startButton->getGlobalBounds().contains(p)) startTransition(GameState::MODE_SELECTION);
            else if(m_codexButton->getGlobalBounds().contains(p)) startTransition(GameState::CODEX);
            else if(m_settingsButton->getGlobalBounds().contains(p)) { m_selectedMenuItem = 0; startTransition(GameState::SETTINGS); }
            else if(m_exitButton->getGlobalBounds().contains(p)) m_window.close();
        }
    }
}

void GameEngine::handleSettingsInput(const sf::Event& event)
{
    if (m_isTransitioning) return;
    bool hovering = false;
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if(k->code==sf::Keyboard::Key::W||k->code==sf::Keyboard::Key::Up) m_selectedMenuItem = (m_selectedMenuItem + 3) % 4;
        else if(k->code==sf::Keyboard::Key::S||k->code==sf::Keyboard::Key::Down) m_selectedMenuItem = (m_selectedMenuItem + 1) % 4;
        else if(k->code==sf::Keyboard::Key::Enter||k->code==sf::Keyboard::Key::Space){
            if(m_selectedMenuItem == 0) {
                AudioManager::toggleMusic();
            } else if(m_selectedMenuItem == 1) {
                AudioManager::toggleSFX();
            } else if(m_selectedMenuItem == 2) {
                m_isHardMode = !m_isHardMode;
                m_difficultyMultiplier = m_isHardMode ? 1.2f : 1.0f;
                if (m_difficultyToggleText) m_difficultyToggleText->setString(m_isHardMode ? "Difficulty: HARD" : "Difficulty: NORMAL");
            } else {
                startTransition(GameState::MAIN_MENU);
            }
        } else if(k->code==sf::Keyboard::Key::Escape) startTransition(GameState::MAIN_MENU);
        updateSettingsStyles();
    }
    if (const auto* m = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f p = m_window.mapPixelToCoords(m->position);
        if(m_musicToggleText->getGlobalBounds().contains(p)){m_selectedMenuItem=0;hovering=true;}
        else if(m_difficultyToggleText->getGlobalBounds().contains(p)){m_selectedMenuItem=1;hovering=true;}
        else if(m_settingsBackButton->getGlobalBounds().contains(p)){m_selectedMenuItem=2;hovering=true;}
        updateSettingsStyles(); updateCursor(hovering);
    }
    if (const auto* c = event.getIf<sf::Event::MouseButtonPressed>()) {
        if(c->button==sf::Mouse::Button::Left){
            sf::Vector2f p = m_window.mapPixelToCoords(c->position);
            if(m_musicToggleText->getGlobalBounds().contains(p)) {
                AudioManager::toggleMusic();
            } else if(m_sfxToggleText->getGlobalBounds().contains(p)) {
                AudioManager::toggleSFX();
            } else if(m_difficultyToggleText->getGlobalBounds().contains(p)) {
                m_isHardMode = !m_isHardMode;
                m_difficultyMultiplier = m_isHardMode ? 1.2f : 1.0f;
                if (m_difficultyToggleText) m_difficultyToggleText->setString(m_isHardMode ? "Difficulty: HARD" : "Difficulty: NORMAL");
            } else if(m_settingsBackButton->getGlobalBounds().contains(p)) startTransition(GameState::MAIN_MENU);
        }
    }
}

void GameEngine::handleCodexInput(const sf::Event& event)
{
    if (m_isTransitioning) return;
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if(k->code==sf::Keyboard::Key::Left || k->code==sf::Keyboard::Key::A) m_codexIndex = (m_codexIndex + (int)m_codexEntries.size() - 1) % (int)m_codexEntries.size();
        else if(k->code==sf::Keyboard::Key::Right || k->code==sf::Keyboard::Key::D) m_codexIndex = (m_codexIndex + 1) % (int)m_codexEntries.size();
        else if(k->code==sf::Keyboard::Key::Escape) startTransition(GameState::MAIN_MENU);
    }
}

void GameEngine::handlePauseInput(const sf::Event& event)
{
    if (m_isTransitioning) return;
    bool hovering = false;
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) {
        if(k->code==sf::Keyboard::Key::W||k->code==sf::Keyboard::Key::Up) m_selectedMenuItem = (m_selectedMenuItem + 3) % 4;
        else if(k->code==sf::Keyboard::Key::S||k->code==sf::Keyboard::Key::Down) m_selectedMenuItem = (m_selectedMenuItem + 1) % 4;
        else if(k->code==sf::Keyboard::Key::Enter||k->code==sf::Keyboard::Key::Space){
            if(m_selectedMenuItem==0) m_currentState = GameState::PLAYING;
            else if(m_selectedMenuItem==1) { m_selectedMenuItem = 0; startTransition(GameState::SETTINGS); }
            else if(m_selectedMenuItem==2) { resetGameState(); startTransition(GameState::MAIN_MENU); }
            else m_window.close();
        } else if(k->code==sf::Keyboard::Key::Escape) m_currentState = GameState::PLAYING;
        updatePauseStyles();
    }
    if (const auto* m = event.getIf<sf::Event::MouseMoved>()) {
        sf::Vector2f p = m_window.mapPixelToCoords(m->position);
        if(m_resumeButton->getGlobalBounds().contains(p)){m_selectedMenuItem=0;hovering=true;}
        else if(m_pauseSettingsButton->getGlobalBounds().contains(p)){m_selectedMenuItem=1;hovering=true;}
        else if(m_quitToMenuButton->getGlobalBounds().contains(p)){m_selectedMenuItem=2;hovering=true;}
        else if(m_pauseExitButton->getGlobalBounds().contains(p)){m_selectedMenuItem=3;hovering=true;}
        updatePauseStyles(); updateCursor(hovering);
    }
    if (const auto* c = event.getIf<sf::Event::MouseButtonPressed>()) {
        if(c->button==sf::Mouse::Button::Left){
            sf::Vector2f p = m_window.mapPixelToCoords(c->position);
            if(m_resumeButton->getGlobalBounds().contains(p)) m_currentState = GameState::PLAYING;
            else if(m_pauseSettingsButton->getGlobalBounds().contains(p)) { m_selectedMenuItem = 0; startTransition(GameState::SETTINGS); }
            else if(m_quitToMenuButton->getGlobalBounds().contains(p)) { resetGameState(); startTransition(GameState::MAIN_MENU); }
            else if(m_pauseExitButton->getGlobalBounds().contains(p)) m_window.close();
        }
    }
}

void GameEngine::handleModeSelectionInput(const sf::Event& event)
{
    if (m_isTransitioning) return;
    bool hovering = false;
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) { if(k->code==sf::Keyboard::Key::W||k->code==sf::Keyboard::Key::Up)m_selectedMenuItem=0; else if(k->code==sf::Keyboard::Key::S||k->code==sf::Keyboard::Key::Down)m_selectedMenuItem=1; else if(k->code==sf::Keyboard::Key::Enter||k->code==sf::Keyboard::Key::Space){m_isSolo=(m_selectedMenuItem==0);startTransition(GameState::HERO_SELECTION);} else if(k->code==sf::Keyboard::Key::Escape)startTransition(GameState::MAIN_MENU); updateModeStyles(); }
    if (const auto* m = event.getIf<sf::Event::MouseMoved>()) { sf::Vector2f p = m_window.mapPixelToCoords(m->position); if(m_soloButton->getGlobalBounds().contains(p)){m_selectedMenuItem=0;hovering=true;}else if(m_teamButton->getGlobalBounds().contains(p)){m_selectedMenuItem=1;hovering=true;} updateModeStyles(); updateCursor(hovering); }
    if (const auto* c = event.getIf<sf::Event::MouseButtonPressed>()) { if(c->button==sf::Mouse::Button::Left){ sf::Vector2f p = m_window.mapPixelToCoords(c->position); if(m_soloButton->getGlobalBounds().contains(p)){m_isSolo=true;startTransition(GameState::HERO_SELECTION);} else if(m_teamButton->getGlobalBounds().contains(p)){m_isSolo=false;startTransition(GameState::HERO_SELECTION);} } }
}

void GameEngine::handleHeroSelectionInput(const sf::Event& event)
{
    if (m_isTransitioning) return;
    bool hovering = false;
    if (const auto* k = event.getIf<sf::Event::KeyPressed>()) { if(k->code==sf::Keyboard::Key::A||k->code==sf::Keyboard::Key::Left)m_selectedMenuItem=0; else if(k->code==sf::Keyboard::Key::D||k->code==sf::Keyboard::Key::Right)m_selectedMenuItem=1; else if(k->code==sf::Keyboard::Key::Enter||k->code==sf::Keyboard::Key::Space)selectHero(); else if(k->code==sf::Keyboard::Key::Escape)startTransition(GameState::MODE_SELECTION); updateSelectionStyles(); }
    if (const auto* m = event.getIf<sf::Event::MouseMoved>()) { sf::Vector2f p = m_window.mapPixelToCoords(m->position); if(m_bkButton->getGlobalBounds().contains(p)||m_bkPreview->getGlobalBounds().contains(p)){m_selectedMenuItem=0;hovering=true;}else if(m_aqButton->getGlobalBounds().contains(p)||m_aqPreview->getGlobalBounds().contains(p)){m_selectedMenuItem=1;hovering=true;} updateSelectionStyles(); updateCursor(hovering); }
    if (const auto* c = event.getIf<sf::Event::MouseButtonPressed>()) { if(c->button==sf::Mouse::Button::Left){ sf::Vector2f p = m_window.mapPixelToCoords(c->position); if(m_bkButton->getGlobalBounds().contains(p)||m_bkPreview->getGlobalBounds().contains(p)){m_selectedMenuItem=0;selectHero();} else if(m_aqButton->getGlobalBounds().contains(p)||m_aqPreview->getGlobalBounds().contains(p)){m_selectedMenuItem=1;selectHero();} } }
}

void GameEngine::selectHero() { 
    sf::Vector2f sz = sf::Vector2f(m_window.getSize()); 
    if (!m_pickingTeammate) { 
        if(m_selectedMenuItem==0)m_hero=std::make_unique<BarbarianKing>(sz.x*0.2f, sz.y*0.5f); 
        else m_hero=std::make_unique<ArcherQueen>(sz.x*0.2f, sz.y*0.5f); 
        if(m_isSolo){
            m_ally.reset();
            startTransition(GameState::PLAYING);
            startNextWave(); // Start wave 1
        }else{
            m_pickingTeammate=true;
            startTransition(GameState::HERO_SELECTION);
        } 
    } else { 
        if(m_selectedMenuItem==0) {
            m_ally=std::make_unique<BarbarianKing>(sz.x*0.1f, sz.y*0.5f); 
            m_ally->setAttackCooldown(1.5f); // AI Nerf
        } else {
            m_ally=std::make_unique<ArcherQueen>(sz.x*0.1f, sz.y*0.5f); 
            m_ally->setAttackCooldown(2.0f); // AI Nerf
        }
        startTransition(GameState::PLAYING);
        startNextWave(); // Start wave 1
    } 
}

void GameEngine::updateSelectionStyles() { if (m_selectedMenuItem == 0) { m_bkButton->setFillColor({255, 215, 0}); m_aqButton->setFillColor(sf::Color::White); } else { m_bkButton->setFillColor(sf::Color::White); m_aqButton->setFillColor({255, 215, 0}); } }
void GameEngine::updateModeStyles() { if (m_selectedMenuItem == 0) { m_soloButton->setFillColor({255, 215, 0}); m_teamButton->setFillColor(sf::Color::White); } else { m_soloButton->setFillColor(sf::Color::White); m_teamButton->setFillColor({255, 215, 0}); } }

void GameEngine::updateMenuStyles() {
    m_startButton->setFillColor(m_selectedMenuItem == 0 ? sf::Color(255, 215, 0) : sf::Color::White);
    m_codexButton->setFillColor(m_selectedMenuItem == 1 ? sf::Color(255, 215, 0) : sf::Color::White);
    m_settingsButton->setFillColor(m_selectedMenuItem == 2 ? sf::Color(255, 215, 0) : sf::Color::White);
    m_exitButton->setFillColor(m_selectedMenuItem == 3 ? sf::Color(255, 215, 0) : sf::Color::White);
}

void GameEngine::updateSettingsStyles() {
    auto centerText = [](std::unique_ptr<sf::Text>& t, float x, float y) {
        if (!t) return;
        t->setOrigin({t->getLocalBounds().size.x / 2.f, 0.f});
        t->setPosition({x, y});
    };
    sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
    float centerX = winSize.x / 2.f;
    centerText(m_musicToggleText, centerX, winSize.y * 0.35f);
    centerText(m_sfxToggleText, centerX, winSize.y * 0.43f);
    centerText(m_difficultyToggleText, centerX, winSize.y * 0.51f);
    centerText(m_settingsBackButton, centerX, winSize.y * 0.85f);

    if (m_musicToggleText) {
        m_musicToggleText->setString(AudioManager::isMusicMuted() ? "Music: OFF" : "Music: ON");
        m_musicToggleText->setFillColor(m_selectedMenuItem == 0 ? sf::Color(255, 215, 0) : sf::Color::White);
    }
    if (m_sfxToggleText) {
        m_sfxToggleText->setString(AudioManager::isSFXMuted() ? "SFX: OFF" : "SFX: ON");
        m_sfxToggleText->setFillColor(m_selectedMenuItem == 1 ? sf::Color(255, 215, 0) : sf::Color::White);
    }
    if (m_difficultyToggleText) m_difficultyToggleText->setFillColor(m_selectedMenuItem == 2 ? sf::Color(255, 215, 0) : sf::Color::White);
    if (m_settingsBackButton) m_settingsBackButton->setFillColor(m_selectedMenuItem == 3 ? sf::Color(255, 215, 0) : sf::Color::White);
}

void GameEngine::updatePauseStyles() {
    auto centerText = [](std::unique_ptr<sf::Text>& t, float x, float y) {
        t->setOrigin({t->getLocalBounds().size.x / 2.f, 0.f});
        t->setPosition({x, y});
    };
    sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
    float centerX = winSize.x / 2.f;
    centerText(m_resumeButton, centerX, winSize.y * 0.45f);
    centerText(m_pauseSettingsButton, centerX, winSize.y * 0.55f);
    centerText(m_quitToMenuButton, centerX, winSize.y * 0.65f);
    centerText(m_pauseExitButton, centerX, winSize.y * 0.75f);
    m_resumeButton->setFillColor(m_selectedMenuItem == 0 ? sf::Color(255, 215, 0) : sf::Color::White);
    m_pauseSettingsButton->setFillColor(m_selectedMenuItem == 1 ? sf::Color(255, 215, 0) : sf::Color::White);
    m_quitToMenuButton->setFillColor(m_selectedMenuItem == 2 ? sf::Color(255, 215, 0) : sf::Color::White);
    m_pauseExitButton->setFillColor(m_selectedMenuItem == 3 ? sf::Color(255, 215, 0) : sf::Color::White);
}

void GameEngine::run() { sf::Clock clk; while (m_window.isOpen()) { sf::Time dt = clk.restart(); processInput(); update(dt.asSeconds()); render(); } }

void GameEngine::processInput()
{
    while (const std::optional event = m_window.pollEvent())
    {
        if (event->is<sf::Event::Closed>()) m_window.close();
        if (m_currentState == GameState::MAIN_MENU) handleMenuInput(*event);
        else if (m_currentState == GameState::MODE_SELECTION) handleModeSelectionInput(*event);
        else if (m_currentState == GameState::HERO_SELECTION) handleHeroSelectionInput(*event);
        else if (m_currentState == GameState::SETTINGS) handleSettingsInput(*event);
        else if (m_currentState == GameState::CODEX) handleCodexInput(*event);
        else if (m_currentState == GameState::PAUSED) handlePauseInput(*event);
        else if (m_currentState == GameState::PLAYING)
        {
            if (const auto* k = event->getIf<sf::Event::KeyPressed>())
            {
                // Summary screen controls
                if (m_isGameOver || m_isVictory) {
                    if (k->code == sf::Keyboard::Key::R) {
                        resetGameState();
                        startTransition(GameState::HERO_SELECTION);
                    }
                    if (k->code == sf::Keyboard::Key::Escape) {
                        startTransition(GameState::MAIN_MENU);
                    }
                    continue; // Block all other input while summary is showing
                }

                if (k->code == sf::Keyboard::Key::Escape) {
                    m_selectedMenuItem = 0;
                    m_currentState = GameState::PAUSED;
                    updatePauseStyles();
                }
                // Manual Player Attack: Space
                if (k->code == sf::Keyboard::Key::Space) { 
                    if (m_hero && m_hero->canAttack()) {
                        // Attack the closest enemy
                        Enemy* closest = nullptr;
                        float minDist = 999999.f;
                        for (auto& e : m_enemies) {
                            if (e->isAlive()) {
                                float d = std::sqrt(std::pow(e->getPosition().x - m_hero->getPosition().x, 2) + std::pow(e->getPosition().y - m_hero->getPosition().y, 2));
                                if (d < minDist) { minDist = d; closest = e.get(); }
                            }
                        }
                        if (closest) m_hero->attack(*closest); 
                    }
                }
            }
        }
    }
}

void GameEngine::update(float deltaTime)
{
    m_totalTime += deltaTime;

    if (m_currentState == GameState::SPLASH) {
        if (!m_introSoundPlayed) {
            AudioManager::playMusic("intro_theme", "audio/intro.wav", false);
            m_introSoundPlayed = true;
        }
        m_splashTimer += deltaTime;
        if (m_splashTimer >= m_maxSplashTime) {
            m_currentState = GameState::LOADING;
        }
        return;
    }

    if (m_currentState == GameState::LOADING) {
        m_loadingTimer += deltaTime;
        float progress = std::min(m_loadingTimer / m_maxLoadingTime, 1.0f);
        m_progressBarInner.setSize({600.f * progress, 26.f});

        if (m_loadingTimer >= m_maxLoadingTime) {
            m_currentState = GameState::MAIN_MENU;
            AudioManager::playMusic("menu_theme", "audio/menu.ogg", true);
            updateMenuStyles();
            updateBackgroundTexture("mainmenu");
        }
        return;
    }

    if (m_isTransitioning)
    {
        m_transitionTimer -= deltaTime; m_fadeAlpha += (255.f / 0.4f) * deltaTime;
        if (m_fadeAlpha > 255.f) m_fadeAlpha = 255.f; m_fadeOverlay.setFillColor(sf::Color(0, 0, 0, (uint8_t)m_fadeAlpha));
        if (m_transitionTimer <= 0.f) { 
            m_isTransitioning = false; 
            m_fadeAlpha = 0.f; 
            m_fadeOverlay.setFillColor(sf::Color(0, 0, 0, 0)); 
            if (m_nextState == GameState::MAIN_MENU) { 
                AudioManager::playMusic("menu_theme", "audio/menu.ogg", true);
                m_pickingTeammate = false; 
                m_selectionTitle->setString("CHOOSE YOUR HERO"); 
                resetGameState(); 
            } 
            else if (m_nextState == GameState::PLAYING) {
                AudioManager::playMusic("battle_theme", "audio/battle.ogg", true);
            }
            m_currentState = m_nextState; 
            m_selectedMenuItem = 0; 
            if (m_currentState == GameState::MAIN_MENU) { updateMenuStyles(); updateBackgroundTexture("mainmenu"); }
            else if (m_currentState == GameState::MODE_SELECTION) { updateModeStyles(); updateBackgroundTexture("mainmenu"); }
            else if (m_currentState == GameState::HERO_SELECTION) { 
                updateSelectionStyles(); 
                m_selectionTitle->setString(m_pickingTeammate ? "CHOOSE YOUR TEAMMATE" : "CHOOSE YOUR HERO"); 
                m_selectionTitle->setOrigin({m_selectionTitle->getLocalBounds().size.x / 2.f, m_selectionTitle->getLocalBounds().size.y / 2.f}); 
                updateBackgroundTexture("mainmenu");
            } 
            else if (m_currentState == GameState::SETTINGS) { updateSettingsStyles(); updateBackgroundTexture("mainmenu"); }
            else if (m_currentState == GameState::CODEX) { updateBackgroundTexture("mainmenu"); }
            else if (m_currentState == GameState::PLAYING) updateBackgroundTexture("bg1");
        }
        return; 
    }

    // Dynamic background update for PLAYING state based on wave
    if (m_currentState == GameState::PLAYING) {
        std::string bgKey = "bg" + std::to_string(std::clamp(m_currentWave, 1, 4));
        updateBackgroundTexture(bgKey);
    }

    if (m_currentState == GameState::PAUSED) return;

    if (m_currentState == GameState::PLAYING)
    {
        updateWaveLogic(deltaTime);

        float d = 250.f * deltaTime;
        bool moved = false;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) { m_hero->move(0, -1, d); moved = true; }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) { m_hero->move(0, 1, d); moved = true; }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) { m_hero->move(-1, 0, d); moved = true; }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) { m_hero->move(1, 0, d); moved = true; }

        if (m_hero->getState() != State::ATTACK && m_hero->getState() != State::HURT && m_hero->getState() != State::DEATH) {
            if (moved) m_hero->setState(State::MOVING);
            else m_hero->setState(State::IDLE);
        }

        m_hero->update(deltaTime);
        if (m_ally) m_ally->update(deltaTime);

        // --- Separation Logic (Anti-Stacking) ---
        std::vector<Character*> allChars;
        if (m_hero) allChars.push_back(m_hero.get());
        if (m_ally) allChars.push_back(m_ally.get());
        for (auto& e : m_enemies) if (e->isAlive()) allChars.push_back(e.get());

        // --- Dynamic Boundary Clamping ---
        sf::Vector2u winSize = m_window.getSize();
        for (auto* c : allChars) {
            sf::Vector2f pos = c->getPosition();
            float dynamicTop = 100.f + (c->getSizeScale() * 50.f);
            pos.x = std::clamp(pos.x, 50.f, static_cast<float>(winSize.x) - 50.f);
            pos.y = std::clamp(pos.y, dynamicTop, static_cast<float>(winSize.y) - 50.f);
            c->setPosition(pos.x, pos.y);
        }

        for (size_t i = 0; i < allChars.size(); ++i) {
            for (size_t j = i + 1; j < allChars.size(); ++j) {
                sf::Vector2f posA = allChars[i]->getPosition();
                sf::Vector2f posB = allChars[j]->getPosition();
                sf::Vector2f delta = posB - posA;
                float distance = std::sqrt(delta.x * delta.x + delta.y * delta.y);
                float combinedScale = (allChars[i]->getSizeScale() + allChars[j]->getSizeScale()) / 2.f;
                float minDistance = 50.0f * combinedScale; 

                if (distance < minDistance) {
                    if (distance == 0.001f) continue; 
                    float actualDist = std::max(distance, 0.1f);
                    sf::Vector2f pushDir = delta / actualDist;
                    float overlap = minDistance - actualDist;
                    
                    sf::Vector2f posA_new = posA - pushDir * (overlap * 0.5f);
                    sf::Vector2f posB_new = posB + pushDir * (overlap * 0.5f);
                    
                    allChars[i]->setPosition(posA_new.x, posA_new.y);
                    allChars[j]->setPosition(posB_new.x, posB_new.y);
                }
            }
        }

        // Game Over Check — triggers persistent summary screen
        if (m_hero->getState() == State::DEATH && !m_hero->isVisible() && !m_isGameOver) {
            m_isGameOver = true;
            m_maxWaveSurvived = m_currentWave;
            sf::Vector2f winSz = (sf::Vector2f)m_window.getSize();
            m_gameOverText->setOrigin({m_gameOverText->getLocalBounds().size.x / 2.f, m_gameOverText->getLocalBounds().size.y / 2.f});
            m_gameOverText->setPosition({winSz.x / 2.f, winSz.y * 0.30f});
        }

        // Victory Check — handled by wave logic, position text here
        if (m_isVictory) {
            m_maxWaveSurvived = 4;
            sf::Vector2f winSz = (sf::Vector2f)m_window.getSize();
            m_victoryText->setOrigin({m_victoryText->getLocalBounds().size.x / 2.f, m_victoryText->getLocalBounds().size.y / 2.f});
            m_victoryText->setPosition({winSz.x / 2.f, winSz.y * 0.30f});
        }

        // Enemy Update Loop
        for (auto it = m_enemies.begin(); it != m_enemies.end(); ) {
            auto& enemy = *it;
            enemy->update(deltaTime);
            if (enemy->isAlive()) {
                enemy->updateAI(m_hero.get(), m_ally.get(), deltaTime, 64.f);
                
                // Enemy Ranged Logic
                if (enemy->getState() == State::ATTACK && !enemy->hasSpawnedProjectile()) {
                    Character* target = enemy->getCurrentTarget();
                    if (!target || !target->isAlive()) target = m_hero.get();

                    if (enemy->getName() == "Joker") {
                        spawnProjectile(enemy.get(), target, "Knife");
                        enemy->setHasSpawnedProjectile(true);
                    } else if (enemy->getName() == "Dragon") {
                        spawnProjectile(enemy.get(), target, "Fireball");
                        enemy->setHasSpawnedProjectile(true);
                    } else {
                        enemy->setHasSpawnedProjectile(true); // Melee (handled in attack())
                    }
                }

                // Dragon Floating Effect
                if (enemy->getName() == "Dragon") {
                    float hoverOffset = std::sin(m_totalTime * 3.5f) * 25.0f; // More pronounced bob
                    enemy->getSprite().setPosition({enemy->getPosition().x, enemy->getPosition().y - 50.f + hoverOffset}); 
                }
                ++it;
            } else if (!enemy->isVisible()) {
                // --- LOOT DROP ON DEATH ---
                spawnLoot(enemy->getName(), enemy->getPosition(), enemy->isBoss());
                it = m_enemies.erase(it); // Cleanup dead enemies
            } else {
                ++it;
            }
        }

        // --- Loot Update & Collection ---
        for (auto it = m_lootDrops.begin(); it != m_lootDrops.end(); ) {
            (*it)->update(deltaTime);
            if ((*it)->isExpired()) {
                it = m_lootDrops.erase(it);
                continue;
            }
            // Check hero collision — generous padded pickup bounds
            bool collected = false;
            if (m_hero && m_hero->isAlive()) {
                sf::FloatRect pickupBounds = (*it)->getGlobalBounds();
                pickupBounds.size.x += 20.f;
                pickupBounds.size.y += 20.f;
                pickupBounds.position.x -= 10.f;
                pickupBounds.position.y -= 10.f;
                sf::Vector2f hPos = m_hero->getPosition();
                sf::Vector2f lCenter = { pickupBounds.position.x + pickupBounds.size.x / 2.f, pickupBounds.position.y + pickupBounds.size.y / 2.f };
                float dx = hPos.x - lCenter.x;
                float dy = (hPos.y - 40.f) - lCenter.y;
                float dist = std::sqrt(dx*dx + dy*dy);
                if (dist < 75.f) {
                    collectLoot((*it)->getType());
                    collected = true;
                }
            }
            if (collected) it = m_lootDrops.erase(it);
            else ++it;
        }

        // Hero Projectile Trigger
        if (m_hero && m_hero->getState() == State::ATTACK && !m_hero->hasSpawnedProjectile()) {
             if (m_hero->getName() == "Archer Queen" && m_hero->getCurrentFrame() >= 1) {
                 Enemy* closest = nullptr;
                 float minDist = 999999.f;
                 for (auto& e : m_enemies) {
                    if (e->isAlive()) {
                        float dist = std::sqrt(std::pow(e->getPosition().x - m_hero->getPosition().x, 2) + std::pow(e->getPosition().y - m_hero->getPosition().y, 2));
                        if (dist < minDist) { minDist = dist; closest = e.get(); }
                    }
                 }
                 if (closest) spawnProjectile(m_hero.get(), closest, "Arrow");
                 m_hero->setHasSpawnedProjectile(true);
             }
        }

        // Ally AI & Projectile Trigger
        if (m_ally) {
            m_ally->update(deltaTime);
            if (m_ally->isAlive()) {
                // Find closest enemy for ally
                Enemy* closest = nullptr;
                float minDist = 999999.f;
                for (auto& e : m_enemies) {
                    if (e->isAlive()) {
                        float dist = std::sqrt(std::pow(e->getPosition().x - m_ally->getPosition().x, 2) + std::pow(e->getPosition().y - m_ally->getPosition().y, 2));
                        if (dist < minDist) { minDist = dist; closest = e.get(); }
                    }
                }
                if (closest) {
                    m_ally->updateAI(m_hero->getPosition(), closest, deltaTime, 64.f);
                    if (m_ally->getState() == State::ATTACK && !m_ally->hasSpawnedProjectile()) {
                        if (m_ally->getName() == "Archer Queen" && m_ally->getCurrentFrame() >= 1) {
                            spawnProjectile(m_ally.get(), closest, "Arrow");
                            m_ally->setHasSpawnedProjectile(true);
                        } else if (m_ally->getName() != "Archer Queen") {
                            m_ally->setHasSpawnedProjectile(true);
                        }
                    }
                }
            }
        }

        // Projectile Updates & Circular Collision
        for (auto& p : m_projectiles) {
            p->update(deltaTime);
            sf::Vector2f pPos = p->getPosition();
            float radius = 20.f; // Collision radius

            if (p->isEnemy()) {
                std::vector<Character*> targets = { m_hero.get() };
                if (m_ally) targets.push_back(m_ally.get());

                for (auto* t : targets) {
                    if (t->isVisible() && t->isAlive()) {
                        sf::Vector2f tPos = t->getPosition() - sf::Vector2f(0, 55.f); 
                        float dx = pPos.x - tPos.x;
                        float dy = pPos.y - tPos.y;
                        if (std::sqrt(dx*dx + dy*dy) < radius + 60.f) { // Max hit radius
                            t->takeDamage(p->getDamage());
                            t->setState(State::HURT);
                            
                            // Fireball explosion trigger
                            if (dynamic_cast<Fireball*>(p.get())) spawnExplosion(pPos);
                            
                            p->expire();
                            break;
                        }
                    }
                }
            } else {
                for (auto& e : m_enemies) {
                    if (e->isVisible() && e->isAlive()) {
                        // Use sprite global bounds for scaled enemies (Dragon hitbox fix)
                        sf::FloatRect enemyBounds = e->getSprite().getGlobalBounds();
                        // Shrink by 10% to ignore empty wing/edge space
                        float shrinkX = enemyBounds.size.x * 0.1f;
                        float shrinkY = enemyBounds.size.y * 0.1f;
                        enemyBounds.position.x += shrinkX / 2.f;
                        enemyBounds.position.y += shrinkY / 2.f;
                        enemyBounds.size.x -= shrinkX;
                        enemyBounds.size.y -= shrinkY;

                        if (p->getBounds().findIntersection(enemyBounds)) {
                            e->takeDamage(p->getDamage());
                            e->setState(State::HURT);
                            p->expire();
                            break;
                        }
                    }
                }
            }

            // Expire fireballs that reach end of life with explosion
            if (p->isExpired() && dynamic_cast<Fireball*>(p.get())) spawnExplosion(pPos);
        }
        m_projectiles.erase(std::remove_if(m_projectiles.begin(), m_projectiles.end(), [](const auto& p){ return p->isExpired(); }), m_projectiles.end());

        // Update Explosions
        for (auto it = m_explosions.begin(); it != m_explosions.end(); ) {
            it->timer -= deltaTime;
            if (!it->dealtDamage) {
                // AoE Splash Damage
                sf::Vector2f exPos = it->sprite.getPosition();
                std::vector<Character*> friends = { m_hero.get() };
                if (m_ally) friends.push_back(m_ally.get());
                for (auto* f : friends) {
                    if (f->isAlive()) {
                        float d = std::sqrt(std::pow(f->getPosition().x - exPos.x, 2) + std::pow(f->getPosition().y - exPos.y, 2));
                        if (d < 25.f) f->takeDamage(3.f); // Very tight splash, low damage
                    }
                }
                it->dealtDamage = true;
            }
            if (it->timer <= 0.f) it = m_explosions.erase(it);
            else ++it;
        }

        // Indicator Positioning
        float hoverY = std::sin(m_totalTime * 6.f) * 8.f;
        m_controlIndicator.setPosition(m_hero->getPosition() - sf::Vector2f(0.f, 100.f + hoverY));
    }
}

void GameEngine::spawnLoot(const std::string& enemyName, sf::Vector2f pos, bool isBoss)
{
    static std::mt19937 rng(std::random_device{}());
    static std::uniform_int_distribution<int> d100(1, 100);
    auto& tm = TextureManager::getInstance();

    auto trySpawn = [&](LootType type, const std::string& texPath) {
        m_lootDrops.push_back(std::make_unique<Loot>(type, pos.x, pos.y, tm.getTexture(texPath)));
    };

    if (isBoss || enemyName == "Dragon") {
        // 100% COIN_BOX + guaranteed potions for demo
        trySpawn(LootType::COIN_BOX, "pics/coin_box.png");
        trySpawn(LootType::HEAL_POTION, "pics/heal_potion.png");       // 100% guaranteed
        trySpawn(LootType::STRENGTH_POTION, "pics/strength_potion.png"); // 100% guaranteed
    } else if (enemyName == "Joker") {
        // 75% COIN_BAG
        if (d100(rng) <= 75) trySpawn(LootType::COIN_BAG, "pics/coin_box.png");
        // 60% potion: 20% heal, 40% speed
        int potionRoll = d100(rng);
        if (potionRoll <= 20) trySpawn(LootType::HEAL_POTION, "pics/heal_potion.png");
        else if (potionRoll <= 60) trySpawn(LootType::SPEED_POTION, "pics/speed_potion.png");
    } else { // Goblin
        // 60% COIN_SINGLE
        if (d100(rng) <= 60) trySpawn(LootType::COIN_SINGLE, "pics/coin_single.png");
        // 35% COIN_BAG
        if (d100(rng) <= 35) trySpawn(LootType::COIN_BAG, "pics/coin_box.png");
        // 40% potion: 10% heal, 30% speed
        int potionRoll = d100(rng);
        if (potionRoll <= 10) trySpawn(LootType::HEAL_POTION, "pics/heal_potion.png");
        else if (potionRoll <= 40) trySpawn(LootType::SPEED_POTION, "pics/speed_potion.png");
    }
}

void GameEngine::collectLoot(LootType type)
{
    Hero* hero = dynamic_cast<Hero*>(m_hero.get());
    if (!hero) return;

    if (type == LootType::COIN_SINGLE || type == LootType::COIN_BAG || type == LootType::COIN_BOX) {
        AudioManager::playSound("coin", 80.0f);
    } else {
        AudioManager::playSound("potion", 80.0f);
    }

    switch (type) {
        case LootType::COIN_SINGLE: m_gold += 10; break;
        case LootType::COIN_BAG:    m_gold += 50; break;
        case LootType::COIN_BOX:    m_gold += 150; break;
        case LootType::HEAL_POTION:
            hero->heal(50.f);
            break;
        case LootType::SPEED_POTION:
            hero->applySpeedBuff(8.0f);
            break;
        case LootType::STRENGTH_POTION:
            hero->applyStrengthBuff(8.0f);
            break;
    }
}

void GameEngine::resetGameState()
{
    m_currentWave = 0;
    m_enemies.clear();
    m_projectiles.clear();
    m_explosions.clear();
    m_lootDrops.clear();
    m_gold = 0;
    m_hero.reset();
    m_ally.reset();
    m_isGameOver = false;
    m_isVictory = false;
    m_waveTransitionActive = false;
    m_waveStarting = false;
    m_enemiesSpawned = 0;
}
void GameEngine::spawnEnemy(const std::string& type, float x, float y, float sizeScale, float hpScale, bool isBoss)
{
    std::unique_ptr<Enemy> e;
    if (type == "Goblin") e = std::make_unique<Goblin>(x, y);
    else if (type == "Joker") e = std::make_unique<Joker>(x, y);
    else if (type == "Dragon") e = std::make_unique<Dragon>(x, y);

    if (e) {
        if (sizeScale > 0.f) e->setSizeScale(sizeScale);
        e->setMaxHealth(e->getMaxHealth() * hpScale * m_difficultyMultiplier);
        e->setAttackDamage(e->getAttackDamage() * m_difficultyMultiplier);
        e->setBoss(isBoss);
        m_enemies.push_back(std::move(e));
    }
}

void GameEngine::startNextWave()
{
    m_currentWave++;
    m_waveTransitionActive = false;
    m_waveStarting = false;
    m_enemiesSpawned = 0;
    m_spawnTimer = 0.f;

    if (m_currentWave == 1) m_waveQuota = 6;
    else if (m_currentWave == 2) m_waveQuota = 4;
    else if (m_currentWave == 3) m_waveQuota = 2;
    else if (m_currentWave == 4) m_waveQuota = 5;
}

void GameEngine::updateWaveLogic(float deltaTime)
{
    // Wave start/transition text display
    if (m_waveStarting || m_waveTransitionActive) {
        if (m_waveStarting) m_waveClearedText->setString("PREPARE FOR WAVE " + std::to_string(m_currentWave + 1));
        else m_waveClearedText->setString("WAVE " + std::to_string(m_currentWave) + " CLEARED");
        
        m_waveTimer -= deltaTime;
        if (m_waveTimer <= 0.f) {
            if (m_waveStarting) startNextWave();
            else if (m_waveTransitionActive) startNextWave();
        }
        return;
    }

    // Spawn pacing
    if (m_enemiesSpawned < m_waveQuota) {
        m_spawnTimer -= deltaTime;
        if (m_spawnTimer <= 0.f) {
            sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
            float spawnX = winSize.x * 0.85f;
            float spawnY = winSize.y * 0.5f;
            
            if (m_currentWave == 1) {
                if (m_enemiesSpawned < 4) spawnEnemy("Goblin", spawnX, spawnY - 150 + m_enemiesSpawned*100);
                else spawnEnemy("Joker", spawnX + 100, spawnY - 50 + (m_enemiesSpawned-4)*100);
            }
            else if (m_currentWave == 2) {
                if (m_enemiesSpawned == 0) spawnEnemy("Dragon", spawnX, spawnY, 3.5f, 1.5f, true); // Larger mini-boss
                else spawnEnemy("Goblin", spawnX + 100, spawnY - 100 + (m_enemiesSpawned-1)*100);
            }
            else if (m_currentWave == 3) {
                if (m_enemiesSpawned == 0) spawnEnemy("Goblin", spawnX, spawnY - 100, 1.5f, 2.5f, true);
                else spawnEnemy("Joker", spawnX, spawnY + 100, 1.5f, 2.5f, true);
            }
            else if (m_currentWave == 4) {
                if (m_enemiesSpawned == 0) spawnEnemy("Dragon", spawnX, spawnY, 4.5f, 4.0f, true); // Huge final boss
                else if (m_enemiesSpawned < 3) spawnEnemy("Goblin", spawnX + 150, spawnY - 100 + (m_enemiesSpawned-1)*200);
                else spawnEnemy("Joker", spawnX - 250, spawnY - 50 + (m_enemiesSpawned-3)*100);
            }
            
            m_enemiesSpawned++;
            m_spawnTimer = 1.8f; // Delay between spawns
        }
    }

    // Check for wave clear
    if (m_enemies.empty() && m_enemiesSpawned >= m_waveQuota && !m_isVictory) {
        m_wavesCleared++; // Correctly track cleared waves
        if (m_currentWave == 4) {
            m_isVictory = true;
            m_maxWaveSurvived = 4;
            return; // No timer — summary screen is persistent
        }
        m_waveTransitionActive = true;
        m_waveTimer = 3.0f;
    }
}

void GameEngine::drawHUD()
{
    if (m_currentState != GameState::PLAYING) return;

    // Filter bosses
    std::vector<Enemy*> bosses;
    for (auto& e : m_enemies) {
        if (e->isBoss() && e->isAlive()) bosses.push_back(e.get());
    }

    if (bosses.empty()) return;

    sf::View currentView = m_window.getView();
    m_window.setView(m_window.getDefaultView()); // HUD View

    if (bosses.size() == 1) {
        drawBossHPBar(m_window, *bosses[0], 40.f);
    } else {
        // Two boss bars side-by-side or stacked
        float width = 290.f;
        m_bossBarBG.setSize({width, 20.f});
        
        // Boss 1
        m_bossLabel->setString(bosses[0]->getName() + " BOSS");
        sf::FloatRect bounds1 = m_bossLabel->getLocalBounds();
        m_bossLabel->setOrigin({bounds1.position.x + bounds1.size.x / 2.f, 0.f});
        m_bossLabel->setPosition({m_window.getSize().x / 2.f - 155.f, 20.f});
        m_window.draw(*m_bossLabel);

        m_bossBarBG.setPosition({m_window.getSize().x / 2.f - 155.f - width/2.f, 50.f});
        m_window.draw(m_bossBarBG);
        float hpRatio = bosses[0]->getHealth() / bosses[0]->getMaxHealth();
        m_bossBarFill.setSize({width * hpRatio, 20.f});
        m_bossBarFill.setPosition(m_bossBarBG.getPosition());
        m_window.draw(m_bossBarFill);

        // Boss 2
        m_bossLabel->setString(bosses[1]->getName() + " BOSS");
        sf::FloatRect bounds2 = m_bossLabel->getLocalBounds();
        m_bossLabel->setOrigin({bounds2.position.x + bounds2.size.x / 2.f, 0.f});
        m_bossLabel->setPosition({m_window.getSize().x / 2.f + 155.f, 20.f});
        m_window.draw(*m_bossLabel);

        m_bossBarBG.setPosition({m_window.getSize().x / 2.f + 155.f - width/2.f, 50.f});
        m_window.draw(m_bossBarBG);
        hpRatio = bosses[1]->getHealth() / bosses[1]->getMaxHealth();
        m_bossBarFill.setSize({width * hpRatio, 20.f});
        m_bossBarFill.setPosition(m_bossBarBG.getPosition());
        m_window.draw(m_bossBarFill);
    }

    m_window.setView(currentView);
}

void GameEngine::drawBossHPBar(sf::RenderWindow& window, const Enemy& boss, float topOffset)
{
    float barWidth = 600.f;
    float barHeight = 30.f;

    m_bossLabel->setString(boss.getName() + " BOSS");
    if (boss.getName() == "Dragon" && m_currentWave == 4) m_bossLabel->setString("GREAT ELDER DRAGON");
    
    sf::FloatRect bounds = m_bossLabel->getLocalBounds();
    m_bossLabel->setOrigin({bounds.position.x + bounds.size.x / 2.f, 0.f});
    m_bossLabel->setPosition({window.getSize().x / 2.f, topOffset});
    window.draw(*m_bossLabel);

    m_bossBarBG.setSize({barWidth, barHeight});
    m_bossBarBG.setOrigin({barWidth / 2.f, 0.f});
    m_bossBarBG.setPosition({window.getSize().x / 2.f, topOffset + 35.f});
    window.draw(m_bossBarBG);

    float hpRatio = boss.getHealth() / boss.getMaxHealth();
    m_bossBarFill.setSize({barWidth * hpRatio, barHeight});
    m_bossBarFill.setOrigin({barWidth / 2.f, 0.f});
    m_bossBarFill.setPosition({window.getSize().x / 2.f, topOffset + 35.f});
    window.draw(m_bossBarFill);
}

void GameEngine::spawnProjectile(Character* shooter, Character* target, const std::string& type)
{
    // Since character origin is now at feet, spawn from torso height (approx -64px)
    sf::Vector2f start = shooter->getPosition() - sf::Vector2f(0, 64.f);
    sf::Vector2f dest = target->getPosition() - sf::Vector2f(0, 64.f);
    sf::Vector2f dir = dest - start;
    float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);
    if (length == 0) return;
    dir /= length;

    float speed = 400.f;
    if (type == "Knife") speed = 350.f;
    else if (type == "Fireball") speed = 450.f;

    float damage = shooter->getAttack();
    if (type == "Arrow") m_projectiles.push_back(std::make_unique<Arrow>(m_arrowTex, start, dir * speed, damage, false));
    else if (type == "Knife") m_projectiles.push_back(std::make_unique<Knife>(m_knifeTex, start, dir * speed, damage, true));
    else if (type == "Fireball") m_projectiles.push_back(std::make_unique<Fireball>(m_fireballTex, start, dir * speed, damage, true));
}

void GameEngine::spawnExplosion(sf::Vector2f pos)
{
    AudioManager::playSound("explosion", 85.0f);
    m_explosions.emplace_back(m_explosionTex);
    auto& ex = m_explosions.back();
    ex.sprite.setOrigin({ex.sprite.getLocalBounds().size.x / 2.f, ex.sprite.getLocalBounds().size.y / 2.f});
    ex.sprite.setPosition(pos);
    ex.sprite.setScale({1.2f, 1.2f});
}

void GameEngine::drawBackground()
{
    // Note: m_backgroundSprite is already drawn at the start of render()
    // Here we handle the dark overlay for specific UI states
    if (m_currentState == GameState::SETTINGS || m_currentState == GameState::CODEX) {
        sf::RectangleShape dim;
        dim.setSize((sf::Vector2f)m_window.getSize());
        dim.setFillColor(sf::Color(0, 0, 0, 100)); // Dark overlay for Settings/Codex
        m_window.draw(dim);
    } else if (m_currentState == GameState::MAIN_MENU) {
        // Main Menu uses bg1 without extra dimming (or as desired)
    }
}

void GameEngine::updateBackgroundTexture(const std::string& textureKey) {
    std::string path = "pics/" + textureKey + ".png";
    if (textureKey == "mainmenu") path = "pics/mainmenu.jpg";
    
    sf::Texture& tex = const_cast<sf::Texture&>(TextureManager::getInstance().getTexture(path));
    
    if (!m_backgroundSprite) m_backgroundSprite = std::make_unique<sf::Sprite>(tex);
    else m_backgroundSprite->setTexture(tex, true); // true to reset the texture rect
    
    sf::Vector2f viewSize = m_view.getSize();
    sf::Vector2u textureSize = tex.getSize();
    
    m_backgroundSprite->setPosition({0.f, 0.f});
    if (textureSize.x > 0 && textureSize.y > 0) {
        m_backgroundSprite->setScale({
            viewSize.x / textureSize.x,
            viewSize.y / textureSize.y
        });
    }
}

void GameEngine::drawMenu()
{
    for (const auto& deco : m_menuDecorations) m_window.draw(*deco.sprite);
    if (m_startButtonShadow) m_window.draw(*m_startButtonShadow);
    if (m_codexShadow) m_window.draw(*m_codexShadow);
    if (m_settingsShadow) m_window.draw(*m_settingsShadow);
    if (m_exitShadow) m_window.draw(*m_exitShadow);
    
    if (m_menuLogo) m_window.draw(*m_menuLogo);
    if (m_startButton) m_window.draw(*m_startButton);
    if (m_codexButton) m_window.draw(*m_codexButton);
    if (m_settingsButton) m_window.draw(*m_settingsButton);
    if (m_exitButton) m_window.draw(*m_exitButton);
}

void GameEngine::drawHeroSelection()
{
    if (m_bkShadow) m_window.draw(*m_bkShadow);
    if (m_aqShadow) m_window.draw(*m_aqShadow);
    if (m_selectionTitle) m_window.draw(*m_selectionTitle);
    if (m_bkPreview) m_window.draw(*m_bkPreview);
    if (m_aqPreview) m_window.draw(*m_aqPreview);
    if (m_bkButton) m_window.draw(*m_bkButton);
    if (m_aqButton) m_window.draw(*m_aqButton);
}

void GameEngine::render()
{
    m_window.clear(); 
    if (m_backgroundSprite) m_window.draw(*m_backgroundSprite); // Base background always first
    m_window.setView(m_view);

    switch (m_currentState)
    {
    case GameState::SPLASH:
        renderSplash();
        break;
    case GameState::LOADING:
        renderLoading();
        break;
    case GameState::MAIN_MENU:
        drawBackground();
        drawMenu();
        break;
    case GameState::MODE_SELECTION:
        drawBackground();
        if (m_modeTitle) m_window.draw(*m_modeTitle);
        if (m_soloShadow) m_window.draw(*m_soloShadow);
        if (m_soloButton) m_window.draw(*m_soloButton);
        if (m_teamShadow) m_window.draw(*m_teamShadow);
        if (m_teamButton) m_window.draw(*m_teamButton);
        break;
    case GameState::HERO_SELECTION:
        drawBackground();
        drawHeroSelection();
        break;
    case GameState::SETTINGS:
        drawBackground();
        renderSettings();
        break;
    case GameState::CODEX:
        drawBackground();
        renderCodex();
        break;
    case GameState::PLAYING:
    case GameState::PAUSED:
        // m_map->draw(m_window); // Removed for single-image background
        for (auto& loot : m_lootDrops) loot->draw(m_window);
        if (m_hero) { m_hero->draw(m_window); m_hero->drawHealthBar(m_window); m_window.draw(m_controlIndicator); }
        if (m_ally) { m_ally->draw(m_window); m_ally->drawHealthBar(m_window); }
        for (auto& enemy : m_enemies) {
            enemy->draw(m_window);
            if (!enemy->isBoss()) enemy->drawHealthBar(m_window);
        }
        for (auto& p : m_projectiles) p->draw(m_window);
        for (auto& ex : m_explosions) m_window.draw(ex.sprite);
        drawHUD();
        
        // Gold Counter
        {
            sf::Text goldText(m_font, "Gold: " + std::to_string(m_gold), 28);
            goldText.setFillColor(sf::Color(255, 215, 0));
            goldText.setOutlineColor(sf::Color::Black);
            goldText.setOutlineThickness(2.f);
            goldText.setPosition({20.f, 20.f});
            m_window.draw(goldText);
        }

        if ((m_waveTransitionActive || m_waveStarting) && m_waveClearedText) {
            m_waveClearedText->setOrigin({m_waveClearedText->getLocalBounds().size.x / 2.f, m_waveClearedText->getLocalBounds().size.y / 2.f});
            m_waveClearedText->setPosition({m_window.getSize().x / 2.f, m_window.getSize().y / 2.f});
            m_window.draw(*m_waveClearedText);
        }

        if (m_isGameOver || m_isVictory) renderGameOverSummary();
        if (m_currentState == GameState::PAUSED) renderPause();
        break;
    case GameState::GAME_OVER:
        // if (m_map) m_map->draw(m_window); // Removed
        if (m_hero) { m_hero->draw(m_window); m_hero->drawHealthBar(m_window); }
        drawHUD();
        renderGameOverSummary();
        break;
    }

    if (m_isTransitioning) m_window.draw(m_fadeOverlay);
    m_window.display();
}

void GameEngine::renderSettings()
{
    if (m_settingsTitle) m_window.draw(*m_settingsTitle);
    if (m_musicToggleText) m_window.draw(*m_musicToggleText);
    if (m_sfxToggleText) m_window.draw(*m_sfxToggleText);
    if (m_difficultyToggleText) m_window.draw(*m_difficultyToggleText);
    if (m_controlsListText) m_window.draw(*m_controlsListText);
    if (m_settingsBackButton) m_window.draw(*m_settingsBackButton);
}

void GameEngine::renderCodex()
{
    const auto& entry = m_codexEntries[m_codexIndex];
    
    // m_window.draw(m_codexSpriteBox); // Box removed as requested
    
    // Setup and draw sprite
    sf::Texture& tex = const_cast<sf::Texture&>(TextureManager::getInstance().getTexture(entry.textureKey));
    m_codexSprite->setTexture(tex, true);
    m_codexSprite->setOrigin({(float)tex.getSize().x / 2.f, (float)tex.getSize().y / 2.f});
    m_codexSprite->setScale({entry.scale, entry.scale});
    m_codexSprite->setPosition(m_codexSpriteBox.getPosition());
    m_window.draw(*m_codexSprite);

    m_codexNameText->setString(entry.name);
    m_window.draw(*m_codexNameText);

    m_codexTierText->setString(entry.tier);
    m_window.draw(*m_codexTierText);

    std::string stats = "HP: " + entry.hp + "\nDamage: " + entry.damage + "\nCooldown: " + entry.cooldown + "\nType: " + entry.type;
    m_codexStatsText->setString(stats);
    m_window.draw(*m_codexStatsText);

    m_codexLoreText->setString(entry.description);
    m_window.draw(*m_codexLoreText);

    if (m_codexPromptText) m_window.draw(*m_codexPromptText);
}

void GameEngine::renderPause()
{
    m_window.draw(m_pauseOverlay);
    if (m_pauseTitle) m_window.draw(*m_pauseTitle);
    if (m_resumeButton) m_window.draw(*m_resumeButton);
    if (m_pauseSettingsButton) m_window.draw(*m_pauseSettingsButton);
    if (m_quitToMenuButton) m_window.draw(*m_quitToMenuButton);
    if (m_pauseExitButton) m_window.draw(*m_pauseExitButton);
}

void GameEngine::renderGameOverSummary()
{
    if (m_isGameOver || m_isVictory) {
        m_window.draw(m_summaryOverlay);
        sf::Vector2f winSz = (sf::Vector2f)m_window.getSize();
        if (m_isVictory && m_victoryText) m_window.draw(*m_victoryText);
        if (m_isGameOver && m_gameOverText) m_window.draw(*m_gameOverText);
        
        m_summaryCoinsText->setString("TOTAL COINS COLLECTED: " + std::to_string(m_gold));
        m_summaryCoinsText->setOrigin({m_summaryCoinsText->getLocalBounds().size.x / 2.f, m_summaryCoinsText->getLocalBounds().size.y / 2.f});
        m_summaryCoinsText->setPosition({winSz.x / 2.f, winSz.y * 0.45f});
        m_window.draw(*m_summaryCoinsText);
        
        m_summaryWavesText->setString("WAVES CLEARED: " + std::to_string(m_wavesCleared) + " / 4" + (m_isVictory ? " (VICTORY!)" : " (DEFEAT)"));
        m_summaryWavesText->setOrigin({m_summaryWavesText->getLocalBounds().size.x / 2.f, m_summaryWavesText->getLocalBounds().size.y / 2.f});
        m_summaryWavesText->setPosition({winSz.x / 2.f, winSz.y * 0.54f});
        m_window.draw(*m_summaryWavesText);
        
        m_summaryPromptText->setOrigin({m_summaryPromptText->getLocalBounds().size.x / 2.f, m_summaryPromptText->getLocalBounds().size.y / 2.f});
        m_summaryPromptText->setPosition({winSz.x / 2.f, winSz.y * 0.72f});
        m_window.draw(*m_summaryPromptText);
    }
}

void GameEngine::initLoading()
{
    sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
    
    // Background
    sf::Texture& tex = const_cast<sf::Texture&>(TextureManager::getInstance().getTexture("pics/loading.jpg"));
    m_loadingBackground = std::make_unique<sf::Sprite>(tex);
    m_loadingBackground->setScale({
        winSize.x / tex.getSize().x,
        winSize.y / tex.getSize().y
    });

    // Progress Bar
    float barWidth = 600.f;
    float barHeight = 30.f;
    float centerX = winSize.x / 2.f;
    float bottomY = winSize.y * 0.85f;

    m_progressBarOuter.setSize({barWidth, barHeight});
    m_progressBarOuter.setFillColor(sf::Color(50, 50, 50));
    m_progressBarOuter.setOutlineColor(sf::Color::Black);
    m_progressBarOuter.setOutlineThickness(2.f);
    m_progressBarOuter.setOrigin({barWidth / 2.f, barHeight / 2.f});
    m_progressBarOuter.setPosition({centerX, bottomY});

    m_progressBarInner.setSize({0.f, 26.f});
    m_progressBarInner.setFillColor(sf::Color(0, 191, 255)); // Bright Blue
    m_progressBarInner.setOrigin({barWidth / 2.f - 2.f, 13.f});
    m_progressBarInner.setPosition({centerX, bottomY});

    m_loadingText = std::make_unique<sf::Text>(m_font, "Entering the Arena...", 30);
    m_loadingText->setFillColor(sf::Color::White);
    m_loadingText->setOrigin({m_loadingText->getLocalBounds().size.x / 2.f, 0.f});
    m_loadingText->setPosition({centerX, bottomY - 60.f});
}

void GameEngine::renderLoading()
{
    if (m_loadingBackground) m_window.draw(*m_loadingBackground);
    m_window.draw(m_progressBarOuter);
    m_window.draw(m_progressBarInner);
    if (m_loadingText) m_window.draw(*m_loadingText);
}

void GameEngine::initSplash()
{
    sf::Vector2f winSize = (sf::Vector2f)m_window.getSize();
    sf::Texture& tex = const_cast<sf::Texture&>(TextureManager::getInstance().getTexture("pics/heading.png"));
    m_splashSprite = std::make_unique<sf::Sprite>(tex);
    
    // Center the splash logo
    m_splashSprite->setOrigin({tex.getSize().x / 2.f, tex.getSize().y / 2.f});
    m_splashSprite->setPosition({winSize.x / 2.f, winSize.y / 2.f});
    m_splashSprite->setScale({1.5f, 1.5f}); // Make it slightly larger for the splash
}

void GameEngine::renderSplash()
{
    m_window.clear(sf::Color::Black);
    if (m_splashSprite) m_window.draw(*m_splashSprite);
}