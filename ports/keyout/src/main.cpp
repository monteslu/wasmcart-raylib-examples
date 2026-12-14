#include <cstddef>
#include <cstdlib>
#include <ctime>
#include <optional>
#include <raylib.h>
#include <raymath.h>
#include <vector>

#include "sound.hpp"
#include "ball.hpp"
#include "key.hpp"
#include "paddle.hpp"
#include "brick.hpp"
#include "misc.hpp"
#include "error.hpp"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

// Assets

// Un-needed but we'll keep it here
const unsigned char credits[] = {
#embed "../res/credits.csv"
};

// Audio

const unsigned char file_key_pressed[] = {
#embed "../res/keypressed.ogg"
};

const unsigned char file_hit[] = {
#embed "../res/hit.ogg"
};

const unsigned char file_brick_break[] = {
#embed "../res/brickbreak.ogg"
};

const unsigned char file_paddle_break[] = {
#embed "../res/paddlebreak.ogg"
};

const unsigned char file_game_over[] = {
#embed "../res/gameover.ogg"
};

enum GameState {
    GSTATE_MENU = 0,
    GSTATE_GAME,
    GSTATE_GAMEOVER,
};

// Game global stuff (bad to do ts but idc)

extern char selection;
GameState state;

Font font;

SoundManager& sm = SoundManager::get();
Paddle paddle{};
KeyManager km{paddle};
Ball ball{};

std::vector<Brick> bricks;
bool has_made_brick_in_last_second = false;

float reset_timer = SECONDS_BEFORE_FREE_BALL;

std::string last_chars = "  ";

int score = 0;
int lives = 3;

void load(void) {
    SoundManager& sm = SoundManager::get();

    sm.add_sound(file_key_pressed, sizeof(file_key_pressed), SFX_KEY_PRESSED);
    sm.add_sound(file_hit, sizeof(file_hit), SFX_BALL_HIT);
    sm.add_sound(file_paddle_break, sizeof(file_paddle_break), SFX_PADDLE_BREAK);
    sm.add_sound(file_brick_break, sizeof(file_brick_break), SFX_BRICK_BREAK);
    sm.add_sound(file_game_over, sizeof(file_game_over), SFX_GAME_OVER);

    sm.set_volume(0.5f);

    state = GSTATE_MENU;

    font = LoadFontFromMemory(".ttf",
                                publicpixel_font,
                                sizeof(publicpixel_font),
                                FONT_SIZE,
                                nullptr,
                                95);
    if (!IsFontValid(font)) Error::crash("Couldn't load font");

    km.load_font(font);
}

void update_menu(void) {
    lives = 3;
    score = 0;
    reset_timer = SECONDS_BEFORE_FREE_BALL;
    has_made_brick_in_last_second = false;

    km.update();

    char key_press = selection;
    if (key_press) {
        last_chars.erase(last_chars.begin());
        last_chars.push_back(key_press);
        bricks.clear();
        for (int y = 0; y < 3; ++y)
            for (int x = 0; x < BRICKS_MAX_WIDTH; ++x)
                if ((x + y) % 3 != 0)
                    bricks.emplace_back(Vector2{BRICK_START_X + x, BRICK_START_Y + y});
        state = GSTATE_GAME;
    }

    static int title_font_size = 32;
    static int sub_title_font_size = 19;

    Vector2 title_size = MeasureTextEx(font, "Keyout", title_font_size, 4);
    Vector2 title_pos = Vector2{WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f} - (title_size / 2.f);
    title_pos.y -= 150;

    Vector2 sub_title_size = MeasureTextEx(font, "A or a letter\nto start", sub_title_font_size, 4);
    Vector2 sub_title_pos = Vector2{WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f} - (sub_title_size / 2.f);
    sub_title_pos.y -= 50;

    BeginDrawing(); {
        ClearBackground(BLACK);

        DrawTextEx(font,
                   "Keyout",
                   title_pos,
                   title_font_size,
                   4,
                   RED);

        DrawTextEx(font,
                   "A or a letter\n  to start",
                   sub_title_pos,
                   sub_title_font_size,
                   4,
                   GRAY);

        km.draw();
    } EndDrawing();
}

