// CPL library (my own library written in C 99 and OpenGL 3.3)
// uses a CPL_IMPL macro since it is a header only library and this macro
// invokes the implementation
#define CPL_IMPL
#include <cpl/cpl.h>

// CPSTD library (my own std library for data structures etc.)
#include <cpstd/vector.h>
#include <cpstd/rand.h>
#include <stdint.h>

// Constants
#define PLAYGROUND_LENGTH 13 /* 13x13 field */
#define SQUARE_LENGTH 50 
#define GOAL_OFFSET 4 /* Goal should rather spawn in the middle */

// Anonymous enum (used to represent the current turn and also the winner)
enum {
    PLAYER_0 = 0,
    PLAYER_1,
    PLAYER_TIE,
    PLAYER_NONE
};

// Position vector
typedef struct {
    int x, y;
} vec2i;
#define VEC2I(x, y) (vec2i){x, y}

// Used by a function since there are no duplets or anything in C
// and it is better than returning an array
typedef struct {
    vec2i pos;
    vec2i vel;
} thrown_data_t;

// Global variables
font_t font;
vec2i goal = VEC2I(0, 0);
// Dynamic array
vec2i *balls0 = NULL;
vec2i *balls1 = NULL;
int cur_turn = PLAYER_0;
int rounds = 0;
int max_rounds = 10;
// Winner (if game is still going = PLAYER_NONE)
int win = PLAYER_NONE;
// Used to draw the flight path of the ball
vec2i last_start = VEC2I(-1, -1);
vec2i last_end = VEC2I(-1, -1);

#pragma region Functions
// Checks if the landing ball would hit another
// prev is used because the landing ball could be already
// in the array of the other balls
vec2i *get_ball_collision(vec2i ball, vec2i *prev) {
    foreach_vec(b, balls0) {
        if (ball.x == b->x && ball.y == b->y && b != prev) {
            return b;
        }
    }
    foreach_vec(b, balls1) {
        if (ball.x == b->x && ball.y == b->y && b != prev) {
            return b;
        }
    }
    return NULL;
}

// Calculate the position the ball lands and the current
// velocity to apply to another ball if the flying ball hits it
thrown_data_t get_thrown_pos(vec2i mouse_field, vec2i ball_pos) {
    int dx = goal.x - ball_pos.x;
    int dy = goal.y - ball_pos.y;
    int abs_dx = math_abs(dx);
    int abs_dy = math_abs(dy);
    int move = (pcg_rand() % 6) - 1;
    vec2i cur_vel = VEC2I(0, 0);
    if (abs_dx == 0 && abs_dy == 0) {
        return (thrown_data_t){ball_pos, cur_vel};
    }
    bool move_x = false;
    if (abs_dx > abs_dy) {
        move_x = true;
    } else if (abs_dx < abs_dy) {
        move_x = false;
    } else {
        move_x = math_abs(mouse_field.x - goal.x) >= math_abs(mouse_field.y - goal.y);
    }
    if (move_x) {
        if (dx > 0) {
            ball_pos.x += move;
            cur_vel.x = 1;
        } else {
            ball_pos.x -= move;
            cur_vel.x = -1;
        }
    } else {
        if (dy > 0) {
            ball_pos.y += move;
            cur_vel.y = 1;
        } else {
            ball_pos.y -= move;
            cur_vel.y = -1;
        }
    }
    int rand_num = pcg_rand() % 2;
    if (rand_num) {
        if (dx > 0) {
            cur_vel.x = 1;
        } else if (dx < 0) {
            cur_vel.x = -1;
        } else {
            rand_num = pcg_rand() % 2;
            if (rand_num) {
                cur_vel.x = 1;
            } else {
                cur_vel.x = -1;
            }
        }
    }
    return (thrown_data_t){ball_pos, cur_vel};
}

// Returns the winner which is either PLAYER_0, PLAYER_1 or -1 (no one won yet)
int eval_winner() {
    vec2i score_fields[] = {
        VEC2I(goal.x + 1, goal.y),
        VEC2I(goal.x - 1, goal.y),
        VEC2I(goal.x, goal.y + 1),
        VEC2I(goal.x, goal.y - 1)
    };
    int player0 = 0;
    int player1 = 0;
    for (int i = 0; i < 4; ++i) {
        bool found = false;
        foreach_vec(b, balls0) {
            if (b->x == score_fields[i].x && b->y == score_fields[i].y) {
                player0++;
                found = true;
                break;
            }
        }
        if (found) {
            continue;
        }
        foreach_vec(b, balls1) {
            if (b->x == score_fields[i].x && b->y == score_fields[i].y) {
                player1++;
                break;
            }
        }
    }
    if (player0 > player1) {
        return PLAYER_0;
    } else if (player0 < player1) {
        return PLAYER_1;
    }
    return -1;
}

