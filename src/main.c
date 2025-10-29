/*******************************************************************************************
*
*   Raylib - Aplicación Base de Juego
*
*   Este es un template base para crear un juego con Raylib
*   Incluye: inicialización, game loop, estados, y manejo de input
*
********************************************************************************************/

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

//----------------------------------------------------------------------------------
// Constantes
//----------------------------------------------------------------------------------
#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define MAX_PARTICLES 50

//----------------------------------------------------------------------------------
// Tipos y Estructuras
//----------------------------------------------------------------------------------
typedef enum GameScreen {
    LOGO = 0,
    TITLE,
    GAMEPLAY,
    ENDING
} GameScreen;

typedef struct Player {
    Vector2 position;
    Vector2 velocity;
    float radius;
    Color color;
} Player;

typedef struct Particle {
    Vector2 position;
    Vector2 velocity;
    float life;
    float maxLife;
    Color color;
    bool active;
} Particle;

//----------------------------------------------------------------------------------
// Variables Globales
//----------------------------------------------------------------------------------
static GameScreen currentScreen = LOGO;
static int framesCounter = 0;
static Player player = { 0 };
static Particle particles[MAX_PARTICLES] = { 0 };
static int score = 0;

//----------------------------------------------------------------------------------
// Declaración de Funciones
//----------------------------------------------------------------------------------
static void InitGame(void);
static void UpdateGame(void);
static void DrawGame(void);
static void UnloadGame(void);
static void UpdateDrawFrame(void);
static void SpawnParticle(Vector2 position, Color color);
static void UpdateParticles(void);
static void DrawParticles(void);

//----------------------------------------------------------------------------------
// Función Principal
//----------------------------------------------------------------------------------
int main(void)
{
    // Inicialización
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Raylib - Aplicación Base de Juego");

    InitGame();

    SetTargetFPS(60);

    //--------------------------------------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())
    {
        UpdateDrawFrame();
    }

    // Limpieza
    UnloadGame();
    CloseWindow();

    return 0;
}

//----------------------------------------------------------------------------------
// Implementación de Funciones
//----------------------------------------------------------------------------------

// Inicializar el juego
void InitGame(void)
{
    // Inicializar jugador
    player.position = (Vector2){ SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f };
    player.velocity = (Vector2){ 0, 0 };
    player.radius = 20.0f;
    player.color = BLUE;

    // Inicializar partículas
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        particles[i].active = false;
    }

    score = 0;
    framesCounter = 0;
    currentScreen = LOGO;
}

// Actualizar el juego (un frame)
void UpdateGame(void)
{
    switch(currentScreen)
    {
        case LOGO:
        {
            framesCounter++;
            if (framesCounter > 120)
            {
                currentScreen = TITLE;
                framesCounter = 0;
            }
        } break;

        case TITLE:
        {
            if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
            {
                currentScreen = GAMEPLAY;
                framesCounter = 0;
            }
        } break;

        case GAMEPLAY:
        {
            // Actualizar jugador
            float speed = 300.0f;
            Vector2 movement = { 0, 0 };

            if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) movement.x = 1;
            if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) movement.x = -1;
            if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) movement.y = 1;
            if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) movement.y = -1;

            // Normalizar movimiento diagonal
            float length = sqrtf(movement.x * movement.x + movement.y * movement.y);
            if (length > 0)
            {
                movement.x /= length;
                movement.y /= length;
            }

            player.velocity.x = movement.x * speed * GetFrameTime();
            player.velocity.y = movement.y * speed * GetFrameTime();

            player.position.x += player.velocity.x;
            player.position.y += player.velocity.y;

            // Mantener jugador en pantalla
            if (player.position.x - player.radius < 0) player.position.x = player.radius;
            if (player.position.x + player.radius > SCREEN_WIDTH) player.position.x = SCREEN_WIDTH - player.radius;
            if (player.position.y - player.radius < 0) player.position.y = player.radius;
            if (player.position.y + player.radius > SCREEN_HEIGHT) player.position.y = SCREEN_HEIGHT - player.radius;

            // Generar partículas cuando se mueve
            if (length > 0 && framesCounter % 5 == 0)
            {
                SpawnParticle(player.position, SKYBLUE);
            }

            // Click del mouse para generar partículas
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
            {
                Vector2 mousePos = GetMousePosition();
                for (int i = 0; i < 10; i++)
                {
                    SpawnParticle(mousePos, (Color){
                        GetRandomValue(100, 255),
                        GetRandomValue(100, 255),
                        GetRandomValue(100, 255),
                        255
                    });
                }
                score += 10;
            }

            UpdateParticles();

            framesCounter++;

            // Ir a pantalla final con ESC
            if (IsKeyPressed(KEY_ESCAPE))
            {
                currentScreen = ENDING;
                framesCounter = 0;
            }
        } break;

        case ENDING:
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                InitGame();
                currentScreen = GAMEPLAY;
            }
        } break;

        default: break;
    }
}

