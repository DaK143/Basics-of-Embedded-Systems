#include "game_logic.h"
#include "i2c_helper.h"
#include "ssd1306.h"
#include "inc/tm4c123gh6pm.h"
#include "utils/ustdlib.h"

#define GAME_SEED 213132
#define DELAY 500

#define PF0 0x01
#define PF3 0x08
#define PF4 0x10

#define BALL_COUNT 2
#define MIN_PAGE 1
#define MAX_PAGE 7
#define BASKET_COLUMN 120
#define GROUND_COLUMN 127
#define MAX_SCORE 99

#define SOUND_RELOAD 7999
#define SOUND_TOGGLES 1000

// Structure containing the properties of one ball.
typedef struct {
    uint8_t column;
    uint8_t page;
    uint8_t speed;
} Ball;

static Ball balls[BALL_COUNT];

static uint8_t basketPage = 4;
static uint8_t score = 0;

static uint8_t previousButtons = 0;
static uint8_t stableButtons = 0;

static volatile uint32_t soundCounter = 0;

/*
    \brief Debounces switches with a short delay.
    \param None
    \return None
*/
void Debounce(void) {
    for (volatile uint32_t i = DELAY; i > 0; i--) {}
}

/*
    \brief Generates a random number in the given range.
    \param max Maximum value, included.
    \param min Minimum value, included.
    \return Random number between min and max.
*/
uint8_t RandInRange(uint8_t max, uint8_t min) {
    uint32_t random = (uint32_t)urand();

    return random % (max + 1 - min) + min;
}

/*
    \brief Starts the buzzer without blocking the game.
    \param None
    \return None
*/
static void StartSound(void) {
    NVIC_ST_CTRL_R = 0;

    soundCounter = SOUND_TOGGLES;

    GPIO_PORTF_DATA_R |= PF3;

    NVIC_ST_RELOAD_R = SOUND_RELOAD;
    NVIC_ST_CURRENT_R = 0;

    NVIC_ST_CTRL_R = 0x07;
}

/*
    \brief Generates sound using SysTick interrupts.
    \param None
    \return None
*/
void SysTickHandler(void) {

    if (soundCounter > 0) {

        // Toggle buzzer and green LED.
        GPIO_PORTF_DATA_R ^= PF3;

        soundCounter--;
    }

    if (soundCounter == 0) {

        // Stop the sound.
        NVIC_ST_CTRL_R = 0;
        NVIC_ST_RELOAD_R = 0;
        NVIC_ST_CURRENT_R = 0;

        GPIO_PORTF_DATA_R &= ~PF3;
    }
}

/*
    \brief Initializes a ball with random properties.
    \param index Index of the ball in the array.
    \return None
*/
static void ResetBall(uint8_t index) {

    uint8_t otherBall = 1 - index;
    uint8_t newPage;

    // The balls must always occupy different pages.
    do {
        newPage = RandInRange(MAX_PAGE, MIN_PAGE);
    } while (newPage == balls[otherBall].page);

    balls[index].page = newPage;

    // Random starting column.
    balls[index].column = RandInRange(40, 0);

    // Random falling speed.
    balls[index].speed = RandInRange(3, 1);
}

/*
    \brief Reads switches and moves the basket.
    \param None
    \return None
*/
static void UpdateBasket(void) {

    // Switches use negative logic.
    uint8_t buttons =
        (~GPIO_PORTF_DATA_R) & (PF0 | PF4);

    // Confirm the same input on consecutive readings.
    if (buttons == previousButtons) {

        uint8_t pressed =
            buttons & ~stableButtons;

        // SW1 moves the basket up.
        if (pressed & PF4) {
            if (basketPage > MIN_PAGE) {
                basketPage--;
            }
        }

        // SW2 moves the basket down.
        if (pressed & PF0) {
            if (basketPage < MAX_PAGE) {
                basketPage++;
            }
        }

        stableButtons = buttons;
    }

    previousButtons = buttons;
}

/*
    \brief Moves balls and checks for collisions.
    \param None
    \return None
*/
static void UpdateBalls(void) {

    for (uint8_t i = 0; i < BALL_COUNT; i++) {

        // Move the ball towards the basket.
        balls[i].column += balls[i].speed;

        // Check whether the basket catches the ball.
        if (balls[i].column >= BASKET_COLUMN - 6 &&
            balls[i].page == basketPage) {

            if (score < MAX_SCORE) {
                score++;
                StartSound();
            }

            // Give the caught ball new properties.
            ResetBall(i);
        }

        // Check whether the ball reaches the ground.
        else if (balls[i].column >= GROUND_COLUMN - 6) {

            // Keep the same page and speed.
            balls[i].column = 0;
        }
    }
}

/*
    \brief Draws the current score.
    \param None
    \return None
*/
static void DrawScore(void) {

    char scoreText[3];

    scoreText[0] = '0' + score / 10;
    scoreText[1] = '0' + score % 10;
    scoreText[2] = '\0';

    SetCursor(0, 0);
    DrawStr("SCORE: ");

    DrawStr(scoreText);
}

/*
    \brief Draws the basket, balls, ground and score.
    \param None
    \return None
*/
static void DrawGame(void) {

    DisplayClear();

    DrawScore();

    // Draw the ground on the right side.
    DrawVerticalLine(GROUND_COLUMN, 8, 63);

    // Draw the basket.
    SetCursor(BASKET_COLUMN, basketPage);
    DrawChar(']');

    // Draw all balls.
    for (uint8_t i = 0; i < BALL_COUNT; i++) {

        SetCursor(balls[i].column, balls[i].page);
        DrawChar('o');
    }

    DisplayUpdate();
}

/*
    \brief Runs the main game loop.
    \param None
    \return None
*/
void GameLoop(void) {

    // Initialize the random number generator.
    usrand(GAME_SEED);

    score = 0;
    basketPage = 4;

    // Initialize both balls.
    ResetBall(0);
    ResetBall(1);

    while (true) {

        Debounce();

        UpdateBasket();

        UpdateBalls();

        DrawGame();
    }
}