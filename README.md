# ⚔️ AXE & ARROW: Shadow of the Rogue

An action-packed, wave-based 2D top-down RPG Survival game developed in C++ using the **Simple and Fast Multimedia Library (SFML 3.0)**. This project was designed and implemented as a semester-end project for the **Object-Oriented Programming (OOP - CS1004)** course at **FAST-NUCES**.

The game features a robust **Multi-State Game Engine**, **Dynamic Background Scaling**, and an immersive **Interactive Codex**. It incorporates advanced OOP principles, state-machine-driven AI, and a high-fidelity visual experience through hand-crafted UI systems and dynamic environmental transitions.

---

## 🎮 Game Systems & Multi-State Engine

The core architecture has been overhauled into a comprehensive state-driven engine, allowing for seamless navigation between gameplay and management screens:

### 🎬 Cinematic Startup Sequence
* **Splash Screen:** A high-impact intro featuring the game's logo on a pitch-black background with the primary theme music starting immediately.
* **Dynamic Loading:** A 1.5s professional loading sequence with a functional progress bar and "Entering the Arena" status messages, emulating AAA titles like Clash Royale.

### 🏠 Main Menu
A premium landing page featuring the new `mainmenu.jpg` environmental backdrop. The UI has been intelligently shifted to the left to complement the artwork, providing a cleaner, more focused entry point.

### 📜 Interactive Character & Loot Codex
A split-screen encyclopedia detailing every hero, enemy, and item in the game.
* **Left Panel:** High-detail previews of entities scaled up to 5x size.
* **Right Panel:** Comprehensive combat statistics (HP, Speed, Damage, Cooldown) and unique lore descriptions.
* **Controls:** Cycle through the database using the Left/Right Arrow keys.

### ⚙️ Settings & Audio Control
* **Independent Audio Toggles:** Separate controls for **Background Music** and **Sound Effects (SFX)**, allowing players to mute combat sounds while keeping the music active (or vice versa).
* **Difficulty Scaling (Hard Mode):** An optional toggle that applies a **1.2x multiplier** to all Enemy HP and Attack Damage.
* **Improved Legibility:** All selection headings now feature dark outlines to ensure 100% visibility against vibrant backgrounds.

### ⏸️ In-Game Pause System
Pressing **ESC** during active gameplay instantly freezes all character movement, projectile physics, and wave timers. The pause overlay allows you to adjust settings mid-battle or return to the menu safely.

---

## 🏞️ Multi-Scene Dynamic Backgrounds

We have transitioned from a tile-based grid system to a **Single-Image Dynamic Background** architecture.
* **Environmental Swapping:** The world backdrop automatically swaps based on your progress:
    * **MainMenu / Selection Screens:** Premium Cinematic Backdrop (`mainmenu.jpg`)
    * **Wave 1:** Greenery/Meadows (`bg1.png`)
    * **Wave 2:** Forest Depths (`bg2.png`)
    * **Wave 3:** Mountain Highlands (`bg3.png`)
    * **Wave 4:** Volcanic Lair (`bg4.png`)
* **Global Scaling:** A robust scaling algorithm ensures that every background fills the entire screen (handling both Window and View boundaries) regardless of monitor resolution.

---

## ✨ Technical Highlights

### 🤖 1. Advanced Object-Oriented Design (OOP)
* **Singleton Pattern:** The `TextureManager` and `AudioManager` ensure optimal memory usage and centralized state control.
* **Inheritance & State Control:** A unified `Character` base class manages complex states: `IDLE`, `MOVING`, `ATTACK`, `HURT`, and `DEATH`.

### 🛡️ 2. Custom Physics & Collision
* **Anti-Stacking Logic:** Entities use a separation force algorithm to prevent overlapping.
* **Projectile Systems:** Physics-based arrows, daggers, and fireballs with AOE (Area of Effect) explosion logic.

### 🧪 3. Corrected Wave Statistics
* **Wave Cleared Tracking:** Implemented a dedicated `m_wavesCleared` system to accurately report completion stats (e.g., "Cleared: 3 / 4") on the Game Over screen, regardless of which wave you perished in.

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
* **Lead Developer:** Anas Sheikh
* **Timeline:** May 2026