# Component Example

A C++ game engine project built with SDL2. The project uses a component-based architecture, allowing game objects to combine different behaviors such as sprites, movement, and player controls.

Game objects and their components can be defined in a YAML configuration file and created at runtime using a `ComponentFactory`.

## Components

The game uses a component-based architecture. Each `GameObject` can contain multiple components that provide different behaviors.

The project includes the following components:

- **SpriteComponent:** Displays a texture for a game object.
- **BodyComponent:** Stores position and movement information for a game object.
- **ControllerComponent:** Handles player input using the keyboard.
- **SlideComponent:** Moves an object horizontally between specified boundaries.
- **BobComponent:** Moves an object vertically to create a bobbing effect.

## YAML Loading

The `ComponentFactory` creates components based on their types and settings in `game.yaml`. This allows game objects and their components to be configured in a YAML file instead of being created manually in `main.cpp`.

## Requirements

- C++ compiler compatible with the project
- Visual Studio with C++ development tools
- SDL2
- yaml-cpp

## Building and Running

1. Clone or download the repository.
2. Open `Component Example.sln` in Visual Studio.
3. Allow Visual Studio to finish loading the project and dependencies.
4. Build the solution.
5. Run the project using the Local Windows Debugger.

## Configuration

Game objects and their components are defined in `game.yaml`. The `ComponentFactory` reads this configuration and creates the corresponding components when the game starts.

## Game Demo

The screenshot below shows the game running with the player and enemy objects. The player is controlled by the keyboard, while the enemy demonstrates the sliding and bobbing behaviors.

![Game demo screenshot](images/game-demo.png)