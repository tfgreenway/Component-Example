#pragma once

#include <map>
#include <functional>
#include <string>

#include "GameObject.h"
#include "SpriteComponent.h"
#include "BodyComponent.h"
#include "ControllerComponent.h"
#include "SlideComponent.h"
#include "BobComponent.h"
#include <memory>
#include <yaml-cpp/yaml.h>
#include <vector>
#include <stdexcept>

class ComponentFactory {
public:
    void registerComponent(
        const std::string& name,
        std::function<std::unique_ptr<Component>(GameObject&, const YAML::Node&)> creator)
    {
        creators[name] = creator;
    }

    std::unique_ptr<Component> createComponent(
        const std::string& name,
        GameObject& parent, const YAML::Node& settings) {

        auto it = creators.find(name);

        if (it == creators.end()) {
            return nullptr;
        }

        return it->second(parent, settings);
    }

    void registerDefaults() {
        registerComponent("BobComponent",
            [](GameObject& parent, const YAML::Node& settings) {
                return std::make_unique<BobComponent>(parent);
            });
        registerComponent("BodyComponent",
            [](GameObject& parent, const YAML::Node& settings) {
                return std::make_unique<BodyComponent>(parent, settings["x"].as<int>(), settings["y"].as<int>());
            });
        registerComponent("SpriteComponent",
            [](GameObject& parent, const YAML::Node& settings) {
                return std::make_unique<SpriteComponent>(parent, settings["texture"].as<std::string>());
            });
        registerComponent("ControllerComponent",
            [](GameObject& parent, const YAML::Node& settings) {
                return std::make_unique<ControllerComponent>(parent);
            });
        registerComponent("SlideComponent",
            [](GameObject& parent, const YAML::Node& settings) {
                return std::make_unique<SlideComponent>(parent, settings["speed"].as<int>(), settings["left"].as<int>(), settings["right"].as<int>());
            });
    }

    std::vector<std::unique_ptr<GameObject>> loadLevel(
        const std::string& filename)
    {
        YAML::Node config = YAML::LoadFile(filename);
        std::vector<std::unique_ptr<GameObject>> objects;

        for (const auto& objectData : config["Objects"]) {
            auto gameObject = std::make_unique<GameObject>();

            for (const auto& componentData : objectData["Components"]) {
                std::string type = componentData["type"].as<std::string>();

                auto component = createComponent(type, *gameObject, componentData);

                if (!component) {
                    throw std::runtime_error("Unknown component type: " + type);
                }

                gameObject->addComponent(std::move(component));
            }

            objects.push_back(std::move(gameObject));
        }

        return objects;
    }

private:
    std::map<std::string,
        std::function<std::unique_ptr<Component>(GameObject&, const YAML::Node&)>> creators;

};