// Dibujar el juego (un frame)
void DrawGame(void)
{
    BeginDrawing();

        ClearBackground(RAYWHITE);

        switch(currentScreen)
        {
            case LOGO:
            {
                DrawText("RAYLIB", SCREEN_WIDTH/2 - 80, SCREEN_HEIGHT/2 - 40, 40, LIGHTGRAY);
                DrawText("GAME TEMPLATE", SCREEN_WIDTH/2 - 130, SCREEN_HEIGHT/2 + 20, 20, GRAY);
            } break;

            case TITLE:
            {
                DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, GREEN);
                DrawText("JUEGO BASE RAYLIB", 120, 100, 40, DARKGREEN);
                DrawText("CONTROLES:", 150, 250, 30, DARKGRAY);
                DrawText("- WASD o FLECHAS para mover", 150, 290, 20, DARKGRAY);
                DrawText("- CLICK IZQUIERDO para partículas", 150, 320, 20, DARKGRAY);
                DrawText("- ESC para salir del juego", 150, 350, 20, DARKGRAY);
                DrawText("PRESIONA [ENTER] para JUGAR", 180, 450, 25, DARKGREEN);
            } break;

            case GAMEPLAY:
            {
                // Fondo
                DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, DARKBLUE, BLACK);

                // Grid
                for (int i = 0; i < SCREEN_WIDTH; i += 50)
                {
                    DrawLine(i, 0, i, SCREEN_HEIGHT, Fade(BLUE, 0.2f));
                }
                for (int i = 0; i < SCREEN_HEIGHT; i += 50)
                {
                    DrawLine(0, i, SCREEN_WIDTH, i, Fade(BLUE, 0.2f));
                }

                // Partículas
                DrawParticles();

                // Jugador
                DrawCircleV(player.position, player.radius, player.color);
                DrawCircleV(player.position, player.radius - 5, Fade(SKYBLUE, 0.5f));

                // HUD
                DrawText(TextFormat("SCORE: %d", score), 10, 10, 20, YELLOW);
                DrawText("ESC para salir", 10, 40, 15, GRAY);
                DrawFPS(SCREEN_WIDTH - 100, 10);

                // Instrucción
                if (framesCounter < 180)
                {
                    DrawText("Muévete con WASD o FLECHAS",
                             SCREEN_WIDTH/2 - 150, SCREEN_HEIGHT - 60, 20, Fade(WHITE, 0.7f));
                    DrawText("Click izquierdo para generar partículas",
                             SCREEN_WIDTH/2 - 180, SCREEN_HEIGHT - 30, 20, Fade(WHITE, 0.7f));
                }
            } break;

            case ENDING:
            {
                DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, BLUE);
                DrawText("FIN DEL JUEGO", 200, 150, 40, DARKBLUE);
                DrawText(TextFormat("PUNTUACIÓN FINAL: %d", score), 220, 250, 30, DARKBLUE);
                DrawText("PRESIONA [ENTER] para JUGAR DE NUEVO", 150, 400, 20, DARKBLUE);
            } break;

            default: break;
        }

    EndDrawing();
}

// Limpiar recursos del juego
void UnloadGame(void)
{
    // TODO: Descargar texturas, sonidos, etc.
}

// Actualizar y dibujar (un frame)
void UpdateDrawFrame(void)
{
    UpdateGame();
    DrawGame();
}

// Generar una partícula
void SpawnParticle(Vector2 position, Color color)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        if (!particles[i].active)
        {
            particles[i].position = position;
            particles[i].velocity = (Vector2){
                (float)(GetRandomValue(-100, 100)) / 50.0f,
                (float)(GetRandomValue(-100, 100)) / 50.0f
            };
            particles[i].maxLife = 1.0f;
            particles[i].life = particles[i].maxLife;
            particles[i].color = color;
            particles[i].active = true;
            break;
        }
    }
}

// Actualizar partículas
void UpdateParticles(void)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        if (particles[i].active)
        {
            particles[i].position.x += particles[i].velocity.x;
            particles[i].position.y += particles[i].velocity.y;
            particles[i].life -= GetFrameTime();

            if (particles[i].life <= 0)
            {
                particles[i].active = false;
            }
        }
    }
}

// Dibujar partículas
void DrawParticles(void)
{
    for (int i = 0; i < MAX_PARTICLES; i++)
    {
        if (particles[i].active)
        {
            float alpha = particles[i].life / particles[i].maxLife;
            Color color = particles[i].color;
            color.a = (unsigned char)(alpha * 255);

            float size = 5.0f * alpha;
            DrawCircleV(particles[i].position, size, color);
        }
    }
}
