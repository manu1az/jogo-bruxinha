#include "raylib.h"
#include "player.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()
#define TECLAS "Pressione W, A, S, D para se mover"

int main(void)
{
    Player player = {{200.0f, 200.0f}, 7, LoadTexture("gato.png")}
    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);


    float x = 120;
    float y = 120;
    // Loop principal do jogo
    while (!WindowShouldClose())
    { // enquanto a página nao fecha
        BeginDrawing();
        ClearBackground(PINK);                                        // Pinta o fundo de branco
        DrawTextureEx(player.playerImg, player.posicao, 0.0f, 3.0f, WHITE); // void DrawTextureEx(Texture2D texture, Vector2 position, float rotation, float scale, Color tint);
        DrawText("Cade o meu gatinho?", 20, 20, 20, WHITE);
        DrawText(TECLAS, LARGURA_TELA - MeasureText(TECLAS, 20), ALTURA_TELA - 30, 20, WHITE);
        EndDrawing();
    }
    // Fecha a janela e libera a memória
    CloseWindow();
    return 0;
}