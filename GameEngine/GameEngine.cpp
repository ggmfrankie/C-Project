//
// Created by ertls on 16.02.2026.
//
#include <Jolt/Jolt.h>
#include "Jolt/RegisterTypes.h"
#include "Jolt/Core/Factory.h"

#include "GameEngine.hpp"

#include "Debug/Assert.hpp"
#include "Games/IGame.hpp"
#include "GLFW/glfw3.h"

namespace ggm {
    GameEngine* GameEngine::mEngineInstance = nullptr;

    GameEngine::GameEngine(IGame& game) :
        mGame(game),
        mScreen("My Window", 1020, 800)
    {}

    void GameEngine::loop() {
        double lastFrameTime = glfwGetTime();
        while (!glfwWindowShouldClose(mScreen.getWindowHandle())) {
            const double frameStart = glfwGetTime();
            const double delta = frameStart - lastFrameTime;

            glfwPollEvents();
            processTasks();

            mGame.onUpdate(delta);
            mScreen.update(delta);

            mScreen.render();
            lastFrameTime = frameStart;
        }
        glfwTerminate();
    }

    void GameEngine::init() {
        JPH::Factory::sInstance = new JPH::Factory();
        JPH::RegisterTypes();
        mGame.preInit({.screen = &mScreen, .commandRegistry = &mCommandRegistry});

        try {
            mScreen.init();
        } catch (const std::exception& e) {
            std::cerr << e.what();
            return;
        }

        mGame.postInit();
    }

    void GameEngine::pushTask(const EngineTask& t) {
        mTasks.push_back(t);
    }

    void GameEngine::processTasks() {
        while (!mTasks.empty()) {
            auto t = mTasks.front();
            mTasks.pop_front();
            t.execute();
        }
    }

    Screen& GameEngine::getScreen() {
        return mScreen;
    }

    CommandRegistry& GameEngine::getCommandRegistry() {
        return mCommandRegistry;
    }

    GameEngine& GameEngine::New(IGame& game) {
        mEngineInstance = new GameEngine(game);
        return *mEngineInstance;
    }

    GameEngine& GameEngine::Get() {
        Assert::check(mEngineInstance != nullptr);
        return *mEngineInstance;
    }
}
