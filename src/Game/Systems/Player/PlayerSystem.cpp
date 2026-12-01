#include "PlayerSystem.hpp"

#include "../../GameState/GameState.hpp"
#include "../../GameTime.hpp"
#include "../../Components/Body.hpp"
#include "../../Components/Engine.hpp"
#include "../../Components/GasTank.hpp"
#include "../../Components/Joint.hpp"
#include "../../Components/Relationship.hpp"
#include "../../Components/StartingPosition.hpp"
#include "../../Components/Tags/WheelTag.hpp"
#include "../../Constants/Constants.hpp"
#include "../../Gui/Menu/GameOver.hpp"
#include "../../Gui/Menu/PauseMenu/PauseMenu.hpp"
#include "../../SaveGame/Loader.hpp"

namespace PlayerSystem {
    void handleThrottle(entt::registry &registry) {
        const entt::entity player = registry.ctx().get<entt::entity>();

        GasTank &gasTank = registry.get<GasTank>(player);
        if (gasTank.fillPercent == 0) { return; }

        const Engine engine = registry.get<Engine>(player);
        gasTank.fillPercent -= engine.burnRate * registry.ctx().get<GameTime>().frameTime;
        if (gasTank.fillPercent < 0) { gasTank.fillPercent = 0; }

        for (const auto wheelsView = registry.view<Body, Joint, Relationship, WheelTag>(); const
             auto       wheel: wheelsView) {
            if (registry.get<Relationship>(wheel).parent == player) {
                b2WheelJoint_SetMotorSpeed(registry.get<Joint>(wheel).id, 50);
            }
        }
    }

    void handleBrake(entt::registry &registry) {}

    void checkGameOver(GameState &gameState) {
        const entt::registry &registry = gameState.registry;

        const entt::entity player = registry.ctx().get<entt::entity>();

        const GasTank &gasTank  = registry.get<GasTank>(player);
        const Body &   body     = registry.get<Body>(player);
        const b2Vec2   velocity = b2Body_GetLinearVelocity(body.bodyId);

        if (gasTank.fillPercent <= 0 && velocity == b2Vec2_zero) {
            gameState.menuStack.push(std::make_unique<GameOver>());

            const Body   playerBody     = registry.get<Body>(registry.ctx().get<entt::entity>());
            const b2Vec2 playerPosition = b2Body_GetPosition(playerBody.bodyId);
            const float  distance       = playerPosition.x - Constants::playerStartingPosition.x;

            const int highScore = gameState.saveGame.highScore;

            if (distance > highScore) {
                gameState.saveGame.highScore = distance;
                Loader::save(gameState.saveGame, gameState.menuData);
            }
        }
    }

    void restart(GameState &gameState) {
        entt::registry &   registry = gameState.registry;
        const entt::entity player   = registry.ctx().get<entt::entity>();
        const b2BodyId     bodyId   = registry.get<Body>(player).bodyId;

        constexpr b2Vec2 test = {
            .x = Constants::playerStartingPosition.x / Constants::pixelsPerMeter,
            .y = Constants::playerStartingPosition.y / Constants::pixelsPerMeter
        };

        b2Body_SetTransform(bodyId, test, b2Rot_identity);
        b2Body_SetAwake(bodyId, true);
        registry.get<GasTank>(player).fillPercent = 1;

        for (const auto wheel: registry.view<WheelTag>()) {
            const b2BodyId wheelBodyId = registry.get<Body>(wheel).bodyId;

            b2Vec2 startingPosition = registry.get<StartingPosition>(wheel).value;
            startingPosition.x      = startingPosition.x / Constants::pixelsPerMeter;
            startingPosition.y      = startingPosition.y / Constants::pixelsPerMeter;

            b2Body_SetTransform(wheelBodyId, startingPosition, b2Rot_identity);
        }
    }
}
