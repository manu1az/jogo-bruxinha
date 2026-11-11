#include "raylib.h"
#include "player.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()
#define TECLAS "Pressione W, A, S, D para se mover"

int main(void)
{

    /*
    typedef struct
    {
      Vector2 posicao;
      int vida;
      Texture2D playerImg;
    }Player;
    */

    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);


    Player gato;
    gato.vida = 7;
    gato.posicao.x = 200.0f;
    gato.posicao.y = 200.0f;
    gato.playerImg = LoadTexture("gato.png");



    // Loop principal do jogo
    while (!WindowShouldClose())
    { // enquanto a página nao fecha
        BeginDrawing();
        ClearBackground(WHITE);                                         // Pinta o fundo de branco
        DrawTextureEx(gato.playerImg, gato.posicao, 0.0f, 3.0f, WHITE); // void DrawTextureEx(Texture2D texture, Vector2 position, float rotation, float scale, Color tint);
        DrawText("Cade o meu gatinho?", 20, 20, 20, BLACK);
        DrawText(TECLAS, LARGURA_TELA - MeasureText(TECLAS, 20), ALTURA_TELA - 30, 20, BLACK);
        EndDrawing();
    }
    // Fecha a janela e libera a memória
    CloseWindow();
    return 0;
}