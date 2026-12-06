#include <raylib.h>
#include <raymath.h>
#include <rlImGui.h>
#include <box2d/box2d.h>

#include "Game.hpp"

#include "GameTime.hpp"
#include "ImageImporter.hpp"
#include "Inventory.hpp"
#include "Utils.hpp"
#include "Components/Engine.hpp"
#include "Components/GasTank.hpp"
#include "Components/Joint.hpp"
#include "Components/Tags/LayerTwoTag.hpp"
#include "Components/Tags/PlayerTag.hpp"
#include "Components/Tags/WheelTag.hpp"
#include "Constants/Constants.hpp"
#include "Entities/Ground.hpp"
#include "Entities/Wheel.hpp"
#include "Gui/GuiManager.hpp"
#include "Gui/DebugOverlay/DebugOverlay.hpp"
#include "Input/InputGatherer.hpp"
#include "SaveGame/Loader.hpp"
#include "Systems/Background/BackgroundSystem.hpp"
#include "Systems/Destroy/DestroySystem.hpp"
#include "Systems/Player/Player.hpp"
#include "Systems/Render/RenderSystem.hpp"
#include "Systems/SpriteAnimation/SpriteAnimationSystem.hpp"

namespace {
    void setupCamera(GameState &gameState) {
        auto &[offset, target, rotation, zoom] = gameState.registry.ctx().emplace<Camera2D>();
        target                                 = {.x = 0, .y = 0};
        offset                                 = {
            .x = static_cast<float>(GetRenderWidth()) / 2,
            .y = static_cast<float>(GetRenderHeight()) / 2
        };
        rotation = 0;
        zoom     = Constants::initialZoom;
    }

    b2WorldId setupContext(entt::registry &registry) {
        registry.ctx().emplace<InputGatherer>();
        registry.ctx().emplace<GameTime>();
        registry.ctx().emplace<Inventory>();

        b2WorldDef worldDef = b2DefaultWorldDef();
        worldDef.gravity    = {.x = 0, .y = 10};
        b2WorldId worldId   = b2CreateWorld(&worldDef);
        return registry.ctx().emplace<b2WorldId>(worldId);
    }

    void setupPlayer(entt::registry &registry, const b2WorldId worldId) {
        constexpr float pixelDensity = 15.0f;
        const Body      playerBody   = ImageImporter::importImage("sprites/truck_body.png",
                                                                      pixelDensity,
                                                                      Constants::playerStartingPositionPixels,
                                                                      worldId);
        const entt::entity player = registry.create();
        registry.ctx().emplace<entt::entity>(player);
        registry.emplace<Body>(player, playerBody);
        registry.emplace<PlayerTag>(player);
        registry.emplace<LayerTwoTag>(player);
        registry.emplace<GasTank>(player);
        registry.emplace<Engine>(player);

        Wheel::createWheel(registry,
                           pixelDensity,
                           {
                               .x = 20 * 16 + Constants::playerStartingPositionPixels.x,
                               .y = 32 * 16 + Constants::playerStartingPositionPixels.y
                           },
                           player,
                           {.x = 20 * 16, .y = 32 * 16});
        Wheel::createWheel(registry,
                           pixelDensity,
                           {
                               .x = 75 * 16 + Constants::playerStartingPositionPixels.x,
                               .y = 32 * 16 + Constants::playerStartingPositionPixels.y
                           },
                           player,
                           {.x = 75 * 16, .y = 32 * 16});
    }

    void setupGame(GameState &gameState) {
        entt::registry &registry = gameState.registry;

        setupCamera(gameState);
        const b2WorldId worldId = setupContext(registry);
        setupPlayer(registry, worldId);
        Ground::createGround(registry);
        BackgroundSystem::createStartingBackground(registry);
    }
}

Game::Game(GameState &gameState) : gameState(gameState) { setupGame(gameState); }

Game::~Game() {
    b2DestroyWorld(gameState.registry.ctx().get<b2WorldId>());
    gameState.registry = entt::registry{};
}

namespace {
    void slowWheels(entt::registry &registry) {
        for (const auto wheelView = registry.view<Body, Joint, WheelTag>(); const auto wheel:
             wheelView) {
            const auto joint = wheelView.get<Joint>(wheel).id;
            b2WheelJoint_EnableMotor(joint, false);
        }
    }

    void updateTime(GameState &gameState) {
        auto &[frameTime, gameTime, formattedGameTime] = gameState.registry.ctx().get<GameTime>();

        frameTime = GetFrameTime();
        gameTime  += std::chrono::duration<float>(frameTime);

        const double currentTimeCount = gameTime.count();

        const auto gameTimeSeconds = static_cast<int>(currentTimeCount);

        int years   = gameTimeSeconds / (365 * 24 * 3600);
        int days    = gameTimeSeconds % (365 * 24 * 3600) / (24 * 3600);
        int hours   = gameTimeSeconds % (24 * 3600) / 3600;
        int minutes = gameTimeSeconds % 3600 / 60;
        int seconds = gameTimeSeconds % 60;

        formattedGameTime = std::format("Year: {:04} Day: {:03} Time: {:02}:{:02}:{:02}",
                                        years,
                                        days,
                                        hours,
                                        minutes,
                                        seconds);
    }

    void updateCameraTarget(GameState &gameState) {
        const entt::entity player         = gameState.registry.ctx().get<entt::entity>();
        const Vector2      playerPosition =
                Vector2Scale(Utils::b2Vec2ToVector2(b2Body_GetPosition(gameState.registry.get<
                                                        Body>(player).bodyId)),
                             Constants::pixelsPerMeter);
        gameState.registry.ctx().get<Camera2D>().target = {
            .x = playerPosition.x + 700,
            .y = playerPosition.y + 100
        };
    }

    void giveUnits(GameState &gameState) {
        const float playerDistanceMeters = Player::getDistanceMeters(gameState.registry);
        if (playerDistanceMeters > gameState.runFurthestDistance) {
            gameState.saveGame.units += std::max(0.f,
                                                 playerDistanceMeters - gameState.runFurthestDistance);
            gameState.runFurthestDistance = playerDistanceMeters;
        }
    }

    void update(GameState &gameState) {
        auto &registry = gameState.registry;

        registry.ctx().get<InputGatherer>().checkKeys(gameState);

        if (gameState.menuStack.empty()) {
            updateTime(gameState);

            b2World_Step(registry.ctx().get<b2WorldId>(),
                         registry.ctx().get<GameTime>().frameTime,
                         4);

            giveUnits(gameState);
            slowWheels(registry);
            Player::checkGameOver(gameState);
            SpriteAnimationSystem::update(registry);
            DestroySystem::destroy(registry);
            InputGatherer::checkMouseWheel(gameState);
            updateCameraTarget(gameState);
            BackgroundSystem::update(registry);
        }
    }

    void draw(GameState &gameState) {
        auto &      registry = gameState.registry;
        const auto &camera   = registry.ctx().get<Camera2D>();

        BeginMode2D(camera);
        ClearBackground(BLACK);
        RenderSystem::draw(registry);
        EndMode2D();

        rlImGuiBegin();
        GuiManager::draw(gameState);
        if (gameState.drawDebugOverlay) {
            DebugOverlay::draw(registry, camera, registry.ctx().get<GameTime>().frameTime);
        }
        rlImGuiEnd();
    }
}

auto Game::run() const -> GameStatus {
    while (gameState.status == GameStatus::Playing && !WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(BLACK);
        update(gameState);
        draw(gameState);
        EndDrawing();
    }
    gameState.runFurthestDistance = 0;
    Loader::save(gameState.saveGame, gameState.menuData);
    return gameState.status;
}
