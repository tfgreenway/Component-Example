#define SDL_MAIN_HANDLED
#include "Engine.h"
#include "GameObject.h"
#include "SpriteComponent.h"
#include "BodyComponent.h"
#include "SlideComponent.h"
#include "ControllerComponent.h"
#include "BobComponent.h"
#include "ComponentFactory.h"

int main(int argc, char* argv[]) {
    // Initialize the engine
    if (!Engine::init("SDL2 Game Engine", 800, 600)) {
        return -1;
    }

    SDL_Renderer* renderer = Engine::getRenderer();  // Assuming Engine provides a getRenderer method
    ComponentFactory factory;
    factory.registerDefaults();

    // Load textures into the texture manager
    Textures::load("hero", "squirrel.png", renderer);
    Textures::load("enemy", "squirrel.png", renderer);

    auto gameObjects = factory.loadLevel("game.yaml");

    for (auto& gameObject : gameObjects) {
        Engine::addGameObject(std::move(gameObject));
    }

    // Run the engine, which will handle updating and drawing the game objects
    Engine::run();

    return 0;
}
