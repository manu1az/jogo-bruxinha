#include "raylib.h"
#include "player.h"
#include "jogo.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()
#define TECLAS "Pressione W, A, S, D para se mover"
#define INX 200
#define INY 200

int main(void)
{

    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);

    typedef enum
    {
        MENU,
        JOGO,
        GAMEOVER
    } TelaAtual;
    TelaAtual tela = MENU;

    while (!WindowShouldClose()) // loop principal
    {
        switch (tela)
        {
        case MENU:
            if (IsKeyPressed(KEY_ENTER))
                tela = JOGO;
            break;
        case JOGO:
            // movimentação -- esperar o mapa para analisar
            if (IsKeyPressed(KEY_Q)) // desistencia
                tela = GAMEOVER;
            break;
        case GAMEOVER:
            if (IsKeyPressed(KEY_Q))
                tela = MENU;
            break;
        }

        BeginDrawing();
        ClearBackground(DARKPURPLE); // RAYWHITE tambem é bonito

        Texture2D bruxinha = LoadTexture("bruxinha.png");
        Texture2D chao = LoadTexture("testeChao.png"); // acho que o chao e a parede provavelmente nem vem na main, mas to testando

        Player gato;
        gato.energia = 35; // queria 7 ne, 7 vidas de um gato. acho q vai ter que ler do arquivo de texto
        gato.posicao.x = INX;
        gato.posicao.y = INY;
        gato.playerImg = LoadTexture("gato.png");

        switch (tela)
        {
        case MENU:
            menu();
            break;

        case JOGO:
            DrawTextureEx(chao, gato.posicao, 0.0f, 3.0f, WHITE);
            int x = gato.posicao.x + chao.width*3; //3  vezes maior por causa do 3.0f da imagem desenhada
            DrawTextureEx(chao, (Vector2){x, gato.posicao.y}, 0.0f, 3.0f, WHITE);
            DrawTextureEx(gato.playerImg, gato.posicao, 0.0f, 3.0f, WHITE);
            DrawTextureEx(bruxinha, (Vector2){400, 400}, 0.0f, 3.0f, WHITE); // esse 3.0f é a ampliação da imagem; sem ele fica muito pequeno
            painel();
            jogando();
            break;
        case GAMEOVER:
            gameover();
            break;
        }

        // DrawTextureEx(gato.playerImg, gato.posicao, 0.0f, 3.0f, WHITE); // void DrawTextureEx(Texture2D texture, Vector2 position, float rotation, float scale, Color tint);

        EndDrawing();
    }

    //UnloadTexture(gato.playerImg); //tem q fazer isso p todos eu acho mas n sei exatamente onde
    CloseWindow(); // fecha a janela
    return 0;
}