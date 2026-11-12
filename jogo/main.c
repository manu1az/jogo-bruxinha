#include "raylib.h"
#include "player.h"
#include "jogo.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()
#define TECLAS "Pressione W, A, S, D para se mover"

int main(void)
{

    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);
        Player gato;
        gato.vida = 7;
        gato.posicao.x = 200.0f;
        gato.posicao.y = 200.0f;
        gato.playerImg = LoadTexture("gato.png");

    while (!WindowShouldClose()) // loop principal
    {
        BeginDrawing();
        ClearBackground(VIOLET);                       
        DrawTextureEx(gato.playerImg, gato.posicao, 0.0f, 3.0f, WHITE); // void DrawTextureEx(Texture2D texture, Vector2 position, float rotation, float scale, Color tint);
        menu();
        //DrawText("Cade o meu gatinho?", 20, 20, 20, BLACK); // teste
        //DrawText(TECLAS, LARGURA_TELA - MeasureText(TECLAS, 20) - 4, ALTURA_TELA - 30, 20, BLACK);
        EndDrawing();
    }

    CloseWindow(); // fecha a janela
    return 0;
}