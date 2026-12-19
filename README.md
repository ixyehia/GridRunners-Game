<div align="center">

<img src="docs/banner.png" alt="GridRunners Banner" width="100%" />

<br/>

![C++](https://img.shields.io/badge/C%2B%2B-Win32%20%7C%20MSVC-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![OOP](https://img.shields.io/badge/Design-Strict%20OOP%20%26%20Polymorphism-2EA44F?style=for-the-badge)
![Graphics](https://img.shields.io/badge/Engine-CMUgraphics%202D-00A8B5?style=for-the-badge)
![IDE](https://img.shields.io/badge/Visual%20Studio-2019%20%2F%202022%20%2F%202026-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)

<h3>A 4-Player Object-Oriented Board Game Built in Modern C++</h3>

<p>
  <a href="#live-demo">Live Demo</a> •
  <a href="#architecture">Architecture</a> •
  <a href="#engineering-highlights">Engineering</a> •
  <a href="#features">Features</a> •
  <a href="#program-cards">Cards</a> •
  <a href="#screenshots">Gallery</a> •
  <a href="#getting-started">Quick Start</a> •
  <a href="#team">Team</a>
</p>

</div>

---

## Live Demo

<div align="center">
  <img src="docs/demo.gif" alt="GridRunners Design & Play Mode Gameplay Demo" width="92%" />
  <br/>
  <sub><i>Loading a saved arena, switching into Play Mode, triggering Card 1 coin deduction, tracking live HUD turn highlights, and riding a multi-node Elevator jump (Cell 14 → Cell 36).</i></sub>
</div>

---

## Overview

**GridRunners** is a two-mode, 4-player tabletop strategy game running on a **9×11 grid (Cells 1–99)**. Players build custom boards in **Design Mode** using bi-directional multi-node **Elevators** and **Program Cards**, serialize arenas to disk, and compete in **Play Mode** to reach **Cell 99** while balancing coin economy, recharge cycles, bypass fees, and turn disruption cards.

---

## Architecture

The codebase separates **GUI I/O**, **Command Dispatch (`Action`)**, **Grid State**, and **Polymorphic Game Objects** with zero global state or encapsulation leaks.

### Class Hierarchy

```mermaid
classDiagram
    class ApplicationManager {
        -Grid* pGrid
        -Input* pIn
        -Output* pOut
        +ExecuteAction(ActionType)
        +UpdateInterface()
    }
    class Input
    class Output
    class Grid {
        -Cell* CellList
        -Player* PlayerList
        -Card* Clipboard
        +SaveAll(ofstream, ObjectType)
        +UpdateInterface()
    }
    class Cell
    class Player
    class Action {
        <<abstract>>
        +ReadActionParameters()*
        +Execute()*
    }
    class GameObject {
        <<abstract>>
        +Draw(Output*)*
        +Apply(Grid*, Player*)*
        +Save(ofstream)*
        +Load(ifstream)*
    }
    class Elevator {
        -Cell** targetElevatorsCells
        +formElevatorsGroup()
    }
    class Card {
        <<abstract>>
        #int cardNumber
        +ReadCardParameters(Grid*)
        +Clone(CellPosition)*
    }

    ApplicationManager --> Input
    ApplicationManager --> Output
    ApplicationManager --> Grid
    ApplicationManager ..> Action : dispatches
    Grid *-- Cell
    Grid *-- Player
    Cell o-- GameObject
    GameObject <|-- Elevator
    GameObject <|-- Card
    Card <|-- CardOne_to_Six
    Card <|-- CardSeven_and_Nine
    Action <|-- DesignModeActions
    Action <|-- PlayModeActions
```

### Turn Execution Pipeline

```mermaid
flowchart LR
    Start["Player Turn (Roll or Input Dice)"] --> Banned{"Banned Turns > 0?"}
    Banned -- Yes --> DecBan["Decrement Ban + Increment Turn"]
    DecBan --> Rechk{"Turn == 4?"}
    Banned -- No --> Turn4{"Turn == 4?"}
    Rechk -- Yes --> Recharge["Recharge Wallet (10x Dice or 30)"]
    Turn4 -- Yes --> Recharge
    Turn4 -- No --> Coins{"Wallet > 0 or Paid Fee?"}
    Coins -- No --> Stay["Turn Cancelled (Wait for Recharge)"]
    Coins -- Yes --> Move["Move Player & Check Cell 99"]
    Move --> Obj{"Cell Has Object?"}
    Obj -- Card --> CardFX["Apply Card Effect (Chain Guard <= 10)"]
    Obj -- Elevator --> Bypass{"Downward & Wallet >= 20?"}
    Bypass -- Pay 20 --> StayElev["Cancel Drop & Stay"]
    Bypass -- Decline / Move --> Jump["Teleport to Random Exit Elevator"]
```

---

## Engineering Highlights

- **Strict Encapsulation & Pure Polymorphism:** `Grid` privately owns `CellList` and `PlayerList` with zero raw collection getters; saving, loading, cloning, drawing, and gameplay effects dispatch dynamically through virtual methods (`GameObject::Apply`, `Save`, `Load`, `Card::Clone`).
- **Bi-Directional Elevator Graph & Safe Deletion:** Elevators form symmetric connected components (`formElevatorsGroup`), automatically detach dangling pointers across all linked nodes on removal (`DetachElevatorFromGroups`), and rebuild graph references in two passes during file loading (`ResolveLoadedElevators`).
- **Transactional Cut/Copy/Paste Clipboard:** `CutCardAction` supports one-click cancellation and automatically restores the cut card visually onto the grid (`RestoreCutCard`) if the user switches modes or invokes another command before pasting.
- **Cycle-Safe Movement & Input Hardening:** Bounded card-chain recursion (`chainDepth <= 10`) guards against cyclic `Card 5 ↔ Card 6` loops; custom Win32 input handling filters `ARROW`/`FUNCTION` key collisions (`VK_UP`/`F8` vs `Backspace`) and adjusts window client bounds (`AdjustWindowRect`) for Windows 10/11 DWM frames.

---

## Features

| Design Mode | Play Mode |
| :--- | :--- |
| **Add Elevator:** `1–4` connected targets across Rows `2–8` | **Roll Dice:** Random `1–6` roll with full turn state handling |
| **Add Program Card:** Validated placement on Cells `2–98` | **Input Dice Value:** Choose `1–6` for `5 × t` coins (auto-fallback) |
| **Copy / Cut / Paste Card:** Polymorphic cloning & auto-restore | **4-Turn Recharge:** `10 × dice` coins (or `30` after `4+` cancelled turns) |
| **Delete Game Object:** Clean memory & elevator-link cleanup | **Downward Bypass Rule:** Optional `20`-coin fee to reject downward elevators |
| **Save & Open Grid:** Full persistence to/from `.txt` files | **Full-Round Win Rule:** Completes round at Cell `99` with wallet/step tie-break |
| **Cancel (`Cancel` / `ESC`):** Abort any active action cleanly | **Active-Turn HUD:** Live `W / S / T` display with color-coded turn highlight |

---

## Program Cards

| Card | Effect | Design Parameters |
| :---: | :--- | :--- |
| **Card 1** | Deducts coins from the landing player's wallet | Positive coin amount |
| **Card 2** | Adds bonus coins to the landing player's wallet | Positive coin amount |
| **Card 3** | Bans the landing player for their next `2` execution turns | — |
| **Card 4** | Grants an immediate extra turn to the landing player | — |
| **Card 5** | Moves the player forward by `N` steps | Positive step count |
| **Card 6** | Moves the player backward by `N` steps | Positive step count |
| **Card 7** | Swaps grid position with the next player in turn order | — |
| **Card 9** | Steals `10%` of coins from all competing players | — |

---

## Screenshots

| Play Mode — Live HUD & Turn Highlight | Design Mode — Sample Grid 1 |
| :---: | :---: |
| ![Play Mode](docs/play_mode_preview.png) | ![Sample Grid 1](GridRunners/Sample_Grids/Sample_Grid_1.png) |

| Design Mode — Sample Grid 2 | Design Mode — Sample Grid 3 |
| :---: | :---: |
| ![Sample Grid 2](GridRunners/Sample_Grids/Sample_Grid_2.png) | ![Sample Grid 3](GridRunners/Sample_Grids/Sample_Grid_3.png) |

---

<details>
<summary><b>Technical Reference: Grid File Format & Repository Structure</b></summary>

### Saved Grid Text Format
```text
<Number_of_Elevators>
<Source_Cell> <Num_Connected> <Target_1> [<Target_2> ...]
...
<Number_of_Cards>
<Card_Type> <Cell_Num> [<Parameter>]
...
```

### Repository Structure
```text
GridRunners-Game/
 ├── README.md
 ├── docs/                               # README banner, gameplay GIF & Play Mode preview
 └── GridRunners/                        # Visual Studio C++ solution & source directory
      ├── PT-Project.sln / .vcxproj      # Solution & project files
      ├── Main.cpp                       # Application entry loop
      ├── ApplicationManager.*           # Action lifecycle & dispatch
      ├── Action.*                       # Abstract base & 13 concrete Design/Play actions
      ├── Grid.* / Cell.* / CellPosition.* # 9x11 mainframe state & coordinate math
      ├── Player.*                       # Turn tracking, wallet economy & movement rules
      ├── GameObject.* / Elevator.*      # Multi-node elevator network & bypass rule
      ├── Card.* / CardOne..CardNine.*   # Polymorphic program cards (1–6, 7, 9)
      ├── Input.* / Output.*             # Exclusive CMUgraphics GUI boundary
      ├── CMUgraphicsLib/                # 2D graphics & Win32 event library
      ├── images/                        # Toolbar & game object JPEG icons
      └── Sample_Grids/                  # 3 ready-to-load arenas & screenshots
```

</details>

---

## Getting Started

1. **Clone the repository**
   ```bash
   git clone https://github.com/ixyehia/GridRunners-Game.git
   cd GridRunners-Game
   ```
2. **Open in Visual Studio (`2019` / `2022` / `2026`)**
   - Double-click `GridRunners/PT-Project.sln` *(if prompted to retarget from `v145` on an older VS version, accept to match your local toolset)*.
3. **Build & Run**
   - Select **`Debug | Win32`** (or **`Release | Win32`**) and press **`Ctrl + F5`**.
4. **Try Sample Arenas**
   - Click **Open Grid** in Design Mode and enter `Sample_Grids\Sample_Grid_1.txt` (or `2` / `3`) when running from `GridRunners/`.

---

## Team

- **Yassin Mohamed Abdelaty**
- **Yehia Mahmoud Yehia**
- **Mostafa Mansour Fattouh**
