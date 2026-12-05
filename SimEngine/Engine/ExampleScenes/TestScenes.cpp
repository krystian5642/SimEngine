#include "TestScenes.h"

#include "Components/CameraComponent.h"
#include "Core/App.h"
#include "Core/UICommon/UICommon.h"
#include "Managers/MaterialManager.h"
#include "Managers/MeshManager.h"
#include "Physics/PhysicsSystem.h"
#include "Physics/Gravity/Components/GravityComponent.h"
#include "Physics/Gravity/Systems/GravitySystem.h"
#include "Physics/Gravity/Systems/SimpleGravitySystem.h"
#include "Physics/RigidBody/Entities/CompoundRigidBody.h"
#include "Scene/Objects/Entities/MeshEntity.h"
#include "Physics/RigidBody/Components/ShapeComponents.h"
#include "Physics/Spring/Entities/CoupledSprings.h"
#include "Physics/Spring/Entities/SpringPendulum.h"
#include "Rendering/Core/Material.h"
#include "Scene/Objects/Lighting/DirectionalLightObject.h"

RigidBodyTestScene::RigidBodyTestScene(const std::string& name)
    : DefaultScene(name)
{
    auto gravSys = AddObject<SimpleGravitySystem>("Simple Gravity System");
    gravSys->enableGravity = false;
    
    auto rigidBody = AddObject<CompoundRigidBody>("Rigid Body");
    auto shape = rigidBody->AddComponent<CapsuleComponent>("Shape Component");
    shape->material->data.color.w = 0.6f;
    
    camera->SetPosition({-1.5f, 4.7f, 8.7f});
    camera->SetRotation(-27.0f, 14.0f);
    
    auto plane = AddObject<MeshEntity>();
    
    plane->meshComponent->mesh = MeshManager::Get().GetAssetByName("plane");
    plane->meshComponent->material = MaterialManager::Get().GetAssetByName("chrome");
    
    plane->SetScale({7.0f, 1.0f, 7.0f});
    plane->Move({0.0f, -2.0f, 0.0f});
}

GravityAndPlanetsScene::GravityAndPlanetsScene(const std::string& name)
    : DefaultScene(name)
{
    App::Get().renderer.clearColor = {0.70f, 0.85f, 0.95f};
    
    physicsDeltaTime = 1.0f / 120.0f;
    
    camera->SetPosition({-35.0f, 25.0f, 40.0f});
    camera->SetRotation(-24.0f, 40.0f);
    
    AddObject<GravitySystem>("Gravity System");
    
    auto bigPlanet = AddObject<Entity>("Big Planet");
    bigPlanet->openUIByDefault = true;
    
    auto grav = bigPlanet->AddComponent<GravityComponent>();
    
    auto sphere = bigPlanet->AddComponent<SphereComponent>("Planet");
    sphere->openUIByDefault = true;
    sphere->radius = 3.0f;
    
    sphere->mass.maxValue = 10000000.0f;
    sphere->mass = 100000.0f;
    /*grav->canBeAttracted = false;
    grav->canMove = false;*/
    grav->canRotate = false;
    
    for (int i = 0; i < 350; i++)
    {
        auto moon = AddObject<Entity>();
        moon->drawUI = false;
        sphere = moon->AddComponent<SphereComponent>();
        sphere->mass.maxValue = 1.0f;
        sphere->mass = 1.3f;
        
        grav = moon->AddComponent<GravityComponent>();
        //grav->canAttract = false;
        grav->canRotate = false;
        
        moon->SetPosition({100.0f, 1.0f, -10.0f + 0.3f * i});
        moon->SetScale(MathUtils::RandomScalarVec3(0.4f, 1.0f));
        
        grav->SetLinearVelocity({0.0f, 1.05f,-30.0f});
    }
}

SpringPendulumScene::SpringPendulumScene(const std::string& name)
    : DefaultScene(name)
{
    physicsDeltaTime = 1.0f / 120.0f;
    
    light->SetDirection({0.4f, 2.0f, -1.1f});
    
    camera->SetPosition({-2.3f, -1.6f, 21.f});
    camera->SetRotation(0.0f, 4.0f);
    
    AddObject<SimpleGravitySystem>("Simple Gravity System");
    AddObject<SpringPendulum>();
}

