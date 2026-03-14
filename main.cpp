/**
* Author: Drastansh Nadola
* Assignment: Lunar Lander
* Date due: 03/14/2026
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/

#include "CS3113/Entity.h"
#include <cmath>

constexpr int SCREEN_WIDTH  = 1000,
              SCREEN_HEIGHT = 600,
              FPS           = 120;

constexpr char BG_COLOUR[]    = "#1a1a2e";
constexpr Vector2 ORIGIN      = { SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };

constexpr float gravity = 120.0f;
constexpr float FIXED_TIMESTEP = 1.0f / 60.0f;
constexpr float thrustPower   = 180.0f;
constexpr float fuelDrain     = 15.0f;
constexpr float MAX_FUEL      = 100.0f;

constexpr float LANDER_SIZE  = 40.0f;
constexpr float PLATFORM_W    = 120.0f,
                PLATFORM_H    = 24.0f;
constexpr float MOVING_SPEED  = 80.0f;

AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f,
      gFuel            = MAX_FUEL;

bool gGameOver = false;
bool won       = false;  // true = landed safely

Entity *gLander    = nullptr;
Entity *gPlatforms = nullptr;
int gPlatformCount = 0;
void initialise();
void processInput();
void update();
void render();
void shutdown();

void initialise()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Lunar Lander");

    gLander = new Entity();
    gLander->setPosition({ ORIGIN.x, 80.0f });
    gLander->setScale({ LANDER_SIZE, LANDER_SIZE });
    gLander->setColliderDimensions({ LANDER_SIZE * 0.7f, LANDER_SIZE * 0.7f });
    gLander->setAcceleration({ 0.0f, gravity });
    gLander->setThrustAcceleration(thrustPower);

    gPlatformCount = 5;
    gPlatforms = new Entity[gPlatformCount];

    // layout: 3 platforms on bottom row + 1 moving + floor hazard
    float leftMostX = ORIGIN.x - (3 * PLATFORM_W) / 2.0f - 20.0f;

    gPlatforms[0].setScale({ PLATFORM_W, PLATFORM_H });
    gPlatforms[0].setColliderDimensions({ PLATFORM_W, PLATFORM_H });
    gPlatforms[0].setPosition({ leftMostX, SCREEN_HEIGHT - 80.0f });
    gPlatforms[0].setPlatformType(WIN_PLATFORM);

    gPlatforms[1].setScale({ PLATFORM_W, PLATFORM_H });
    gPlatforms[1].setColliderDimensions({ PLATFORM_W, PLATFORM_H });
    gPlatforms[1].setPosition({ leftMostX + PLATFORM_W + 60.0f, SCREEN_HEIGHT - 80.0f });
    gPlatforms[1].setPlatformType(LOSE_PLATFORM);

    // hazard 2
    gPlatforms[2].setScale({ PLATFORM_W, PLATFORM_H });
    gPlatforms[2].setColliderDimensions({ PLATFORM_W, PLATFORM_H });
    gPlatforms[2].setPosition({ leftMostX + 2.0f * PLATFORM_W + 120.0f, SCREEN_HEIGHT - 80.0f });
    gPlatforms[2].setPlatformType(LOSE_PLATFORM);

    gPlatforms[3].setScale({ PLATFORM_W, PLATFORM_H });
    gPlatforms[3].setColliderDimensions({ PLATFORM_W, PLATFORM_H });
    gPlatforms[3].setPosition({ ORIGIN.x, SCREEN_HEIGHT - 200.0f });
    gPlatforms[3].setPlatformType(WIN_PLATFORM);
    gPlatforms[3].setMovement({ MOVING_SPEED, 0.0f });

    gPlatforms[4].setScale({ (float)SCREEN_WIDTH + 100.0f, 40.0f });
    gPlatforms[4].setColliderDimensions({ (float)SCREEN_WIDTH + 100.0f, 40.0f });
    gPlatforms[4].setPosition({ ORIGIN.x, SCREEN_HEIGHT + 20.0f });
    gPlatforms[4].setPlatformType(LOSE_PLATFORM);

    SetTargetFPS(FPS);
}

void processInput()
{
    if (IsKeyPressed(KEY_Q) || WindowShouldClose())
    {
        gAppStatus = TERMINATED;
        return;
    }

    if (gGameOver) return;

    gLander->resetThrust();

    if (gFuel > 0.0f)
    {
        if (IsKeyDown(KEY_A)) gLander->thrustLeft();
        else if (IsKeyDown(KEY_D)) gLander->thrustRight();
    }
}

void update()
{
    float ticks     = (float)GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks = ticks;

    deltaTime += gTimeAccumulator;

    // fixed timestep so physics is consistent
    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        if (gFuel <= 0.0f)
            gLander->resetThrust();
        else if (gLander->getAcceleration().x != 0.0f)
        {
            gFuel -= fuelDrain * FIXED_TIMESTEP;
            if (gFuel < 0.0f) gFuel = 0.0f;
        }

        bool landedOnWin = false;
        bool touchedLose = false;

        gLander->update(FIXED_TIMESTEP, gPlatforms, gPlatformCount,
                        &landedOnWin, &touchedLose);

        if (landedOnWin)
        {
            gGameOver = true;
            won = true;
            break;
        }
        if (touchedLose)
        {
            gGameOver = true;
            won = false;
            break;
        }

        // off screen = fail
        Vector2 pos = gLander->getPosition();
        float halfLander = LANDER_SIZE * 0.35f;
        if (pos.x - halfLander < 0.0f || pos.x + halfLander > SCREEN_WIDTH ||
            pos.y - halfLander < 0.0f || pos.y + halfLander > SCREEN_HEIGHT)
        {
            gGameOver = true;
            won = false;
            break;
        }

        for (int i = 0; i < gPlatformCount; i++)
            gPlatforms[i].update(FIXED_TIMESTEP);

        // moving platform bounces off sides
        float halfW = PLATFORM_W / 2.0f;
        Entity *moving = &gPlatforms[3];
        if (moving->getPosition().x - halfW < 50.0f ||
            moving->getPosition().x + halfW > SCREEN_WIDTH - 50.0f)
        {
            Vector2 v = moving->getMovement();
            moving->setMovement({ -v.x, v.y });
        }

        deltaTime -= FIXED_TIMESTEP;
    }

    gTimeAccumulator = deltaTime;
}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    gLander->render();
    for (int i = 0; i < gPlatformCount; i++)
        gPlatforms[i].render();

    float barW = 120.0f, barH = 12.0f;
    float barX = 20.0f, barY = 20.0f;

    // fuel bar (top left)
    DrawRectangle((int)barX - 2, (int)barY - 2,
                  (int)barW + 4, (int)barH + 4, DARKGRAY);
    DrawRectangle((int)barX, (int)barY,
                  (int)(barW * (gFuel / MAX_FUEL)), (int)barH, ORANGE);
    DrawText("FUEL", (int)barX, (int)(barY - 18), 14, WHITE);

    if (gGameOver)
    {
        const char *msg = won ? "MISSION ACCOMPLISHED" : "MISSION FAILED";
        int fontSize = 36;
        int msgW = MeasureText(msg, fontSize);

        DrawRectangle(SCREEN_WIDTH / 2 - msgW / 2 - 20, SCREEN_HEIGHT / 2 - 40,
                     msgW + 40, 80, (Color){ 0, 0, 0, 200 });
        DrawText(msg, SCREEN_WIDTH / 2 - msgW / 2, SCREEN_HEIGHT / 2 - 18,
                 fontSize, won ? GREEN : RED);
    }

    EndDrawing();
}

void shutdown()
{
    CloseWindow();
    delete gLander;
    delete[] gPlatforms;
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();
    return 0;
}
