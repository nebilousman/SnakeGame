#include <graphics.h>
#include <conio.h>
#include <windows.h>
#include <time.h>
#include <fstream>
#include <string>
#include <stdio.h>

using namespace std;

// ---------- SETTINGS ----------
const int WIDTH = 800;
const int HEIGHT = 600;
const int GRID = 20;

const int COLS = WIDTH / GRID;
const int ROWS = HEIGHT / GRID;

// ---------- DOUBLE BUFFER ----------
int page = 0;

// ---------- STRUCTS ----------
struct Point
{
    int x, y;
};

struct Particle
{
    float x, y;
    float dx, dy;
    int life;
};

// ---------- GAME ----------
Point snake[500];
int snakeLength;

Point food;

Point walls[200];
int wallCount;

Particle particles[500];
int particleCount = 0;

int dirX, dirY;

int score;
int highScore;
int level;

bool gameOver;
bool paused;

enum State
{
    MENU,
    PLAYING,
    GAMEOVER
};

State gameState = MENU;

// ---------- HIGH SCORE ----------
void loadHighScore()
{
    ifstream in("highscore.txt");

    if (in.is_open())
        in >> highScore;
    else
        highScore = 0;

    in.close();
}

void saveHighScore()
{
    ofstream out("highscore.txt");

    if (out.is_open())
        out << highScore;

    out.close();
}

// ---------- PARTICLES ----------
void addParticles(int x, int y)
{
    for (int i = 0; i < 20; i++)
    {
        particles[particleCount].x = x;
        particles[particleCount].y = y;

        particles[particleCount].dx =
            (rand() % 7 - 3);

        particles[particleCount].dy =
            (rand() % 7 - 3);

        particles[particleCount].life =
            20 + rand() % 20;

        particleCount++;

        if (particleCount >= 500)
            particleCount = 0;
    }
}

void updateParticles()
{
    for (int i = 0; i < 500; i++)
    {
        if (particles[i].life > 0)
        {
            particles[i].x += particles[i].dx;
            particles[i].y += particles[i].dy;

            particles[i].life--;
        }
    }
}

void drawParticles()
{
    for (int i = 0; i < 500; i++)
    {
        if (particles[i].life > 0)
        {
            setcolor(YELLOW);

            circle(
                particles[i].x,
                particles[i].y,
                1
            );
        }
    }
}

// ---------- FOOD ----------
void generateFood()
{
    bool ok;

    do
    {
        ok = true;

        food.x = rand() % COLS;
        food.y = rand() % ROWS;

        for (int i = 0; i < snakeLength; i++)
        {
            if (food.x == snake[i].x &&
                food.y == snake[i].y)
                ok = false;
        }

        for (int i = 0; i < wallCount; i++)
        {
            if (food.x == walls[i].x &&
                food.y == walls[i].y)
                ok = false;
        }

    } while (!ok);
}

// ---------- WALLS ----------
void generateWalls()
{
    wallCount = level * 5;

    for (int i = 0; i < wallCount; i++)
    {
        walls[i].x = rand() % COLS;
        walls[i].y = rand() % ROWS;
    }
}

// ---------- RESET ----------
void resetGame()
{
    snakeLength = 5;

    snake[0].x = 10;
    snake[0].y = 10;

    for (int i = 1; i < snakeLength; i++)
    {
        snake[i].x = snake[0].x - i;
        snake[i].y = snake[0].y;
    }

    dirX = 1;
    dirY = 0;

    score = 0;
    level = 1;

    gameOver = false;
    paused = false;

    generateWalls();
    generateFood();
}

// ---------- INPUT ----------
void input()
{
    if (kbhit())
    {
        char key = getch();

        // Arrow keys
        if (key == 0 || key == -32)
        {
            key = getch();
        }

        // ESC = EXIT
        if (key == 27)
        {
            closegraph();
            exit(0);
        }

        // pause
        if (key == 'p')
        {
            paused = !paused;
        }

        if (gameState == MENU)
        {
            if (key == 13)
            {
                resetGame();
                gameState = PLAYING;
            }
        }

        else if (gameState == PLAYING)
        {
            // W or UP
            if ((key == 'w' || key == 72) && dirY != 1)
            {
                dirX = 0;
                dirY = -1;
            }

            // S or DOWN
            if ((key == 's' || key == 80) && dirY != -1)
            {
                dirX = 0;
                dirY = 1;
            }

            // A or LEFT
            if ((key == 'a' || key == 75) && dirX != 1)
            {
                dirX = -1;
                dirY = 0;
            }

            // D or RIGHT
            if ((key == 'd' || key == 77) && dirX != -1)
            {
                dirX = 1;
                dirY = 0;
            }
        }

        else if (gameState == GAMEOVER)
        {
            if (key == 'r')
            {
                gameState = MENU;
            }
        }
    }
}

