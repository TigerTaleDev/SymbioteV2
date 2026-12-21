# Symbiote v2

A ground-up C++17 text-based sci-fi horror Metroidvania.

## Current Baseline (Steps 1–4)
- **Player:** Biomass health/currency economy, Human/Liquid form-shifting, 16-slot smart-pointer inventory.
- **Items:** Abstract `Item` base class and `BiomassVial` consumable subclass.
- **Rooms:** Modular `Room` class with floor items and form-gated `Exit` obstacles (`traverseMessage` + form-aware fallbacks).
- **Game Loop:** Playable 2-room CLI vertical slice with case-insensitive unique-prefix command parsing.

## Build & Run (Linux / g++)
```bash
g++ -std=c++17 -Wall -Wextra Player.cpp Item.cpp BiomassVial.cpp Room.cpp main.cpp -o symbiote
./symbiote
```
