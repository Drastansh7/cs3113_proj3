#ifndef ENTITY_H
#define ENTITY_H

#include "cs3113.h"
#include <string>

enum PlatformType { NOT_PLATFORM = -1, WIN_PLATFORM = 0, LOSE_PLATFORM = 1 };

class Entity
{
public:
    Entity();
    ~Entity();

    void setPosition(Vector2 position);
    void setScale(Vector2 scale);
    void setTexture(const char *filepath);
    void setColliderDimensions(Vector2 dimensions);
    void setAcceleration(Vector2 acceleration);
    void setThrustAcceleration(float value);
    void setPlatformType(PlatformType type);
    void setMovement(Vector2 movement);

    Vector2 getPosition() const;
    Vector2 getScale() const;
    Vector2 getMovement() const;
    Vector2 getAcceleration() const;
    PlatformType getPlatformType() const;

    void thrustLeft();
    void thrustRight();
    void resetThrust();

    void update(float deltaTime, Entity *platforms, int platformCount,
                bool *landedOnWin, bool *touchedLose);
    void update(float deltaTime);

    void render();

private:
    Vector2 m_position;
    Vector2 m_scale;
    Vector2 m_movement;
    Vector2 m_acceleration;
    Vector2 m_colliderDimensions;
    PlatformType m_platformType;

    Texture2D m_texture;
    bool m_textureLoaded;

    float m_thrustAcceleration;
    float m_horizontalFriction;

    bool isColliding(const Entity *other) const;
    bool isCollidingBottom(const Entity *other) const;
};

#endif // ENTITY_H