CoupledSpringsScene::CoupledSpringsScene(const std::string& name)
    : DefaultScene(name)
{
    physicsDeltaTime = 1.0f / 120.0f;
    
    light->SetDirection({0.4f, 2.0f, -1.1f});
    
    camera->SetPosition({-9.0f, -10.0f, 60.f});
    camera->SetRotation(-0.5f, 4.0f);
    
    AddObject<SimpleGravitySystem>("Simple Gravity System");
    AddObject<CoupledSprings>("Coupled Springs");
}

RigidBodyTShapeScene::RigidBodyTShapeScene(const std::string& name)
    : DefaultScene(name)
{
    physicsDeltaTime = 1.0f / 1000.0f;
    
    camera->SetPosition({0.0f, 5.0f, 13.0f});
    camera->SetRotation(-20.0f, 1.0f);
    
    auto gravSys = AddObject<SimpleGravitySystem>("Simple Gravity System");
    gravSys->enableGravity = false;
    
    auto rigidBody = AddObject<CompoundRigidBody>("Compound Rigid Body");
    auto box1 = rigidBody->AddComponent<BoxComponent>("Box 1");
    auto box2 = rigidBody->AddComponent<BoxComponent>("Box 2");
    
    box1->material->data.color.a = box2->material->data.color.a = 0.8f;
    
    rigidBody->angularVelocityToSet = glm::vec3{8.0f, 0.001f, 0.001f};
    
    glm::vec3 centerOfMass1 = {0.0f, 0.0f, 0.0f};
    glm::vec3 centerOfMass2 = {2.0f, 0.0f, 0.0f};
    
    glm::vec3 size1 = glm::vec3(1.0f, 1.0f, 4.0f);
    glm::vec3 size2 = glm::vec3(4.0f, 0.3f, 0.3f);
    
    box1->SetPosition(centerOfMass1);
    box1->size = size1;
    box1->mass = 10.0f;
    
    box2->SetPosition(centerOfMass2);
    box2->size = size2;
    
    auto plane = AddObject<MeshEntity>();
    
    plane->meshComponent->mesh = MeshManager::Get().GetAssetByName("plane");
    plane->meshComponent->material = MaterialManager::Get().GetAssetByName("chrome");
    
    plane->SetScale({7.0f, 1.0f, 7.0f});
    plane->Move({0.0f, -2.0f, 0.0f});
}

PlanetAndMoonScene::PlanetAndMoonScene(const std::string& name)
    : DefaultScene(name)
{
    App::Get().renderer.clearColor = {0.25f, 0.08f, 0.19f};
    App::Get().isPaused = true;
    
    physicsDeltaTime = 1.0f / 1000.0f;
    
    camera->SetPosition({-35.0f, 25.0f, 40.0f});
    camera->SetRotation(-24.0f, 40.0f);
    
    AddObject<GravitySystem>("Gravity System");
    
    bigPlanet = AddObject<Entity>("Big Planet");
    bigPlanet->openUIByDefault = true;
    
    moonGravComp = bigPlanet->AddComponent<GravityComponent>();
    
    auto moonSphere = bigPlanet->AddComponent<SphereComponent>("Moon");
    moonSphere->openUIByDefault = true;
    moonSphere->radius = 2.0f;
    
    moonSphere->mass.maxValue = 4000.0f;
    moonSphere->mass = 1000.0f;
    moonGravComp->canBeAttracted = false;
    moonGravComp->canMove = false;
    moonGravComp->canRotate = false;
    
    moon = AddObject<Entity>();
    moon->drawUI = false;
    moonSphere = moon->AddComponent<SphereComponent>();
    moonSphere->mass.maxValue = 1.0f;
    moonSphere->mass = 1.3f;
    moonSphere->radius = 1.0f;
    moonSphere->material = MaterialManager::Get().GetAssetByName("chrome");
        
    moonGravComp = moon->AddComponent<GravityComponent>();
    moonGravComp->canAttract = false;
    moonGravComp->canRotate = false;
        
    moon->SetPosition({30.0f, 1.0f, 3.0f});
    moonGravComp->SetLinearVelocity({0.0f, 1.05f,-5.0f});
    
    auto line = moon->AddComponent<LineComponent>();
    line->followParent = true;
    line->GetLine()->thickness = 4.0f;
    
    r0 = glm::length(moon->GetPosition() - bigPlanet->GetPosition());
}

