# ⚔️ Rise of the Heroes: Rogue Survival

An action-packed, wave-based 2D top-down RPG Survival game developed in C++ using the **Simple and Fast Multimedia Library (SFML)**. This project was designed and implemented as a semester-end project for the **Object-Oriented Programming (OOP - CS1004)** course at **FAST-NUCES (National University of Computer and Emerging Sciences)**.

The game features dynamic character state animation engines, custom physical collision frameworks, state-machine-driven Enemy AI, an incremental 4-Wave spawning system optimized for fast-paced demonstration, dynamic player status buffs, and an interactive loot drop system.

---

## 🎮 Core Gameplay & Demo Overview

In **Rise of the Heroes: Rogue Survival**, you control a powerful duo: the player-controlled **Barbarian King** (a high-HP melee tank) and your AI-controlled **Archer Queen** ally (a ranged damage dealer). Together, you must defend your territory against waves of increasingly difficult fantasy creatures.

### 🌊 The 4-Wave Demo Progression
To ensure rapid, exciting gameplay ideal for evaluations and live demonstrations, the wave configuration is tightly packed:
* **Wave 1 (Warm-up):** 4 Goblins & 2 Jokers. Ideal for displaying basic movement, attacking, and hurt-state frames.
* **Wave 2 (Mini-Boss):** 3 Goblins and the introduction of the flying **Dragon Mini-Boss** (1.5x scale). The Dragon hovers dynamically using sine-wave oscillations and launches destructive fireballs.
* **Wave 3 (Double Giant Boss):** 1 Giant Goblin (1.5x size, 2.5x HP) & 1 Giant Joker (1.5x size, 2.5x HP). High-threat melee/ranged coordination.
* **Wave 4 (The Grand Finale):** 1 **Great Elder Dragon Boss** (2.0x size, 3.0x HP), 2 Goblins, and 2 Jokers. A chaotic visual climax with wide area-of-effect (AOE) fireballs.

---

## ✨ Key Features & Technical Highlights

### 🤖 1. Advanced Object-Oriented Design (OOP)
This project heavily utilizes clean, modular software engineering patterns:
* **Inheritance & Polymorphism:** A unified `Character` base class handles common rendering, animation timers, health management, and base physics. Specialized subclasses (`Hero`, `Enemy`, `Barbarian`, `Queen`, `Goblin`, `Joker`, `Dragon`) override behavior, scaling, and movement updates.
* **Resource Manager (Singleton Pattern):** A centralized `TextureManager` loads, caches, and shares `sf::Texture` assets globally, preventing redundant GPU memory allocations.
* **Dynamic State Machine:** Characters transition cleanly between `IDLE`, `MOVING`, `ATTACK`, `HURT`, and `DEATH` states.

### 🎬 2. Frame-By-Frame Sprite Animation Engine
Unlike fragile sheets with raw mathematical coordinate offsets, this game uses **individually cropped sprites** (`pics/` directory).
* By passing `m_sprite.setTexture(currentTex, true)`, SFML dynamically updates the bounding rectangle to fit each animation frame’s exact dimensions. This eliminates visual offsets, clipping bugs, and text-label bleeding.
* Idle, attack, hurt, and death animations use varying frame rates timed precisely with an accumulative Delta-Time timer.

### 🛡️ 3. Anti-Stacking & Push-Away Collision Physics
To prevent enemies from condensing into a single overlapping "super-sprite," we implemented a custom **separation force algorithm**:
* Every frame, a double-loop calculates the Euclidean distance between all active entities.
* If any two characters invade each other's personal space (defined by a customizable radius), a normalized displacement vector pushes them apart gently to preserve individual visual boundaries.

### 🏹 4. Ranged Combat, Kiting AI & Projectiles
* **Kiting State Machines:** Ranged enemies (**Jokers** and the **Dragon**) do not mindlessly rush the player. If they enter their optimal firing range, they slow down or actively hover backward to maintain space while launching projectiles.
* **Dodgable Projectiles:** Ranged attacks are not guaranteed homing hits. Projectiles (Arrows, Daggers, and Fireballs) calculate a fixed direction vector towards the target's position *at the moment of firing*, allowing skilled players to dodge them.
* **AOE Fireball Explosions:** Upon impact, Dragon fireballs spawn a scaled `explosion.png` instance that lingers for exactly 0.5s, dealing splash damage to all friendly targets caught within a 60-pixel radius.

### 🧪 5. Interactive Loot & Temporary Player Buffs
Defeated enemies drop textured collectibles based on weighted probability matrices:
* **Health Potions (`heal_potion.png`):** Restores 50 HP instantly.
* **Coins (`coin_single.png`, `coin_bag.png`, `coin_box.png`):** Adds varying gold counts.
* **Speed Potions (`speed_potion.png`):** Grants the player a **1.5x speed multiplier** and tints the sprite light blue for 8.0 seconds.
* **Strength Potions (`strength_potion.png`):** Grants the player a **2.0x damage multiplier** and tints the sprite fiery orange/red for 8.0 seconds.

---

## 📊 Character Archetypes & Statistics

| Character | Role / Type | Health (HP) | Attack Damage | Cooldown (Seconds) | Combat Style |
| :--- | :--- | :---: | :---: | :---: | :--- |
| **Barbarian King** | Playable (Melee Tank) | 300 | 40 | 0.8s | High-HP tank. Launches a 2.5x speed dash upon attacking. |
| **Archer Queen** | Playable (Ranged Ally) | 180 | 25 | 1.2s | High DPS, fragile. Shoots straight arrows from distance. |
| **Goblin** | Enemy (Melee Swarmer) | 60 | 10 | 0.6s | Low HP, quick movement. Tries to swarm and lock down targets. |
| **Joker** | Enemy (Ranged Kiter) | 80 | 18 | 1.0s | Backs up when approached. Throws throw-and-dodge daggers. |
| **Dragon** | Enemy (Boss Class) | 600 | 50 (AOE) | 3.5s | Hovers vertically with sine-wave math. Shoots heavy explosive fireballs. |

---

## 🛠️ Building & Running Locally

### Prerequisites
To build this project, you need a C++ compiler (`g++`) and the **SFML 2.5+** library configured on your operating system.

### Build Instructions (Windows/Mingw-w64)
Compile the source code using `g++` and link the corresponding SFML static or dynamic libraries:

```bash
g++ -c src/*.cpp -I"C:\SFML\include"
g++ *.o -o RPG_Game -L"C:\SFML\lib" -lsfml-graphics -lsfml-window -lsfml-system
./RPG_Game.exe
Note: Ensure that your pics/ assets folder is located in the same directory as your compiled executable.

Controls
Movement: W, A, S, D or Arrow Keys to move the Barbarian King.

Attack / Dash: Press Spacebar to swing your axe and initiate a short speed-dash towards enemies.

Restart Game: Press R on the Game Over / Victory screen.

Exit Game: Press ESC.

🎓 Academic Context
Course: Object-Oriented Programming (CS1004)

Institution: FAST-NUCES, Karachi Campus (FAST National University of Computer and Emerging Sciences)

Development Timeline: May 2026

Developer: Anas Sheikh