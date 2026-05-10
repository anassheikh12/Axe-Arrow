# ⚔️ Rise of the Heroes: Rogue Survival

An action-packed, wave-based 2D top-down RPG Survival game developed in C++ using the **Simple and Fast Multimedia Library (SFML 3.0)**. This project was designed and implemented as a semester-end project for the **Object-Oriented Programming (OOP - CS1004)** course at **FAST-NUCES**.

The game features a robust **Multi-State Game Engine**, **Dynamic Background Scaling**, and an immersive **Interactive Codex**. It incorporates advanced OOP principles, state-machine-driven AI, and a high-fidelity visual experience through hand-crafted UI systems and dynamic environmental transitions.

---

## 🎮 Game Systems & Multi-State Engine

The core architecture has been overhauled into a comprehensive state-driven engine, allowing for seamless navigation between gameplay and management screens:

### 🏠 Main Menu
A cinematic landing page featuring 4-button navigation, dynamic sprite decorations, and a smooth "fading" transition system. Start your adventure, browse the library, or tweak your performance settings.

### 📜 Interactive Character & Loot Codex
A split-screen encyclopedia detailing every hero, enemy, and item in the game.
* **Left Panel:** High-detail previews of entities scaled up to 5x size.
* **Right Panel:** Comprehensive combat statistics (HP, Speed, Damage, Cooldown) and unique lore descriptions.
* **Controls:** Cycle through the database using the Left/Right Arrow keys.

### ⚙️ Settings & Performance
* **Music Toggle:** Global audio control for both Menu and Battle soundtracks.
* **Difficulty Scaling (Hard Mode):** An optional toggle that applies a **1.2x multiplier** to all Enemy HP and Attack Damage, providing an extra challenge for veteran players.
* **Controls Reference:** Built-in guide for all movement and combat keybinds.

### ⏸️ In-Game Pause System
Pressing **ESC** during active gameplay instantly freezes all character movement, projectile physics, and wave timers. The pause overlay allows you to adjust settings mid-battle or return to the menu safely.

---

## 🏞️ Multi-Scene Dynamic Backgrounds

We have transitioned from a tile-based grid system to a **Single-Image Dynamic Background** architecture.
* **Environmental Swapping:** The world backdrop automatically swaps based on your progress:
    * **MainMenu / Wave 1:** Greenery/Meadows (`bg1.png`)
    * **Wave 2:** Forest Depths (`bg2.png`)
    * **Wave 3:** Mountain Highlands (`bg3.png`)
    * **Wave 4:** Volcanic Lair (`bg4.png`)
* **Aspect Ratio Scaling:** A custom scaling algorithm ensures that every background perfectly fits your window boundaries, maintaining visual immersion regardless of resolution.

---

## ✨ Technical Highlights

### 🤖 1. Advanced Object-Oriented Design (OOP)
* **Singleton Pattern:** The `TextureManager` ensures optimal GPU memory usage by caching and sharing assets.
* **Inheritance & State Control:** A unified `Character` base class manages complex states: `IDLE`, `MOVING`, `ATTACK`, `HURT`, and `DEATH`.

### 🛡️ 2. Custom Physics & Collision
* **Anti-Stacking Logic:** Entities use a separation force algorithm to prevent overlapping, ensuring clear visual identification of targets.
* **Projectile Systems:** Physics-based arrows, daggers, and fireballs with AOE (Area of Effect) explosion logic for Boss attacks.

### 🧪 3. Interactive Loot & Buffs
* **Weighted Drops:** Defeated enemies drop potions (Heal, Speed, Strength) or Gold Chests based on randomized probability matrices.
* **Status Effects:** Potions grant temporary stat boosts and visual feedback (sprite tinting) to indicate active buffs.

---

## ⌨️ Controls Reference

| Action | Key / Input |
| :--- | :--- |
| **Movement** | W, A, S, D  or  Arrow Keys |
| **Hero Attack / Dash** | Spacebar |
| **Pause Game** | ESC |
| **Menu Navigation** | Mouse (Hover & Click) or Arrow Keys (Codex) |
| **Restart (Game Over)** | [R] Key |
| **Back to Menu** | [ESC] (from Summary or Settings) |

---

## 🛠️ Building Locally

### Prerequisites
* **SFML 3.0+**
* **C++17** compatible compiler (GCC/MinGW-w64 recommended)

### Build Command (Windows)
```bash
g++ src/*.cpp -I"include" -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio -o RPG_Game.exe -w
```
*Note: Ensure the `pics/`, `audio/`, and `fonts/` directories are present in the root directory.*

---

## 🎓 Academic Context
* **Course:** Object-Oriented Programming (CS1004)
* **Institution:** FAST-NUCES (Karachi Campus)
* **Development Timeline:** May 2026
* **Lead Developer:** Anas Sheikh