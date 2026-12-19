<div align="center">

# GridRunners

**A 4-player object-oriented board game built in C++ with the CMUgraphics 2D library**

![C++](https://img.shields.io/badge/Language-C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![OOP](https://img.shields.io/badge/Architecture-Object--Oriented-2EA44F?style=for-the-badge)
![Visual Studio](https://img.shields.io/badge/IDE-Visual%20Studio-5C2D91?style=for-the-badge&logo=visualstudio&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20(Win32)-0078D6?style=for-the-badge&logo=windows&logoColor=white)

[Overview](#overview) • [Screenshots](#screenshots) • [Features](#features) • [Program Cards](#program-cards) • [Architecture](#architecture) • [Getting Started](#getting-started) • [Team](#team)

</div>

---

## Overview

**GridRunners** is a strategic 4-player board game played across a customizable **9×11 grid** (Cells `1` to `99`). Players first design a custom arena using **Multi-Node Elevators** and **Program Cards**, then switch to **Play Mode** to race toward **Cell 99** while managing coin wallets, turn bans, bypass fees, and tactical card effects.

---

## Screenshots

| Play Mode — Live Match & Active-Turn HUD | Design Mode — Grid Layout 1 |
| :---: | :---: |
| ![Play Mode](docs/play_mode_preview.png) | ![Sample Grid 1](Sample_Grids/Sample_Grid_1.png) |

| Design Mode — Grid Layout 2 | Design Mode — Grid Layout 3 |
| :---: | :---: |
| ![Sample Grid 2](Sample_Grids/Sample_Grid_2.png) | ![Sample Grid 3](Sample_Grids/Sample_Grid_3.png) |

---

## Features

### Design Mode
- **Multi-Node Elevators:** Connect a source elevator to `1–4` exit elevators (Rows `2–8`) forming a symmetric bi-directional elevator network.
- **Program Card Placement:** Place cards on valid empty cells (`2–98`) with interactive parameter validation.
- **Clipboard Operations:** Full **Copy**, **Cut**, and one-time **Paste** powered by polymorphic cloning (`Card::Clone()`), including automatic restoration of unpasted cut cards.
- **Object Deletion:** Remove cards or elevators while cleanly detaching deleted nodes from connected elevator groups.
- **Save & Open Grids:** Serialize and reload complete grid configurations via text files (samples included in `Sample_Grids/`).
- **Graceful Cancellation:** Cancel ongoing placement or parameter prompts anytime via the **Cancel** toolbar icon or `ESC`.

### Play Mode
- **Live Turn-Based HUD:** Tracks all 4 players (`P0`–`P3`) in the top bar with Wallet (`W`), Step/Cell (`S`), Turn Count (`T`), and active-player color highlighting.
- **Dice Actions:** Roll a random `1–6` dice value or spend `5 × t` coins via **Input Dice Value** (with automatic fallback to a normal roll if coins are insufficient).
- **Wallet Recharging Rule:** Every 4th turn recharges `10 × dice` coins instead of moving (or `30` coins once cumulative cancelled turns reach `>= 4`). Zero-coin players stay locked until their next recharge.
- **Downward Bypass Fee:** Stepping onto an elevator picks a connected exit randomly; downward moves offer a `20`-coin bypass option to cancel the drop and stay in place.
- **Full-Round Win Condition:** Once any player reaches Cell `99`, all remaining players complete the round; ties are broken by highest wallet balance, then fewest steps.
- **Session Controls:** Start a **New Game** at any time or switch seamlessly back to **Design Mode**.

---

## Program Cards

| Card | Effect | Design Input |
| :---: | :--- | :--- |
| **Card 1** | Deducts coins from the landing player's wallet | Deduction amount (`> 0`) |
| **Card 2** | Adds bonus coins to the landing player's wallet | Bonus amount (`> 0`) |
| **Card 3** | Bans the landing player from their next 2 execution turns | — |
| **Card 4** | Grants the landing player an immediate additional turn | — |
| **Card 5** | Advances the player forward by a specified number of cells | Step count (`> 0`) |
| **Card 6** | Moves the player backward by a specified number of cells | Step count (`> 0`) |
| **Card 7** | Swaps grid positions with the next player in turn order | — |
| **Card 9** | Steals 10% of coins from all competing players | — |

---

## Architecture

The project applies strict **Object-Oriented Design** principles:
- **Polymorphism & Abstract Base Classes:** `Action`, `GameObject`, and `Card` define virtual interfaces implemented by every concrete command and board item.
- **Encapsulation & Class Responsibilities:** `Grid` exclusively manages `CellList` and `PlayerList`, preventing external direct access.
- **GUI Isolation:** All rendering and input handling are strictly encapsulated inside `Output` and `Input` over `CMUgraphicsLib`.

```text
ApplicationManager
 ├── Input / Output        (Exclusive CMUgraphics GUI boundary)
 ├── Action                (Design & Play Mode command hierarchy)
 │    ├── AddElevatorAction, AddCardAction, DeleteGameObjectAction
 │    ├── CopyCardAction, CutCardAction, PasteCardAction
 │    ├── SaveGridAction, OpenGridAction, SwitchToPlayModeAction, SwitchToDesignModeAction
 │    └── RollDiceAction, InputDiceValueAction, NewGameAction
 └── Grid                  (9x11 CellList & 4 Players)
      ├── Player
      └── Cell ──► GameObject
                    ├── Elevator
                    └── Card ──► CardOne .. CardSix, CardSeven, CardNine
```

---

## Getting Started

### Prerequisites
- Windows OS
- **Visual Studio** (`2019`, `2022`, or `2026`) with the **Desktop development with C++** workload

### Build & Run
1. Clone the repository:
   ```bash
   git clone https://github.com/ixyehia/GridRunners-Game.git
   cd GridRunners-Game
   ```
2. Open `PT-Project.sln` in Visual Studio *(accept the toolset retarget prompt if using an older VS version)*.
3. Select **Debug | Win32** (or **Release | Win32**) and press **`Ctrl + F5`** to build and launch.
4. Load any ready-made grid in Design Mode via **Open Grid** (e.g., `Sample_Grids/Sample_Grid_1.txt`).

---

## Team

**Team 15** — CMPG102 (Programming Techniques), Computer Engineering Department, Cairo University:
- **Yassin Mohamed Abdelaty**
- **Yehia Mahmoud Yehia**
- **Mostafa Mansour Fattouh**
