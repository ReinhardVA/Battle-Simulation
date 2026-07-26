# Battle Simulation

A real-time 2D battle simulator built in C++20. This project pits two teams (Red vs. Blue) against each other and utilizes a spatial partitioning grid to optimize neighbor search queries, allowing for efficient scale-up of unit interactions.

## Features

- **Spatial Grid Optimization:** Uses uniform spatial partitioning (`SpatialGrid`) to efficiently query nearby enemies, overcoming the performance bottlenecks of `BruteForce` distance checking.
- **Modern C++ Architecture:** Fully built using C++20 standards.
- **Custom App Engine Framework:** Hooks into a custom `Core::Application` for layered updates and event handling.
- **SFML Rendering:** Uses SFML primitives to visualize the active battlefield in real-time.

## Requirements
- **C++ Standard:** C++20
- **Build System:** CMake 3.15 or higher (configured for MSVC / Ninja)
- **Dependencies:** SFML

## Project Structure

The codebase is split into two primary modules: `Core`, acting as a re-usable lightweight engine framework, and `App`, representing our specific simulation logic.

### ⚙️ Core
The `Core` directory contains the foundational engine structure:
- `Source/Core/Application.cpp` & `.h`: Drives the main game loop, manages application timing (deltaTime), and iterates over attached `Layer` objects for update and render cycles.
- `Source/Core/Window.cpp` & `.h`: Wraps the SFML `sf::RenderWindow` to easily handle window creation, frame resizing, VSync, and event polling.
- `Source/Core/Layer.h`: A base interface structure for pushing modular application states/layers (like the main simulation) onto the `Application`.
- `Source/Core/Vector2.h`: A generic, templated math library for 2D vectors and normalization logic.
- `Source/Core/Renderer/Renderer.h`: A helper wrapper over SFML's drawing mechanisms.

### ⚔️ App
The `App` directory contains the specific game loop and logic implementations:
- `Main.cpp`: The entry point. Initializes the `Core::Application` and pushes the `SimulationLayer`.
- `Source/SimulationLayer.cpp` & `.h`: The primary game layer. Handles unit initialization, teams (Red vs Blue), pathfinding towards closest enemies, updating the grid, and drawing the combatants.
- `Source/SpatialGrid.cpp` & `.h`: Divides the simulation space into discrete cells. Used to dramatically reduce the complexity of "closest enemy" queries.
- `Source/Unit.cpp` & `.h`: The entity class maintaining individual stats like health, position.

## Overview of Algorithms

The project maintains two pathfinding and collision methodologies for study/reference:
- **`SimulationLayer::OnUpdate()`**: Takes advantage of the `SpatialGrid` by querying nearby units within a specific radius based on cell positioning.
- **`SimulationLayer::BruteForce()`**: A fallback O(n^2) method that iterates distance checks across all loaded units in the layer.

## Comparison
![ScalingGraph](scaling.png)

![Benchmark](benchmark.png)

