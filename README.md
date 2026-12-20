# Text Adventure RPG

A terminal role-playing game written in C++ (Sep to Dec 2024).

You wake up in a shipwreck and explore a grid of rooms, from a forest cabin to a mountain meadow, fighting creatures like a goblin named Pizza and a dragon named Flappy on the way to safety.

## Features

- Grid-based map: move right, left, up or down between rooms
- Path, combat, treasure and winning rooms
- Turn-based combat with random damage, and health recovery after each fight
- Sword upgrades collected from treasure rooms
- Input checking on every choice

Rooms, the player and rewards are modelled with structs, an enum for room types, and vectors.

## Build and run

```
g++ -std=c++20 game.cpp -o adventure
./adventure
```