// ---------- UPDATE ----------
void update()
{
    if (paused)
        return;

    // move body
    for (int i = snakeLength - 1; i > 0; i--)
    {
        snake[i] = snake[i - 1];
    }

    // move head
    snake[0].x += dirX;
    snake[0].y += dirY;

    // wall collision
    if (snake[0].x < 0 ||
        snake[0].x >= COLS ||
        snake[0].y < 0 ||
        snake[0].y >= ROWS)
    {
        gameOver = true;
    }

    // self collision
    for (int i = 1; i < snakeLength; i++)
    {
        if (snake[0].x == snake[i].x &&
            snake[0].y == snake[i].y)
        {
            gameOver = true;
        }
    }

    // obstacle collision
    for (int i = 0; i < wallCount; i++)
    {
        if (snake[0].x == walls[i].x &&
            snake[0].y == walls[i].y)
        {
            gameOver = true;
        }
    }

    // eat
    if (snake[0].x == food.x &&
        snake[0].y == food.y)
    {
        snakeLength++;
        score++;

        addParticles(
            food.x * GRID + GRID / 2,
            food.y * GRID + GRID / 2
        );

        if (score > highScore)
        {
            highScore = score;
            saveHighScore();
        }

        // level system
        int newLevel = score / 5 + 1;

        if (newLevel != level)
        {
            level = newLevel;
            generateWalls();
        }

        generateFood();
    }

    if (gameOver)
    {
        gameState = GAMEOVER;
    }

    updateParticles();
}

// ---------- DRAW ----------
void drawSnake()
{
    for (int i = 0; i < snakeLength; i++)
    {
        int x = snake[i].x * GRID;
        int y = snake[i].y * GRID;

        // glow
        setfillstyle(SOLID_FILL, GREEN);
        fillellipse(
            x + GRID / 2,
            y + GRID / 2,
            GRID / 2,
            GRID / 2
        );

        // inner
        setfillstyle(SOLID_FILL, LIGHTGREEN);
        fillellipse(
            x + GRID / 2,
            y + GRID / 2,
            GRID / 2 - 4,
            GRID / 2 - 4
        );

        // eyes
        if (i == 0)
        {
            setfillstyle(SOLID_FILL, BLACK);

            fillellipse(x + 6, y + 6, 2, 2);
            fillellipse(x + 14, y + 6, 2, 2);
        }
    }
}

void drawWalls()
{
    for (int i = 0; i < wallCount; i++)
    {
        int x = walls[i].x * GRID;
        int y = walls[i].y * GRID;

        setfillstyle(SOLID_FILL, DARKGRAY);

        bar(
            x + 2,
            y + 2,
            x + GRID - 2,
            y + GRID - 2
        );
    }
}

void drawFood()
{
    int x = food.x * GRID;
    int y = food.y * GRID;

    setfillstyle(SOLID_FILL, RED);

    fillellipse(
        x + GRID / 2,
        y + GRID / 2,
        GRID / 2 - 2,
        GRID / 2 - 2
    );
}

void drawUI()
{
    setcolor(WHITE);

    char txt[200];

    sprintf(
        txt,
        "Score: %d   High: %d   Level: %d",
        score,
        highScore,
        level
    );

    outtextxy(10, 10, txt);

    if (paused)
    {
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

        outtextxy(320, 250, "PAUSED");
    }
}

void drawMenu()
{
    setactivepage(page);
    setvisualpage(1 - page);

    cleardevice();

    setbkcolor(BLACK);

    setcolor(LIGHTGREEN);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 5);

    outtextxy(210, 160, "MODERN SNAKE");

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);

    outtextxy(240, 260, "Press ENTER to Start");

    outtextxy(240, 320, "W A S D  or  ARROW KEYS");

    outtextxy(240, 360, "P = Pause");

    outtextxy(240, 400, "ESC = Exit");

    page = 1 - page;
}

void drawGameOver()
{
    setactivepage(page);
    setvisualpage(1 - page);

    cleardevice();

    setcolor(RED);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 5);

    outtextxy(240, 180, "GAME OVER");

    char txt[100];

    sprintf(txt, "Final Score: %d", score);

    settextstyle(DEFAULT_FONT, HORIZ_DIR, 3);

    outtextxy(280, 300, txt);

    outtextxy(220, 380, "Press R to Replay");

    page = 1 - page;
}

void render()
{
    setactivepage(page);
    setvisualpage(1 - page);

    cleardevice();

    // background
    setfillstyle(SOLID_FILL, BLACK);

    bar(0, 0, WIDTH, HEIGHT);

    drawParticles();

    drawWalls();

    drawFood();

    drawSnake();

    drawUI();

    page = 1 - page;
}

// ---------- MAIN ----------
int main()
{
    srand(time(0));

    loadHighScore();

    initwindow(WIDTH, HEIGHT, "Modern Snake");

    while (true)
    {
        input();

        if (gameState == MENU)
        {
            drawMenu();
        }

        else if (gameState == PLAYING)
        {
            update();
            render();

            delay(100 - level * 4);
        }

        else if (gameState == GAMEOVER)
        {
            drawGameOver();
        }
    }

    closegraph();

    return 0;
}

