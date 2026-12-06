#include "Player.hpp"

#include "../../GameTime.hpp"
#include "../../Components/Body.hpp"
#include "../../Components/Engine.hpp"
#include "../../Components/GasTank.hpp"
#include "../../Components/Joint.hpp"
#include "../../Components/Relationship.hpp"
#include "../../Components/StartingPosition.hpp"
#include "../../Components/Tags/WheelTag.hpp"
#include "../../Constants/Constants.hpp"
#include "../../GameState/GameState.hpp"
#include "../../Gui/Menu/GameOver.hpp"
#include "../../SaveGame/Loader.hpp"

namespace Player {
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
                const b2JointId jointId = registry.get<Joint>(wheel).id;
                b2WheelJoint_EnableMotor(jointId, true);
                b2WheelJoint_SetMotorSpeed(jointId, 50);
            }
        }
    }

    void handleBrake(entt::registry &registry) {
        const entt::entity player = registry.ctx().get<entt::entity>();
        for (const auto wheelsView = registry.view<Body, Joint, Relationship, WheelTag>(); const
             auto       wheel: wheelsView) {
            if (registry.get<Relationship>(wheel).parent == player) {
                const b2JointId jointId = registry.get<Joint>(wheel).id;
                b2WheelJoint_EnableMotor(jointId, true);
                b2WheelJoint_SetMotorSpeed(jointId, 0);
            }
        }
    }

    float getDistanceMeters(const entt::registry &registry) {
        const Body&   playerBody           = registry.get<Body>(registry.ctx().get<entt::entity>());
        const b2Vec2 playerPositionMeters = b2Body_GetPosition(playerBody.bodyId);
        return playerPositionMeters.x - Constants::playerStartingPositionPixels.x /
               Constants::pixelsPerMeter;
    }

    void checkGameOver(GameState &gameState) {
        entt::registry &registry = gameState.registry;

        const entt::entity player = registry.ctx().get<entt::entity>();

        const GasTank &gasTank  = registry.get<GasTank>(player);
        const Body &   body     = registry.get<Body>(player);
        const b2Vec2   velocity = b2Body_GetLinearVelocity(body.bodyId);

        if (gasTank.fillPercent <= 0 && velocity == b2Vec2_zero) {
            gameState.menuStack.push(std::make_unique<GameOver>());

            const float distance = getDistanceMeters(registry);
            if (distance > gameState.saveGame.highScore) {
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
            .x = Constants::playerStartingPositionPixels.x / Constants::pixelsPerMeter,
            .y = Constants::playerStartingPositionPixels.y / Constants::pixelsPerMeter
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

        gameState.runFurthestDistance = 0;
    }
}
