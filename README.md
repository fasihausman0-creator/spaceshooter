# 🚀 Space Shooter

<div align="center">

**A retro-inspired arcade space shooter built from scratch in C++ with [raylib](https://www.raylib.com/)**

10 handcrafted difficulty levels · A boss fight worthy of the name · A living, breathing background dogfight

`C++` · `raylib` · `Visual Studio`

</div>

---

## 🎮 About

**Space Shooter** puts you in the cockpit of a lone fighter standing between
Earth and an escalating alien invasion. Survive a practice run, then climb
through **10 named difficulty tiers** — from *Cadet* all the way to
**Nightmare** — where a heavily-armored master ship and its swarm of
escorts wait for you.

Every level ramps up the pressure: enemies get faster, helper ships pour
in from the sides, and by the time you reach the boss, dodging incoming
fire is just as important as landing your own shots.

## ✨ Features

- 🪐 **10 progressively harder levels** + a dedicated demo/practice level, each with its own name and identity (Cadet → Rookie → Pilot → Veteran → Ace → Elite → Specialist → Warlord → Commander → **Nightmare**)
- 👾 **Two enemy types** — regular fighters and fast-swarming helper ships — plus a **boss-only master ship** that only appears on the final level
- 🎯 **Three firing modes** — single shot, a 3-bullet spread, and a 2-bullet spread, each mapped to its own key
- 💥 **Frame-by-frame explosion animations** on every kill
- 🖤 **A living background** — a dimmed, fully independent dogfight (ships, tracer fire, stray explosions) drifts behind the actual gameplay purely for atmosphere
- 🏆 **Persistent high scores** — your best run is saved to disk and greets you next time you play
- 🔊 **Full audio** — looping background music and a laser sound effect on every shot
- ❤️ **A real risk/reward lives system** — get hit, or let an enemy slip past you, and you lose a life; lose all three and it's game over
- 🖱️ **Clickable start screen + in-game instructions** — no need to read a manual, the game explains itself

## 🕹️ Controls

| Action | Key |
|---|---|
| Move left | `←` or `A` |
| Move right | `→` or `D` |
| Fire (single shot) | `SPACE` |
| Fire (3-bullet spread) | `H` |
| Fire (2-bullet spread) | `J` |
| Confirm / Start | `ENTER` or mouse click |

## 🛠️ Built With

- **C++** — core game logic, no external game frameworks beyond raylib
- **[raylib](https://www.raylib.com/)** — rendering, input, audio, and windowing
- **Visual Studio** — build system and IDE

## 📦 Getting Started

### Prerequisites
- Visual Studio (2019 or later) with the **Desktop development with C++** workload
- [raylib](https://www.raylib.com/) installed and linked to the project

### Setup

1. **Clone the repository**
   ```bash
   git clone https://github.com/fasihausman0-creator/spaceshooter.git
   cd spaceshooter
   ```

2. **Add the assets**
   Create an `assets` folder in the project directory and place all game
   art and audio files inside it:
   ```
   assets/
   ├── background.jpg
   ├── bullet.png
   ├── enemy_ship.png
   ├── enemy_master_ship.png
   ├── helper_enemy.png
   ├── explosion.png
   ├── player_ship.png
   └── (background music + laser sound effect)
   ```

3. **Open and build**
   Open `spaceshooter.vcxproj` in Visual Studio, make sure raylib is
   linked correctly, then hit **Build → Build Solution** (or `Ctrl+Shift+B`).

4. **Run it**
   Press `F5` or click the green **Local Windows Debugger** button.

## 📁 Project Structure

```
spaceshooter/
├── main.cpp            # Game loop & state machine — ties everything together
├── GameState.h         # Defines the game's states (menu, playing, game over, etc.)
├── Levels.h            # Difficulty scaling: level names, speed, helper counts
├── Player.h            # Player ship movement, bullets, firing modes
├── Enemy.h             # Regular ships, helper ships, and the boss
├── EnemyBullets.h      # Enemy/boss projectiles
├── Explosion.h         # Sprite-sheet explosion animations
├── Background.h        # Starfield, parallax nebula, background dogfight
├── Audio.h             # Music & sound effect handling
├── GUI.h               # Start screen, instructions, HUD, end screens
├── HighScore.h         # Persistent high score save/load
└── assets/             # Sprites & audio (not tracked — see Setup)
```

## 🖼️ Screenshots

> _Add a few screenshots or a short gameplay GIF here once you have some —
> a visual preview is the single biggest thing that makes a repo page
> stop a viewer mid-scroll._

## 🗺️ Roadmap Ideas

- [ ] Local leaderboard (top 5 scores, not just one high score)
- [ ] Power-ups (shields, rapid fire, extra lives)
- [ ] Additional boss variety beyond level 10
- [ ] Controller support

## 👤 Author

**Fasiha**
Software Engineering — Virtual University of Pakistan
[GitHub](https://github.com/fasihausman0-creator)

## 📄 License

This project is available for educational and personal use. Feel free to
fork it, learn from it, and build on it.

---

<div align="center">

⭐ **If you liked this project, consider giving it a star!** ⭐

</div>