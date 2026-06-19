#pragma once
#include "gameObject.h"

class GameLogic {
private:
    ALLEGRO_TIMER* timer = nullptr;
    ALLEGRO_DISPLAY* display = nullptr;
    ALLEGRO_EVENT_QUEUE* event_queue = nullptr;
    ALLEGRO_FONT* font = nullptr;
    ALLEGRO_BITMAP* image = nullptr;
    bool running = true, redraw = true;
    float gameSpeed = 8.0f, radius = 0.0f, diameter = 0.0f, fps = 0.0f, start_time = 0.0, prev_time = 0.0;
    int rotation = 0, frames = 0, player_points = 0, bot_points = 0;

    void resetBall(GameObject* ball) {
        ball->origin.x = WINDOW_WIDTH / 2.0f;
        ball->origin.y = WINDOW_HEIGHT / 2.0f;
        ball->direction = { 0.0f, 0.0f };
        gameSpeed = 8.0f;

        switch (rotation) {
        case 0:
            // top-left
            if (ball->origin.x > radius && ball->origin.y > diameter) {
                ball->movePositiveByX = false;
                ball->movePositiveByY = false;
            }
            break;
        case 1:
            // top-right
            if (ball->origin.x > radius && ball->origin.y > diameter) {
                ball->movePositiveByX = true;
                ball->movePositiveByY = false;
            }
            break;
        case 2:
            // bottom-left
            if (ball->origin.x < WINDOW_WIDTH - radius && ball->origin.y < WINDOW_HEIGHT - diameter) {
                ball->movePositiveByX = false;
                ball->movePositiveByY = true;
            }
            break;
        case 3:
            // bottom-right
            if (ball->origin.x < WINDOW_WIDTH - radius && ball->origin.y < WINDOW_HEIGHT - diameter) {
                ball->movePositiveByX = true;
                ball->movePositiveByY = true;
            }
            break;
        }

        rotation++;
        if (rotation == 4) {
            rotation = 0;
        }
    }

    void ballLogic(GameObject* figures) {
        if (figures[BALL_INDEX].origin.x <= radius) {
            figures[BALL_INDEX].movePositiveByX = true;
            resetBall(&figures[BALL_INDEX]);
            bot_points++;
        }
        else if (figures[BALL_INDEX].origin.y <= diameter) {
            figures[BALL_INDEX].movePositiveByY = true;
        }
        else if (figures[BALL_INDEX].origin.x >= WINDOW_WIDTH - radius) {
            figures[BALL_INDEX].movePositiveByX = false;
            resetBall(&figures[BALL_INDEX]);
            player_points++;
        }
        else if (figures[BALL_INDEX].origin.y >= WINDOW_HEIGHT - diameter) {
            figures[BALL_INDEX].movePositiveByY = false;
        }
        else {
            if (figures[BALL_INDEX].origin.x <= figures[PLAYER_INDEX].dimensions.x + radius &&
                figures[BALL_INDEX].origin.y >= figures[PLAYER_INDEX].dimensions.y - OBJECT_HEIGHT - diameter &&
                figures[BALL_INDEX].origin.y <= figures[PLAYER_INDEX].dimensions.y + diameter) {
                figures[BALL_INDEX].movePositiveByX = true;
                gameSpeed += 1.0f;
            }
            else if (figures[BALL_INDEX].origin.x >= figures[BOT_INDEX].origin.x - radius &&
                figures[BALL_INDEX].origin.y <= figures[BOT_INDEX].origin.y + OBJECT_HEIGHT + diameter &&
                figures[BALL_INDEX].origin.y >= figures[BOT_INDEX].origin.y - diameter) {
                figures[BALL_INDEX].movePositiveByX = false;
                gameSpeed += 1.0f;
            }
        }
    }

    void botLogic(GameObject* figures) {
        if (figures[BALL_INDEX].movePositiveByX && figures[BALL_INDEX].origin.x > WINDOW_WIDTH / 2.0f) {
            if (figures[BALL_INDEX].intersection.y < figures[BOT_INDEX].origin.y) {
                if (!(figures[BOT_INDEX].origin.y == ARENA_THICKNESS))
                    figures[BOT_INDEX].MoveObject(PLAYER_SPEED, false, true);
            }
            else if (figures[BALL_INDEX].intersection.y > figures[BOT_INDEX].dimensions.y) {
                if (!(figures[BOT_INDEX].dimensions.y == WINDOW_HEIGHT - ARENA_THICKNESS))
                    figures[BOT_INDEX].MoveObject(PLAYER_SPEED, true, true);
            }
        }
        else if (!figures[BALL_INDEX].movePositiveByX) {
            if (figures[BOT_INDEX].origin.y + OBJECT_HEIGHT / 2.0f > WINDOW_HEIGHT / 2.0f) {
                figures[BOT_INDEX].MoveObject(PLAYER_SPEED, false, true);
            }
            else if (figures[BOT_INDEX].origin.y + OBJECT_HEIGHT / 2.0f < WINDOW_HEIGHT / 2.0f) {
                figures[BOT_INDEX].MoveObject(PLAYER_SPEED, true, true);
            }
        }
    }