void update_gameover(void) {
    last_chars = "  ";
    lives = 3;
    has_made_brick_in_last_second = false;

    const float delta = GetFrameTime();

    if (reset_timer > 0) reset_timer -= delta;
    if (reset_timer < 0) reset_timer = 0;

    if (reset_timer == 0 && (GetKeyPressed() != 0 || IsGamepadButtonPressed(0,GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        km.clear_selection();
        state = GSTATE_MENU;
    }

    km.pop_line();

    static int title_font_size = 32;
    static int sub_title_font_size = 19;

    Vector2 title_size = MeasureTextEx(font, "GAME OVER", title_font_size, 4);
    Vector2 title_pos = Vector2{WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f} - (title_size / 2.f);
    title_pos.y -= 20;

    Vector2 sub_title_size = MeasureTextEx(font, "A or a letter\nto return to menu", sub_title_font_size, 4);
    Vector2 sub_title_pos = Vector2{WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f} - (sub_title_size / 2.f);
    sub_title_pos.y += 40;

    BeginDrawing(); {
        ClearBackground(BLACK);
        DrawTextEx(font, TextFormat("SCORE %d",score), {175,142},20,2,GOLD);
        DrawTextEx(font,
                   "GAME OVER",
                   title_pos,
                   title_font_size,
                   4,
                   RED);
        DrawTextEx(font,
                   "  A or a letter\nto return to menu",
                   sub_title_pos,
                   sub_title_font_size,
                   4,
                   GRAY);
    } EndDrawing();
}

void update_game(void) {
    // Update
    const int time = (int)GetTime();
    const float delta = GetFrameTime();

    km.update();
    char key_press = selection;
    if (key_press) {
        last_chars.erase(last_chars.begin());
        last_chars.push_back(key_press);
    }

    if (lives == 0) {
        reset_timer = 0.5;
        sm.play_sound(SFX_GAME_OVER);
        state = GSTATE_GAMEOVER;
    }

    if (reset_timer > 0) reset_timer -= delta;
    if (reset_timer < 0) reset_timer = 0;


    if (reset_timer == 0) {
        if (ball.update()) {
            reset_timer = SECONDS_BEFORE_FREE_BALL;
            lives--;
        }
    }

    const Vector2 ball_pos = ball.get_position();
    const float ball_rad = ball.get_radius();
    const Vector2 ball_vel = ball.get_velocity();

    if (paddle.is_circle_inside(ball_pos, ball_rad)) {
        Vector2 paddle_normal = paddle.get_normal().value_or(ball_vel);
        ball.set_velocity(Vector2Reflect(ball_vel, paddle_normal));
        km.pop_line();
        sm.play_sound(SFX_BALL_HIT);
    }

    for (std::size_t i = 0; i < bricks.size(); i++) {
        if (bricks.at(i).is_circle_inside(ball_pos, ball_rad)) {
            Vector2 brick_normal = bricks[i].where_circle_hit(ball_pos, ball_rad);

            bricks.erase(bricks.begin() + i);
            sm.play_sound(SFX_BALL_HIT);
            sm.play_sound(SFX_BRICK_BREAK);

            score += 1;

            ball.set_velocity(Vector2Reflect(ball_vel, brick_normal));
        }
    }

    if (reset_timer == 0 && bricks.size() < BRICKS_MAX_WIDTH * BRICKS_MAX_HEIGHT && !has_made_brick_in_last_second && time % SECONDS_BETWEEN_BRICKS == 0) {
        float x = rand() % BRICKS_MAX_WIDTH;
        float y = rand() % BRICKS_MAX_HEIGHT;

    brick_pos_check:
        for (Brick& b : bricks) {
            Vector2 bpos = b.get_position();
            bpos.x /= (BRICK_WIDTH + 5);
            bpos.x -= BRICK_START_X;
            bpos.y /= (BRICK_HEIGHT + 5);
            bpos.y -= BRICK_START_Y;
            if (bpos == Vector2{ x, y }) {
                x = rand() % BRICKS_MAX_WIDTH;
                y = rand() % BRICKS_MAX_HEIGHT;
                goto brick_pos_check;
            }
        }

        has_made_brick_in_last_second = true;
        Brick b{{BRICK_START_X + x, BRICK_START_Y + y}};
        bricks.push_back(b);
    } if (has_made_brick_in_last_second && time % SECONDS_BETWEEN_BRICKS == 1) {
        has_made_brick_in_last_second = false;
    }

    Vector2 last_char_size = MeasureTextEx(font, last_chars.c_str(), 200, 5);
    last_char_size.y += 250;
    last_char_size.x -= 30;

    // Render
    BeginDrawing(); {
        ClearBackground(BLACK);
        // Draw last chars
        DrawTextEx(font, last_chars.c_str(), Vector2{WINDOW_WIDTH / 2.f, WINDOW_HEIGHT / 2.f} - last_char_size / 2.f, 200, 5, Color{20, 20, 20, 255});

        for (Brick& b : bricks) {
            b.draw();
        }

        km.draw();
        if (reset_timer > 0)
            DrawText("Choose two letters to build a paddle",60,199,20,GOLD);
        ball.draw();
        paddle.draw();

        // Draw UI
        const Vector2 lives_size = MeasureTextEx(font, TextFormat("Lives:%i", (int)lives), UI_FONT_SIZE, 5);
        DrawTextEx(font, TextFormat("Lives:%i", (int)lives),
                   {(WINDOW_WIDTH / 2.f) - (lives_size.x + 5),
                    WINDOW_HEIGHT - UI_FONT_SIZE - 5 },
                   UI_FONT_SIZE,
                   5,
                   WHITE);
        DrawTextEx(font,
                   TextFormat("-Score:%i", (int)score),
                   {(WINDOW_WIDTH / 2.f),
                    WINDOW_HEIGHT - UI_FONT_SIZE - 5},
                   UI_FONT_SIZE,
                   5,
                   WHITE);
    } EndDrawing();
}

int main(void) {
    InitWindow(WINDOW_WIDTH,
               WINDOW_HEIGHT,
               "Keyout");
    SetWindowMinSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    SetTargetFPS(60);
    InitAudioDevice();

    load();

    srand(time(0));

    while (!WindowShouldClose()) {
        switch (state) {
        case GSTATE_MENU:
            update_menu();
            break;
        case GSTATE_GAMEOVER:
            update_gameover();
            break;
        case GSTATE_GAME:
            update_game();
            break;
        }
    }

    sm.remove_all_sounds();
    km.unload();
    CloseWindow();
    CloseAudioDevice();

    return 0;
}
