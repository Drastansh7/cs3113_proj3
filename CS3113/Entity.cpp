#include "Entity.h"
#include <cmath>

Entity::Entity()
    : m_position{ 0.0f, 0.0f },
      m_scale{ 50.0f, 50.0f },
      m_movement{ 0.0f, 0.0f },
      m_acceleration{ 0.0f, 0.0f },
      m_colliderDimensions{ 50.0f, 50.0f },
      m_platformType(NOT_PLATFORM),
      m_textureLoaded(false),
      m_thrustAcceleration(200.0f),
      m_horizontalFriction(2.0f)
{
}

Entity::~Entity()
{
    if (m_textureLoaded)
        UnloadTexture(m_texture);
}

void Entity::setPosition(Vector2 position)
{
    m_position = position;
}

void Entity::setScale(Vector2 scale)
{
    m_scale = scale;
}

void Entity::setTexture(const char *filepath)
{
    if (m_textureLoaded)
        UnloadTexture(m_texture);
    m_texture = LoadTexture(filepath);
    m_textureLoaded = true;
}

void Entity::setColliderDimensions(Vector2 dimensions)
{
    m_colliderDimensions = dimensions;
}

void Entity::setAcceleration(Vector2 acceleration)
{
    m_acceleration = acceleration;
}

void Entity::setThrustAcceleration(float value)
{
    m_thrustAcceleration = value;
}

void Entity::setPlatformType(PlatformType type)
{
    m_platformType = type;
}

void Entity::setMovement(Vector2 movement)
{
    m_movement = movement;
}

Vector2 Entity::getPosition() const
{
    return m_position;
}

Vector2 Entity::getScale() const
{
    return m_scale;
}

Vector2 Entity::getMovement() const
{
    return m_movement;
}

Vector2 Entity::getAcceleration() const
{
    return m_acceleration;
}

PlatformType Entity::getPlatformType() const
{
    return m_platformType;
}

void Entity::thrustLeft()
{
    m_acceleration.x = -m_thrustAcceleration;
}

void Entity::thrustRight()
{
    m_acceleration.x = m_thrustAcceleration;
}

void Entity::resetThrust()
{
    m_acceleration.x = 0.0f;
}

// aabb overlap check from lecture
bool Entity::isColliding(const Entity *other) const
{
    float xDist = fabs(m_position.x - other->m_position.x)
                  - ((m_colliderDimensions.x + other->m_colliderDimensions.x) / 2.0f);
    float yDist = fabs(m_position.y - other->m_position.y)
                  - ((m_colliderDimensions.y + other->m_colliderDimensions.y) / 2.0f);
    return (xDist < 0.0f && yDist < 0.0f);
}

bool Entity::isCollidingBottom(const Entity *other) const
{
    if (!isColliding(other)) return false;
    return m_position.y < other->m_position.y;
}

void Entity::update(float deltaTime)
{
    if (m_platformType != NOT_PLATFORM)
    {
        m_position.x += m_movement.x * deltaTime;
        m_position.y += m_movement.y * deltaTime;
    }
}

void Entity::update(float deltaTime, Entity *platforms, int platformCount,
                    bool *landedOnWin, bool *touchedLose)
{
    if (m_platformType != NOT_PLATFORM)
    {
        m_position.x += m_movement.x * deltaTime;
        m_position.y += m_movement.y * deltaTime;
        return;
    }

    m_movement.x += m_acceleration.x * deltaTime;
    m_movement.y += m_acceleration.y * deltaTime;

    // slow down when not thrusting (so it doesnt slide forever)
    if (m_acceleration.x == 0.0f)
    {
        float friction = 1.0f - m_horizontalFriction * deltaTime;
        if (friction < 0.0f) friction = 0.0f;
        m_movement.x *= friction;
    }

    m_position.x += m_movement.x * deltaTime;
    m_position.y += m_movement.y * deltaTime;

    for (int i = 0; i < platformCount; i++)
    {
        Entity *p = &platforms[i];
        if (p->m_platformType == NOT_PLATFORM) continue;
        if (!isColliding(p)) continue;

        if (p->m_platformType == LOSE_PLATFORM)
        {
            *touchedLose = true;
            return;
        }

        if (p->m_platformType == WIN_PLATFORM && isCollidingBottom(p))
        {
            // landed on top of win platform
            *landedOnWin = true;
            m_movement.y = 0.0f;
            m_position.y = p->m_position.y
                           - (p->m_colliderDimensions.y + m_colliderDimensions.y) / 2.0f;
            return;
        }
    }
}

void Entity::render()
{
    if (!m_textureLoaded)
    {
        DrawRectangle(
            (int)(m_position.x - m_scale.x / 2.0f),
            (int)(m_position.y - m_scale.y / 2.0f),
            (int)m_scale.x, (int)m_scale.y,
            (m_platformType == LOSE_PLATFORM) ? RED :
            (m_platformType == WIN_PLATFORM) ? GREEN : GRAY
        );
        return;
    }

    Rectangle textureArea = {
        0.0f, 0.0f,
        static_cast<float>(m_texture.width),
        static_cast<float>(m_texture.height)
    };

    Rectangle destinationArea = {
        m_position.x, m_position.y,
        m_scale.x, m_scale.y
    };

    Vector2 originOffset = { m_scale.x / 2.0f, m_scale.y / 2.0f };

    DrawTexturePro(m_texture, textureArea, destinationArea,
                   originOffset, 0.0f, WHITE);
}