    void eventsLoop(GameObject* figuresList, const int size) {
        ALLEGRO_EVENT event;
        ALLEGRO_KEYBOARD_STATE keyState;

        while (al_get_next_event(event_queue, &event)) {
            if (event.type == ALLEGRO_EVENT_TIMER) {
                al_get_keyboard_state(&keyState);

                if (al_key_down(&keyState, ALLEGRO_KEY_W)) {
                    if (!(figuresList[PLAYER_INDEX].origin.y == ARENA_THICKNESS))
                        figuresList[PLAYER_INDEX].MoveObject(PLAYER_SPEED, false, true);
                }
                else if (al_key_down(&keyState, ALLEGRO_KEY_S)) {
                    if (!(figuresList[PLAYER_INDEX].dimensions.y == WINDOW_HEIGHT - ARENA_THICKNESS))
                        figuresList[PLAYER_INDEX].MoveObject(PLAYER_SPEED, true, true);
                }

                redraw = true;
                break;
            }
            else if (event.type == ALLEGRO_EVENT_DISPLAY_SWITCH_IN) {
                redraw = true;
            }
            else if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
                running = false;
            }
            else if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
                if (event.keyboard.keycode == ALLEGRO_KEY_ESCAPE) {
                    running = false;
                }
            }
        }
    }
public:
    GameLogic(const GameLogic&) = delete;
    GameLogic& operator=(const GameLogic&) = delete;

    GameLogic() {
        if (!al_init()) {
            running = false;
            return;
        }
        al_set_new_display_flags(ALLEGRO_FULLSCREEN | ALLEGRO_OPENGL);
        al_set_new_display_option(ALLEGRO_VSYNC, 1, ALLEGRO_REQUIRE);

        display = al_create_display(WINDOW_WIDTH, WINDOW_HEIGHT);
        event_queue = al_create_event_queue();
        timer = al_create_timer(FRAMES_PER_SECOND);

        if (!display || !event_queue || !timer
            || !al_install_keyboard() || !al_init_primitives_addon() 
            || !al_init_font_addon() || !al_init_ttf_addon() || !al_init_image_addon()) {
            running = false;
            return;
        }

        al_set_window_title(display, WINDOW_NAME);
        al_register_event_source(event_queue, al_get_display_event_source(display));
        al_register_event_source(event_queue, al_get_keyboard_event_source());
        al_register_event_source(event_queue, al_get_timer_event_source(timer));
        al_start_timer(timer);

        font = al_load_ttf_font("C:/Windows/Fonts/arial.ttf", 20, 0);
        image = al_load_bitmap("./resources/warrior.png");
    }

    ~GameLogic() {
        if (timer) {
            al_stop_timer(timer);
        }

        al_destroy_bitmap(image);
        al_destroy_font(font);
        al_destroy_event_queue(event_queue);
        al_destroy_timer(timer);
        al_destroy_display(display);

        al_shutdown_image_addon();
        al_shutdown_ttf_addon();
        al_shutdown_font_addon();
        al_shutdown_primitives_addon();

        if (al_is_keyboard_installed()) {
            al_uninstall_keyboard();
        }

        if (al_is_system_installed()) {
            al_uninstall_system();
        }
        
        display = nullptr;
        event_queue = nullptr;
        timer = nullptr;
        font = nullptr;
        image = nullptr;
    }

    void RenderLoop(GameObject *figuresList, const int size) {
        radius = ARENA_THICKNESS + figuresList[BALL_INDEX].dimensions.x / 2.0f;
        diameter = ARENA_THICKNESS + figuresList[BALL_INDEX].dimensions.x;

        while (running) {
            if (redraw && al_is_event_queue_empty(event_queue)) {
                start_time = al_get_time();
                if (start_time - prev_time >= 1.0) {
                    fps = frames / (start_time - prev_time);
                    frames = 0;
                    prev_time = start_time;
                }

                al_set_target_backbuffer(al_get_current_display());
                al_clear_to_color(al_map_rgb(20, 20, 40));
                redraw = false;
                al_draw_rectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, al_map_rgb(60, 60, 80), ARENA_THICKNESS);
                
                ballLogic(figuresList);
                botLogic(figuresList);
                figuresList[BALL_INDEX].MoveObject(gameSpeed);

                if (image) {
                    al_draw_tinted_bitmap(image, al_map_rgb(50, 200, 250), figuresList[PLAYER_INDEX].origin.x + ARENA_THICKNESS, figuresList[PLAYER_INDEX].origin.y, 0);
                    al_draw_tinted_bitmap(image, al_map_rgb(255, 200, 255), figuresList[BOT_INDEX].dimensions.x - OFFSET_FROM_SCREEN_X * 4.0f - ARENA_THICKNESS * 2.0f,
                        figuresList[BOT_INDEX].origin.y, ALLEGRO_FLIP_HORIZONTAL);
                }

                if (figuresList[BALL_INDEX].movePositiveByX && figuresList[BALL_INDEX].origin.x > WINDOW_WIDTH / 2.0f) {
                    al_draw_line(figuresList[BALL_INDEX].origin.x, figuresList[BALL_INDEX].origin.y,
                        figuresList[BALL_INDEX].intersection.x, figuresList[BALL_INDEX].intersection.y,
                        al_map_rgb(120, 50, 200), OBJECT_OUTER_THICKNESS);
                }

                for (int i = PLAYER_INDEX; i < size; i++) {
                    figuresList[i].DrawObject();
                }

                al_draw_textf(font, al_map_rgb(255, 255, 255), WINDOW_WIDTH - ARENA_THICKNESS, 10, ALLEGRO_ALIGN_RIGHT, "FPS: %.1f", fps);
                al_draw_textf(font, al_map_rgb(100, 255, 100), WINDOW_WIDTH / 2.0f, 20, ALLEGRO_ALIGN_CENTER, "PLAYER %i - %i BOT", 
                    player_points, bot_points);

                frames++;
                al_flip_display();
            }
            eventsLoop(figuresList, size);
        }
    }
};