// Checks if it is a tie if the ball lands on the goal
void check_tie(vec2i ball_pos) {
    if (ball_pos.x == goal.x && ball_pos.y == goal.y) {
        win = PLAYER_TIE;
    }
}
#pragma endregion

int main(void) {
    // Generate random seed for number gen
    pcg_rand_seed();
    // Create 650x650px window with a title and used OpenGL version (3.3)
    window_init(650, 650, "Petanque", OPENGL_3_3);
   
    // Load font for text
    font_load(&font, "assets/fonts/font.ttf", "default", FILTER_LINEAR);
    // Set random position of goal
    goal = VEC2I(pcg_rand_range(GOAL_OFFSET, PLAYGROUND_LENGTH - GOAL_OFFSET), pcg_rand_range(GOAL_OFFSET, PLAYGROUND_LENGTH - GOAL_OFFSET));
    // Create the dynamic array by setting its start capacity
    balls0 = vec_init(balls0, 10);
    balls1 = vec_init(balls1, 10);

    // Game loop
    while (!window_should_close()) {
#pragma region Update
        // Update CPL features (f.e. Key or Mouse Input)
        update();
        // Restart game (if someone won or tie) with 'R'
        if (win != PLAYER_NONE && is_key_pressed(KEY_LETTER_R)) {
            vec_clear(balls0);
            vec_clear(balls1);
            goal = VEC2I(pcg_rand_range(GOAL_OFFSET, PLAYGROUND_LENGTH - GOAL_OFFSET), pcg_rand_range(GOAL_OFFSET, PLAYGROUND_LENGTH - GOAL_OFFSET));
            rounds = 0;
            max_rounds = 10;
            last_start = VEC2I(-1, -1);
            last_end = VEC2I(-1, -1);
            win = PLAYER_NONE;
        }
        if (win == PLAYER_NONE) {
            if (is_mouse_pressed(MOUSE_BUTTON_LEFT)) {
                // Calculate clicked square
                vec2f mouse_pos = get_mouse_pos();
                vec2i mouse_field = VEC2I(mouse_pos.x / SQUARE_LENGTH, mouse_pos.y / SQUARE_LENGTH);
                vec2i ball_pos = mouse_field;
                // Check if clicked an outer square 
                if (mouse_field.x == 0 || mouse_field.x == PLAYGROUND_LENGTH - 1 || mouse_field.y == 0 || mouse_field.y == PLAYGROUND_LENGTH - 1) {
                    thrown_data_t data = get_thrown_pos(mouse_field, ball_pos);
                    last_start = mouse_field;
                    ball_pos = data.pos;
                    vec2i cur_vel = data.vel;
                    last_end = VEC2I(ball_pos.x + cur_vel.x, ball_pos.y + cur_vel.y);
                    if (cur_turn == PLAYER_0) {
                        vec_push(balls0, ball_pos);
                    } else {
                        vec_push(balls1, ball_pos);
                    }
                    check_tie(ball_pos);
                    // "Bouncing" logic
                    vec2i *target = get_ball_collision(ball_pos, NULL);
                    vec2i *prev_target = NULL;
                    while (target) {
                        target->x = target->x + cur_vel.x;
                        target->y = target->y + cur_vel.y;
                        check_tie(*target);
                        prev_target = target;
                        target = get_ball_collision(*target, prev_target);
                    }
                    // Delete balls if they are pushed out of the field
                    vec_erase_if(b, balls0, b->x < 0 || b->x >= PLAYGROUND_LENGTH || b->y < 0 || b->y >= PLAYGROUND_LENGTH);
                    vec_erase_if(b, balls1, b->x < 0 || b->x >= PLAYGROUND_LENGTH || b->y < 0 || b->y >= PLAYGROUND_LENGTH);
                   
                    // Next turn
                    cur_turn = (cur_turn + 1) % 2;
                    rounds++;
                }
            }
            // Rounds are finished
            if (rounds > max_rounds) {
                int winner = eval_winner();
                if (winner == PLAYER_0 || winner == PLAYER_1) {
                    win = winner;
                } else {
                    // If no one won or no tie yet, extend rounds to play
                    max_rounds += 10;
                }
            }
        }
#pragma endregion

#pragma region Drawing
        clear_background(BLACK);
        begin_draw(SHAPE_2D_UNLIT, false);
        // Draw field
        for (int i = 0; i < PLAYGROUND_LENGTH * PLAYGROUND_LENGTH; ++i) {
            int x = i % PLAYGROUND_LENGTH;
            int y = i / PLAYGROUND_LENGTH;
            if ((x + y) % 2 == 0) {
                draw_rect(VEC2F(x * SQUARE_LENGTH, y * SQUARE_LENGTH), VEC2F(SQUARE_LENGTH, SQUARE_LENGTH), LIGHT_GRAY, NO_ROTATION);
            } else {
                draw_rect(VEC2F(x * SQUARE_LENGTH, y * SQUARE_LENGTH), VEC2F(SQUARE_LENGTH, SQUARE_LENGTH), RGB(100, 100, 100), NO_ROTATION);
            }
        }
        // Draw squares right next to goal which will give you points
        vec2i score_fields[] = {
            VEC2I(goal.x + 1, goal.y),
            VEC2I(goal.x - 1, goal.y),
            VEC2I(goal.x, goal.y + 1),
            VEC2I(goal.x, goal.y - 1)
        };
        for (int i = 0; i < 4; ++i) {
            draw_rect(VEC2F(score_fields[i].x * SQUARE_LENGTH, score_fields[i].y * SQUARE_LENGTH), VEC2F(SQUARE_LENGTH, SQUARE_LENGTH), RGBA(255, 255, 0, 100), NO_ROTATION);
        }
        // Draw goal
        draw_circle(VEC2F(goal.x * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f, goal.y * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f), SQUARE_LENGTH * 0.5f, BLACK, NO_ROTATION);
        // Draw all balls from Player 0
        foreach_vec(ball, balls0) {
            draw_circle(VEC2F(ball->x * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f, ball->y * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f), SQUARE_LENGTH * 0.5f, RED, NO_ROTATION);
        }
        // Draw all balls from Player 1
        foreach_vec(ball, balls1) {
            draw_circle(VEC2F(ball->x * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f, ball->y * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f), SQUARE_LENGTH * 0.5f, BLUE, NO_ROTATION);
        }
        // Draw fly path
        if (rounds > 0) {            
            draw_line(VEC2F(last_start.x * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f, last_start.y * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f), VEC2F(last_end.x * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f, last_end.y * SQUARE_LENGTH + SQUARE_LENGTH * 0.5f), 2, YELLOW);
        }
        // Draw game over screen
        if (win != PLAYER_NONE) {
            draw_rect(VEC2F(0, 0), get_screen_size(), RGBA(0, 0, 0, 125), NO_ROTATION);
            begin_draw(TEXT, false);
            if (win == PLAYER_TIE) {
                vec2f size = text_get_size(&font, 2, "Tie!");
                draw_text_shadow(&font, VEC2F(get_screen_width() * 0.5f - size.x * 0.5f, get_screen_height() * 0.5f - size.y * 0.5f), 2, WHITE, VEC2F(5, 5), BLACK, "Tie!");
            } else {
                vec2f size = text_get_size(&font, 2, "Player %d won!", win);
                draw_text_shadow(&font, VEC2F(get_screen_width() * 0.5f - size.x * 0.5f, get_screen_height() * 0.5f - size.y * 0.5f), 2, win == PLAYER_0 ? RED : BLUE, VEC2F(5, 5), BLACK, "Player %d won!", win);
            }
        }
        begin_draw(TEXT, false);
        // Draw rounds
        draw_text_shadow(&font, VEC2F(10, 10), 0.6f, WHITE, VEC2F(3, 3), BLACK, "Round %d of %d", rounds, max_rounds);
#pragma endregion

        // Swaps front and back buffer (display current frame drawn)
        end_frame();
    }
    window_close();
    // Optional: Cleanup resources (dynamic array is heap allocated)
    vec_destroy(balls0);
    vec_destroy(balls1);
}
