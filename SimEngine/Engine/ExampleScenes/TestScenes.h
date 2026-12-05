#pragma once

#include "Core/Properties/ClassProperty.h"
#include "Scene/DefaultScene.h"

class GravityComponent;
class Entity;
class MeshComponent;
class SimpleGravityComponent;
class PhysicsSpringComponent;
class CompoundRigidBody;

#define SCENE_NAME inline const std::string

namespace SceneNames
{
    SCENE_NAME RigidBodyTest = "Rigid Body Test";
    SCENE_NAME GravityAndPlanets = "Gravity And Planets";
    SCENE_NAME SpringPendulum = "Spring Pendulum";
    SCENE_NAME CoupledSprings = "Coupled Springs";
    SCENE_NAME RigidBodyTShape = "Rigid Body T Shape";
    SCENE_NAME PlanetAndMoon = "Planet And Moon";
    SCENE_NAME BeadOnPivotingWire = "Bead On a Pivoting Wire";
}

class RigidBodyTestScene : public DefaultScene
{
public:
    RigidBodyTestScene(const std::string& name = SceneNames::RigidBodyTest);
};

class GravityAndPlanetsScene : public DefaultScene
{
public:
    GravityAndPlanetsScene(const std::string& name = SceneNames::GravityAndPlanets);
};

class SpringPendulumScene : public DefaultScene
{
public:
    SpringPendulumScene(const std::string& name = SceneNames::SpringPendulum);
};

class CoupledSpringsScene : public DefaultScene
{
public:
    CoupledSpringsScene(const std::string& name = SceneNames::CoupledSprings);
};

class RigidBodyTShapeScene : public DefaultScene
{
public:
    RigidBodyTShapeScene(const std::string& name = SceneNames::RigidBodyTShape);
};

class PlanetAndMoonScene : public DefaultScene
{
public:
    PlanetAndMoonScene(const std::string& name = SceneNames::PlanetAndMoon);
    
    void DrawUI() override;
    
private:
    GravityComponent* moonGravComp;
    Entity* bigPlanet;
    Entity* moon;
    float r0;
    float r1;
};

class BeadOnPivotingWireScene : public DefaultScene
{
public:
    BeadOnPivotingWireScene(const std::string& name = SceneNames::BeadOnPivotingWire);
    
    void DrawUI() override;
    
    PROPERTY(FunctionProperty, startSimulation)
    
    PROPERTY(FloatProperty, wireLength, 7.0f, 1.0f, 20.0f, "%.3f m")
    PROPERTY(FloatProperty, bendPosition, 4.0f, 1.2f, 20.0f, "%.3f m")
    PROPERTY(FloatProperty, angularVelocity, 2.0f, 0.1f, 20.0f, "%.3f rad/s")
    PROPERTY(FloatProperty, gravity, -9.81f, -20.f, 20.0f, "%.3f m/s²")
    
protected:
    void PhysicsTick() override;
    
private:
    void StartSimulation();
    
    void OnWireLenghtChanged(float newWireLenght);
    void OnBendPositionChanged(float newBendPosition);
    
    Entity* wireObj;
    Entity* bendObj;
    
    static constexpr glm::vec3 axis = glm::vec3(0.0f, 0.0f, 1.0f);
    
    glm::quat deltaQuat;
    
    glm::vec3 bendVelocity{0.0f};
    
    float s = 0.0f;
    float sDot = 0.0f;
    float sDotDot = 0.0f;
    float totalTime = 0.0f;
};



