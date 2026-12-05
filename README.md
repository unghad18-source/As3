# Crazy Bird Challenge (C++ & Raylib)

- **Student Name & ID:** Ghadeer Ahmad Alnaumim — kh2510419
- **Repository:** https://github.com/unghad18-source/As3
- **Final Commit:** `master` (latest commit on GitHub)

---

## 1. Build Steps & Controls
### Build & Run
1. Open `As3.slnx` in **Microsoft Visual Studio** (x64, Debug/Release) with **Raylib** configured.
2. Press **Ctrl + Shift + B** to build, then **F5** (or **Ctrl + F5**) to run.

### Controls
- **Enter:** Start the game from the Title screen.
- **Left Mouse Drag & Release:** Pull the bird back in the slingshot and launch.
- **Space (Mid-Flight):** Activate `DashBird` ability (speed dash + pierce through 1 block).
- **P:** Pause / Resume the game (freezes physics, collisions, and shot timer).
- **R:** Reset level, bird, score, and 3 attempts, returning to the Title screen.
- **Esc:** Quit the application.

### Configuration (`GameConfig.h`)
- Window: `1000 x 600` | Ground Y: `540.0f`
- Slingshot Anchor: `(180, 430)` | Max Pull: `120.0f` | Launch Strength: `7.5f`
- Gravity: `900.0f` | Bird Radius: `18.0f` | Attempts: `3` | Shot Timeout: `5.0s`

---

## 2. OOP Design & Memory Ownership
- **Abstraction & Inheritance:** `GameObject` is an abstract base class with a virtual destructor (`~GameObject()`) and pure virtual `Draw()` and `Reset()`. `Bird`, `Block`, and `Target` derive from `GameObject`; `DashBird` derives from `Bird`.
- **Encapsulation:** `Bird` keeps position and velocity private (using a protected `SetVelocity` for `DashBird`). `Block` and `Target` store geometry privately; `GameObject` manages active state via `IsActive()` / `SetActive()`.
- **Polymorphism:** `Level` stores `std::vector<GameObject*>` and calls `Draw()` and `Reset()` polymorphically. `Game` invokes virtual `ActivateAbility()` / `CanPierce()` on `DashBird`.
- **Ownership:** `Level` is the sole owner of dynamically allocated `Block` and `Target` objects. They are allocated once in `SetupDefaultLevel()`, reset in place on restart (`ResetAll()`), and deleted once in `~Level()`. Copying `Level` is disabled (`= delete`). `Game` owns `DashBird` directly by value.

---

## 3. Stage 1 Testing (`F1`–`F6`) & Bug Fix Record
| ID | Requirement | Result |
| :--- | :--- | :--- |
| **F1** | Drag backwards, clamp to max pull, release to launch; ignore aiming while flying | Pass |
| **F2** | Velocity from `(anchor - dragged) * strength` with gravity & `dt` curved flight | Pass |
| **F3** | 6 breakable blocks + 3 targets; hit objects deactivate and skip future collisions | Pass |
| **F4** | 3 attempts consumed on valid launch only; shot ends on hit/ground/bounds/timeout | Pass |
| **F5** | +10 per block, +100 per target once; instant win at 0 targets; lose after final shot | Pass |
| **F6** | `Enter`, `P`, `R`, `Esc` controls and HUD (Score, Attempts, Targets Left) work | Pass |

- **Bug & Retest Record:** Fast shots occasionally skipped thin 25px blocks in a single frame. Fixed by adding 3 physics sub-steps per frame (`subDt = dt / 3`) inside `Game::Update()` and retested with full-power shots—all collisions now register reliably.

---

## 4. Stage 2 Innovative Extension (`DashBird`)
- **Idea & Purpose:** Added a mid-flight **Dash & Block-Pierce** ability (`Space`) so players can break through protective fortress walls and hit targets behind them in a single shot.
- **Behavior Before vs. After:** Before, any block hit immediately ended the shot. After, pressing `Space` once mid-flight boosts horizontal velocity (`1.6x`), flattens vertical drop (`0.4x`), displays a gold aura, and allows piercing through **1 block** before continuing flight.
- **OOP Integration:** Created `DashBird : public Bird`, overriding `ActivateAbility()`, `CanPierce()`, `ConsumePierce()`, `Draw()`, and `Reset()`.
- **Tests:** Tested normal `Space` activation (gold ring + 1-block pierce), edge case (pressing `Space` twice does not re-trigger), `P` pause (freezes dash), and `R` restart (resets `abilityUsed` and `pierceAvailable`).

---

## 5. AI Use & Credits
- **AI Example 1:** Used AI assistance to structure the OOP class headers (`GameObject`, `Bird`, `Level`, `Game`) with safe pointer ownership; verified by compiling in Visual Studio and testing restarts (`R`).
- **AI Example 2:** Used AI assistance to implement the sub-stepping collision loop and `DashBird` ability hooks; verified through live gameplay testing of F1–F6 and Stage 2.
- **Credits:** Built using C++ and [Raylib](https://www.raylib.com/).
