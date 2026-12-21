# Symbiote v2

A ground-up C++17 text-based sci-fi horror Metroidvania.

## Current Milestone (Step 5A)
- **Player:** Biomass health/currency economy, Human/Liquid form-shifting, 16-slot smart-pointer inventory (`removeItem` support).
- **Items:** Abstract `Item` base class, `BiomassVial` consumable, and `KeyItem` (supports both consumable parts like fuses/gears and reusable keycards).
- **Rooms:** Modular `Room` class with floor items, form-gated exits, and explicit key-item locks (`unlockExit`).
- **World:** Dedicated `World` container class managing room storage and `loadDemoWorld()`.
- **Game Loop:** Playable CLI vertical slice with case-insensitive unique-prefix command parsing.

## Build & Run (Linux / g++)
```bash
g++ -std=c++17 -Wall -Wextra Player.cpp Item.cpp BiomassVial.cpp KeyItem.cpp Room.cpp World.cpp main.cpp -o symbiote
./symbiote
```
