#include "PhysicsLayer.hpp"
#include <Core/VarTypes/Base.hpp>
#include <Core/Logger.hpp>
#include <Core/Time.hpp>
#include <Scene/SceneLayer.hpp>
#include <algorithm>

#include <bullet/BulletSoftBody/btSoftBodyRigidBodyCollisionConfiguration.h>
#include <bullet/BulletSoftBody/btSoftRigidDynamicsWorld.h>
#include <bullet/BulletCollision/NarrowPhaseCollision/btRaycastCallback.h>

using namespace VSGE;

PhysicsLayer* PhysicsLayer::_this = nullptr;

PhysicsLayer::PhysicsLayer() {
    _this = this;

    Logger::Log() << "Physics initialized\n";
}

PhysicsLayer::~PhysicsLayer() {
    for (auto& world : _worlds) {
        SAFE_RELEASE(world);
    }
    _worlds.clear();
}

void PhysicsLayer::OnAttach() {

}
void PhysicsLayer::OnUpdate() {
    float delta_time = TimePerf::Get()->GetDeltaTime();
    for (auto& world : _worlds) {
        world->StepSimulation(delta_time);
    }
    //uint32 pre = TimePerf::Get()->GetTicks();
    //uint32 diff = TimePerf::Get()->GetTicks() - pre;
    //Logger::Log() << "DIFF " << diff;
}
void PhysicsLayer::OnDetach() {

}

void PhysicsLayer::AddWorld(PhysicsWorld* world) {
    _worlds.push_back(world);
}

void PhysicsLayer::RemoveWorld(PhysicsWorld* world) {
    auto it = std::remove(_worlds.begin(), _worlds.end(), world);
    _worlds.erase(it, _worlds.end());
}