#include "raylib.h"

Sound BallHit;
Sound ScorePoint;
Sound LosePoint;
Image icon = LoadImage("preview.jpg");

class Ball
{
public:
    float CenterX, CenterY;
    float SpeedX, SpeedY;
    float radius;
    int PlayerScore;
    int CpuScore;

    void Reset()
    {
        CenterX = 1280 / 2;
        CenterY = 720 / 2;
        int dirX = (GetRandomValue(0, 1) == 0) ? -1 : 1;
        int dirY = (GetRandomValue(0, 1) == 0) ? -1 : 1;
        SpeedX = 7 * dirX;
        SpeedY = 7 * dirY;
    }

    void Draw()
    {
        DrawCircle(CenterX, CenterY, radius * 1.2f, BLACK);
        DrawCircle(CenterX, CenterY, radius, ORANGE);
    }

    void Update()
    {
        CenterX += SpeedX;
        CenterY += SpeedY;

        if (CenterY + radius >= 720 || CenterY - radius <= 0)
        {
            SpeedY *= -1;
        }

        if (CenterX + radius >= 1280)
        {
            CpuScore++;
            SetSoundPan(LosePoint, 0.5);
            PlaySound(LosePoint);
            Reset();
        }

        if (CenterX - radius <= 0)
        {
            PlayerScore++;
            PlaySound(ScorePoint);
            Reset();
        }
    }
};

class Paddle
{
public:
    float x, y, width, height;

    void Draw()
    {
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8f, 0, WHITE);
    }

    void Update(int upKey, int downKey)
    {
        if (IsKeyDown(upKey))
            y -= 7;
        if (IsKeyDown(downKey))
            y += 7;

        if (y < 0)
            y = 0;
        if (y + height > 720)
            y = 720 - height;
    }
};

class CpuPaddle : public Paddle
{
public:
    void Update(float ballY)
    {
        if (y + height / 2 > ballY)
            y -= 6;
        if (y + height / 2 < ballY)
            y += 6;

        if (y < 0)
            y = 0;
        if (y + height > 720)
            y = 720 - height;
    }
};

Ball ball;
Paddle player;
CpuPaddle cpu;

int main()
{
    SetWindowIcon(icon);
    InitWindow(1280, 720, "Pong Game");
    InitAudioDevice();
    SetTargetFPS(60);

    BallHit = LoadSound("assets/audio/wing.wav");
    ScorePoint = LoadSound("assets/audio/point.wav");
    LosePoint = LoadSound("assets/audio/die.wav");

    Color TEAL_BG = {0, 128, 128, 255};
    Color LIGHT_TEAL = {102, 204, 204, 255};

    ball.radius = 15;
    ball.PlayerScore = 0;
    ball.CpuScore = 0;
    ball.Reset();

    player.width = 15;
    player.height = 100;
    player.x = 1280 - player.width - 10;
    player.y = 720 / 2 - 50;

    cpu.width = 15;
    cpu.height = 100;
    cpu.x = 10;
    cpu.y = 720 / 2 - 50;

    while (!WindowShouldClose())
    {
        ball.Update();
        player.Update(KEY_UP, KEY_DOWN);
        cpu.Update(ball.CenterY);

        // Collisions
        if (CheckCollisionCircleRec(Vector2{ball.CenterX, ball.CenterY}, ball.radius, Rectangle{player.x, player.y, player.width, player.height}))
        {
            ball.SpeedX *= -1;
            ball.CenterX = player.x - ball.radius;
            PlaySound(BallHit);
        }

        if (CheckCollisionCircleRec(Vector2{ball.CenterX, ball.CenterY}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height}))
        {
            ball.SpeedX *= -1;
            ball.CenterX = cpu.x + cpu.width + ball.radius;
            PlaySound(BallHit);
        }

        BeginDrawing();
        ClearBackground(TEAL_BG);
        DrawRectangle(0, 0, GetScreenWidth() / 2, GetScreenHeight(), LIGHT_TEAL);
        DrawCircle(GetScreenWidth() / 2, GetScreenHeight() / 2, 100, Color{255, 255, 255, 60});

        ball.Draw();
        player.Draw();
        cpu.Draw();

        DrawText(TextFormat("%i", ball.CpuScore), GetScreenWidth() / 4 - 20, 20, 80, WHITE);
        DrawText(TextFormat("%i", ball.PlayerScore), GetScreenWidth() * 3 / 4 - 20, 20, 80, WHITE);
        DrawLine(640, 0, 640, 720, WHITE);
        EndDrawing();
    }

    UnloadSound(BallHit);
    UnloadSound(ScorePoint);
    UnloadSound(LosePoint);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}