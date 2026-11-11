#include "raylib.h"
#include "player.c"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()

int main(void)
{
    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);
    Player = {200, 200, 7, LoadTexture("gato.png")}

    /*
    typedef struct{
  float posX;
  float posy;
  int vida;
  Texture2D playerImg;
}Player;
    */

    float x = 120;
    float y = 120;
    // Loop principal do jogo
    while (!WindowShouldClose())
    { // enquanto a página nao fecha
        BeginDrawing();
        ClearBackground(PINK);                                        // Pinta o fundo de branco
        DrawTextureEx(Player.playerImg, (Vector2){x, y}, 0.0f, 3.0f, WHITE); // void DrawTextureEx(Texture2D texture, Vector2 position, float rotation, float scale, Color tint);
        DrawText("Cade o meu gatinho?", 20, 20, 20, WHITE);
        EndDrawing();
    }
    // Fecha a janela e libera a memória
    CloseWindow();
    return 0;
}