#include "Core/Engine.hpp"
#include "Utils/Logger.hpp"

int main(int argc, char* argv[]) {
    (void)argc;
    (void)argv;

    MetaForge::EngineConfig config;
    config.window.title = "MetaForge 3D Engine";
    config.window.width = 1920;
    config.window.height = 1080;
    config.enableEditor = true;
    config.enableVSync = true;
    config.enableDebugOutput = true;

    auto& engine = MetaForge::Engine::getInstance();

    if (!engine.initialize(config)) {
        MetaForge::Logger::error("Failed to initialize MetaForge Engine");
        return -1;
    }

    engine.run();
    engine.shutdown();

    return 0;
}
