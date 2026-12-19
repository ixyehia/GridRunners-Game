# GridRunners Game (CMPG102 — OOP C++ Project)

A 4-player object-oriented board game built in **C++** using the **CMUgraphics** 2D graphics library for the **CMPG102 — Programming Techniques (Fall 2026)** course at the **Faculty of Engineering, Cairo University (Computer Engineering Department)**.

Players design a custom 9×11 grid (Cells `1` to `99`) filled with **Multi-Node Elevators** and **Program Cards**, then switch to Play Mode to race to **Cell 99** while managing their coin wallets, turns, and strategic card effects.

---

## Screenshots

### Design Mode — Sample Grids
| Sample Grid 1 | Sample Grid 2 |
| :---: | :---: |
| ![Sample Grid 1](Sample_Grids/Sample_Grid_1.png) | ![Sample Grid 2](Sample_Grids/Sample_Grid_2.png) |

| Sample Grid 3 | Play Mode (Live Turn & HUD Highlighting) |
| :---: | :---: |
| ![Sample Grid 3](Sample_Grids/Sample_Grid_3.png) | ![Play Mode](docs/play_mode_preview.png) |

---

## Features

### Design Mode
- **Add Elevator:** Connect a source elevator to 1–4 exit elevators (placed in Rows 2–8) forming a symmetric bi-directional elevator network (`formElevatorsGroup`).
- **Add Program Card:** Place cards on valid empty cells (`2` to `98`) with interactive prompts and full validation.
- **Cancel Support (`Cancel` Icon / `ESC`):** Cleanly cancel ongoing Design Mode placement/input actions at any step without memory leaks.
- **Copy, Cut & Paste Card:** Polymorphic clipboard operations via `Card::Clone()`, supporting one-time paste and automatic card restoration (`RestoreCutCard`) if a cut card is not pasted.
- **Delete Game Object:** Remove cards or elevators cleanly (automatically detaching deleted elevators from any connected elevator groups).
- **Save & Open Grid:** Persist and reload full grid layouts (elevators, links, cards, and parameters) using text files (`Sample_Grids/*.txt`).
- **Switch to Play Mode:** Reset match state and transition into gameplay.

### Play Mode
- **4-Player Turn Loop (`P0`–`P3`):** Real-time top-right HUD displaying each player's wallet (`W`), step/cell (`S`), and turn count (`T`) with active-turn color highlighting.
- **Roll Dice:** Random roll (`1`–`6`) advancing the player and triggering cell objects.
- **Input Dice Value:** Choose a specific dice value (`1`–`6`) for a `5 * t` coin fee, with automatic fallback to normal `Roll Dice` if coins are insufficient.
- **Wallet Recharging Rule:** Every 4th turn recharges `10 * dice` coins instead of moving (or `30` coins once cumulative cancelled turns reach `>= 4`). Zero-coin players stay locked until recharge.
- **Multi-Node Elevators:** Randomly select a connected exit elevator; includes the **20-coin Downward Bypass Fee** prompt to cancel downward moves.
- **Winning Condition:** Full-round completion once any player reaches Cell `99`, resolved by highest wallet coins and fewest steps as tie-breaker.
- **New Game & Switch to Design Mode:** Reset match state or return to editing the grid.

### Implemented Program Cards
| Card | Effect | Design Parameters |
| :---: | :--- | :--- |
| **Card 1** | Deducts coins from the landing player's wallet | Deduction amount (`> 0`) |
| **Card 2** | Adds bonus coins to the landing player's wallet | Bonus amount (`> 0`) |
| **Card 3** | Bans the landing player for their next 2 execution turns | None |
| **Card 4** | Grants an immediate additional execution turn | None |
| **Card 5** | Moves player forward by a specified number of steps | Step count (`> 0`) |
| **Card 6** | Moves player backward by a specified number of steps | Step count (`> 0`) |
| **Card 7** | *(Bonus)* Swaps grid position with the next player in turn | None |
| **Card 9** | *(Bonus)* Steals 10% of coins from all competing players | None |

---

## OOP Architecture

The codebase strictly separates UI, application dispatch, grid state, and game objects:

```text
ApplicationManager ──► Input / Output (Exclusive CMUgraphics access)
        │
        ├──► Action (Abstract)
        │      ├── AddElevatorAction, AddCardAction, DeleteGameObjectAction
        │      ├── CopyCardAction, CutCardAction, PasteCardAction
        │      ├── SaveGridAction, OpenGridAction
        │      ├── SwitchToPlayModeAction, SwitchToDesignModeAction
        │      └── RollDiceAction, InputDiceValueAction, NewGameAction
        │
        └──► Grid (Owns 9x11 CellList & 4 Players)
               ├── Player
               └── Cell ──► GameObject (Abstract)
                              ├── Elevator
                              └── Card (Abstract) ──► CardOne..CardSix, CardSeven, CardNine
```

---

## Getting Started (Windows / Visual Studio)

### Prerequisites
- Windows with **Visual Studio** (2019 / 2022 / 2026) and the **Desktop development with C++** workload.

### Build & Run
1. Clone the repository:
   ```bash
   git clone https://github.com/ixyehia/GridRunners-Game.git
   cd <repo-name>
   ```
2. Open `PT-Project.sln` in Visual Studio.
   - *(If your Visual Studio version prompts to retarget the platform toolset from `v145`, accept the prompt to match your installed toolset.)*
3. Select **Debug | Win32** (or **Release | Win32**) and press **`Ctrl + F5`** to build and run.
4. Keep the working directory at the repository root so `images\` assets and `Sample_Grids\` load properly.

---

## Sample Grids Included
Pre-built grids ready to load via **Open Grid** in Design Mode:
- `Sample_Grids/Sample_Grid_1.txt`
- `Sample_Grids/Sample_Grid_2.txt`
- `Sample_Grids/Sample_Grid_3.txt`

---

## Team 15
- **Yassin Mohamed Abdelaty** — Player Logic, Play Mode Actions, Delete Object & Input Validation
- **Yehia Mahmoud Yehia** — Card System (`CardOne`–`CardSix`, `CardSeven`, `CardNine`), `AddCardAction`, Cancel Support & Phase 1 Integration
- **Mostafa Mansour Fattouh** — Multi-Node Elevators Setup, Grid Save/Open Persistence, Mode Switching & Clipboard (`Copy`/`Cut`/`Paste`)