void PlanetAndMoonScene::DrawUI()
{
    DefaultScene::DrawUI();
    
    UICommon::DrawFloatReadOnly("Moon Velocity", glm::length(moonGravComp->GetLinearVelocity()), "%.3f m/s");
    UICommon::DrawFloatReadOnly("R0", r0, "%.3f m");
    
    r1 = glm::length(moon->GetPosition() - bigPlanet->GetPosition());
    UICommon::DrawFloatReadOnly("R1", r1, "%.3f m");
}

BeadOnPivotingWireScene::BeadOnPivotingWireScene(const std::string& name)
    : DefaultScene(name)
{
    App::Get().isPaused = true;
    
    physicsDeltaTime = 1.0f / 1000.0f;
    
    camera->SetPosition({1.1f, 5.7f, 22.0f});
    camera->SetRotation(-16.0f, -3.0f);
    
    startSimulation.Set([this]()
    {
        StartSimulation();
    });
    
    wireObj = AddObject<Entity>();
    auto wireBody = wireObj->AddComponent<MeshComponent>();
    wireBody->material = MaterialManager::Get().GetAssetByName("emerald");
    wireBody->mesh = MeshManager::Get().GetAssetByName("arrow_cylinder");
    
    wireObj->SetScale({wireLength.Get(), 2.0f, 2.0f});
    wireLength.SetOnChangedEvent(this, &BeadOnPivotingWireScene::OnWireLenghtChanged);
        
    wireObj->SetRotationMode(RotationMode::Quaternion);
    
    bendObj = AddObject<Entity>();
    auto bendBody = bendObj->AddComponent<MeshComponent>();
    bendBody->material = MaterialManager::Get().GetAssetByName("pearl");
    bendBody->mesh = MeshManager::Get().GetAssetByName("sphere");
    bendBody->SetScale(glm::vec3{0.4f});
    
    bendObj->SetPosition({bendPosition.Get(), 0.0f, 0.0f});
    bendPosition.SetOnChangedEvent(this, &BeadOnPivotingWireScene::OnBendPositionChanged);
    
    auto plane = AddObject<MeshEntity>();
    
    plane->meshComponent->mesh = MeshManager::Get().GetAssetByName("plane");
    plane->meshComponent->material = MaterialManager::Get().GetAssetByName("chrome");
    
    plane->SetScale({7.0f, 1.0f, 7.0f});
    plane->Move({0.0f, -7.0f, 0.0f});
}

void BeadOnPivotingWireScene::PhysicsTick()
{
    DefaultScene::PhysicsTick();
    
    wireObj->Rotate(deltaQuat);
    
    if (s > wireLength || s < 0.0f)
    {
        bendVelocity += glm::vec3{0.0f, gravity.Get(), 0.0f} * physicsDeltaTime;
        const glm::vec3 deltaMove = bendVelocity * physicsDeltaTime;
        bendObj->Move(deltaMove);
    }
    else
    {
        totalTime = std::fmod(totalTime + physicsDeltaTime, glm::two_pi<float>());
    
        sDotDot = s * angularVelocity * angularVelocity + gravity * glm::sin(angularVelocity * totalTime);
        sDot += sDotDot * physicsDeltaTime;
        s += sDot * physicsDeltaTime;
    
        const float xVel = sDot * glm::cos(angularVelocity * totalTime) - s * angularVelocity * glm::sin(angularVelocity * totalTime);
        const float yVel = sDot * glm::sin(angularVelocity * totalTime) + s * angularVelocity * glm::cos(angularVelocity * totalTime);
    
        bendVelocity = {xVel, yVel, 0.0f};
    
        const float x = s * std::cos(angularVelocity * totalTime);
        const float y = s * std::sin(angularVelocity * totalTime);
     
        bendObj->SetPosition({x, y, 0.0f});
    }
}

void BeadOnPivotingWireScene::StartSimulation()
{
    deltaQuat = glm::angleAxis(angularVelocity * physicsDeltaTime, axis);
    s = bendPosition.Get();
    
    for (const auto& property : properties)
    {
        property->readOnly = true;
    }
    
    App::Get().isPaused = false;
}

void BeadOnPivotingWireScene::OnWireLenghtChanged(float newWireLenght)
{
    wireObj->SetScale({newWireLenght, 2.0f, 2.0f});
}

void BeadOnPivotingWireScene::OnBendPositionChanged(float newBendPosition)
{
    bendObj->SetPosition({newBendPosition, 0.0f, 0.0f});
}

void BeadOnPivotingWireScene::DrawUI()
{
    DefaultScene::DrawUI();
}







