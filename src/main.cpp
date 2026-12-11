#include "raylib.h"
#include "cinematics.h"
#include "config.h"
#include "player.h"
#include "story.h"
#include "ui.h"
#include "world.h"
#include <algorithm>
#include <exception>
#include <iostream>

namespace {
    constexpr float fadeSeconds = 0.45f;

    Rectangle viewport() {
        const float scale = std::min(
            GetScreenWidth() / float(config::viewWidth),
            GetScreenHeight() / float(config::viewHeight));
        const float w = config::viewWidth * scale;
        const float h = config::viewHeight * scale;
        return {(GetScreenWidth() - w) / 2, (GetScreenHeight() - h) / 2, w, h};
    }

    Vector2 canvasMouse(Rectangle area) {
        const auto mouse = GetMousePosition();
        return {(mouse.x - area.x) * config::viewWidth / area.width,
                (mouse.y - area.y) * config::viewHeight / area.height};
    }

    void run() {
        UI ui;
        Player john;
        World world;
        Cinematic crash;
        const auto canvas = LoadRenderTexture(config::viewWidth, config::viewHeight);
        if (!canvas.id) throw std::runtime_error("Cannot create the game canvas.");
        SetTextureFilter(canvas.texture, TEXTURE_FILTER_POINT);

        Scene scene = Scene::Date;
        float age = 0;
        float menuExit = -1;
        float doorTime = -1;

        auto enter = [&](Scene next) {
            scene = next;
            age = 0;
        };

        while (!WindowShouldClose()) {
            const float dt = std::min(GetFrameTime(), 0.05f);
            age += dt;
            const auto output = viewport();

            switch (scene) {
                case Scene::Date:
                    if (age >= 3.0f) {
                        crash.start();
                        enter(Scene::Crash);
                    }
                    break;

                case Scene::Crash:
                    crash.update();
                    if (crash.finished()) enter(Scene::Titles);
                    break;

                case Scene::Titles:
                    if (age >= 3.8f) enter(Scene::Menu);
                    break;

                case Scene::Menu:
                    if (menuExit >= 0) {
                        menuExit += dt;
                        if (menuExit >= fadeSeconds) enter(Scene::Gameplay);
                    } else if (age >= fadeSeconds && output.width > 0 &&
                               ui.playPressed(canvasMouse(output))) {
                        menuExit = 0;
                    }
                    break;

                case Scene::Gameplay:
                    if (doorTime >= 0) {
                        const float before = doorTime;
                        doorTime += dt;
                        if (before < fadeSeconds && doorTime >= fadeSeconds)
                            world.finishDoorway(john.feet);
                        if (doorTime >= 2 * fadeSeconds) doorTime = -1;
                    } else if (age >= fadeSeconds) {
                        const Vector2 delta = john.readMovement(dt);
                        if (world.move(john.feet, delta)) doorTime = 0;
                    }
                    break;
            }

            BeginTextureMode(canvas);
            ClearBackground(BLACK);
            float darkness = 0;

            switch (scene) {
                case Scene::Date:
                    ui.drawDate(story::fadeIn(age - 0.2f, fadeSeconds) *
                                story::fadeOut(age, 2.5f, 0.5f));
                    break;

                case Scene::Crash:
                    // The original 4:3 video fits within the landscape canvas.
                    crash.draw({80, 0, 480, 360});
                    break;

                case Scene::Titles:
                    ui.drawTitles(story::fadeIn(age, fadeSeconds),
                                  story::fadeIn(age - 0.85f, fadeSeconds));
                    darkness = story::fadeIn(age - 3.3f, 0.5f);
                    break;

                case Scene::Menu:
                    ui.drawMenu();
                    darkness = menuExit >= 0
                        ? story::fadeIn(menuExit, fadeSeconds)
                        : 1 - story::fadeIn(age, fadeSeconds);
                    break;

                case Scene::Gameplay:
                    BeginMode2D(world.camera(john.feet));
                    world.draw();
                    john.draw();
                    EndMode2D();
                    darkness = 1 - story::fadeIn(age, fadeSeconds);
                    if (doorTime >= 0) {
                        darkness = doorTime < fadeSeconds
                            ? story::fadeIn(doorTime, fadeSeconds)
                            : story::fadeOut(doorTime, fadeSeconds, fadeSeconds);
                    }
                    break;
            }

            DrawRectangle(0, 0, config::viewWidth, config::viewHeight,
                          Fade(BLACK, darkness));
            EndTextureMode();

            BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(canvas.texture,
                           {0, 0, config::viewWidth, -config::viewHeight},
                           output, {}, 0, WHITE);
            EndDrawing();
        }

        UnloadRenderTexture(canvas);
    }
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(960, 540, "FAITH: ATONEMENT");
    SetWindowMinSize(640, 360);
    SetTargetFPS(60);

    int result = 0;
    try {
        run();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        while (!WindowShouldClose()) {
            BeginDrawing();
            ClearBackground(BLACK);
            DrawText("FAITH could not start or continue.", 20, 30, 22, WHITE);
            DrawText(error.what(), 20, 78, 16, LIGHTGRAY);
            EndDrawing();
        }
        result = 1;
    }

    CloseWindow();
    return result;
}