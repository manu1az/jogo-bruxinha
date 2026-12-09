#include "raylib.h"
#include "jogo.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA 1535
#define ALTURA_TELA 700
#define TECLAS "Pressione W, A, S, D para se mover"
#define INX 200
#define INY 200

int main(void)
{

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);

    Jogo jogoGatinho = {0};
    jogoGatinho.turnos = 0;
    jogoGatinho.cristais = 0;

    TelaAtual tela = MENU;

    Texture2D gatinhoImg = LoadTexture("gato.png");
    Texture2D bruxinha = LoadTexture("bruxinha.png");
    Texture2D chao = LoadTexture("chao.png");
    Texture2D parede = LoadTexture("parede.png");
    Texture2D petisco = LoadTexture("petisco.png");
    Texture2D saida = LoadTexture("saida.png");
    Texture2D madeira = LoadTexture("madeira.png");
    Texture2D armadilha = LoadTexture("armadilha.png");
    Texture2D eventoImg = LoadTexture("evento.png");

    while (!WindowShouldClose()) // loop principal
    {
        switch (tela)
        {
        case MENU:
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (carregarMapa("mapa2.txt", &jogoGatinho))
                {
                    reiniciar(&jogoGatinho);
                    tela = JOGO;
                }
            }
            break;
        case JOGO:
            teclaTrocada(&jogoGatinho);
            fimJogo(&jogoGatinho, &tela);
            if (IsKeyPressed(KEY_Q)) // desistencia
                tela = DESISTENCIA;
            if (IsKeyPressed(KEY_L))
                return 0; // no sentido de fechar o jogo. se apertar L, o jogo fecha
            break;

        case GAMEOVER:
            if (IsKeyPressed(KEY_R))
                tela = MENU;
            if (IsKeyPressed(KEY_L))
                return 0; // no sentido de fechar o jogo. se apertar L, o jogo fecha
            break;

        case VITORIA:
            if (IsKeyPressed(KEY_R))
                tela = MENU;
            if (IsKeyPressed(KEY_L))
                return 0; // no sentido de fechar o jogo. se apertar L, o jogo fecha
            break;

        case DESISTENCIA:
            if (IsKeyPressed(KEY_R))
                tela = MENU;
            if (IsKeyPressed(KEY_L))
                return 0; // no sentido de fechar o jogo. se apertar L, o jogo fecha                
            break;
        }

        BeginDrawing();
        ClearBackground(PINK); // RAYWHITE tambem é bonito // DARKPURPLE

        switch (tela)
        {
        case MENU:
            menu();
            if (jogoGatinho.erroMapa[0] != '\0')
            {
                DrawText(jogoGatinho.erroMapa,
                         LARGURA_TELA / 2 - MeasureText(jogoGatinho.erroMapa, 20) / 2,
                         ALTURA_TELA - 50, 20, RED);
            }
            break;

        case JOGO:

            desenhaMapa(&jogoGatinho, parede, petisco, saida, madeira, chao, bruxinha, armadilha, eventoImg);
            // 2. Desenha o gato na posição correta que veio do mapa (linhaJ e colunaJ)
            // Convertemos a linha/coluna da matriz para pixels na tela:
            float escalaMapa = calculaEscalaMapa(&jogoGatinho, chao);
            Vector2 posicaoGatoTela = {
                jogoGatinho.colunaJ * (chao.width * escalaMapa),
                jogoGatinho.linhaJ * (chao.height * escalaMapa)};
            DrawTextureEx(gatinhoImg, posicaoGatoTela, 0.0f, escalaMapa, WHITE);

            jogando();
            if (jogoGatinho.mensagem[0] != '\0')
            {
                int yMensagem = tamanhoJogo(&jogoGatinho, chao) + 5;
                DrawText(jogoGatinho.mensagem, 20, yMensagem, 20, RED);
            }
            desenhaAspectos(&jogoGatinho, chao);
            break;

        case GAMEOVER:
            gameover(&jogoGatinho, chao);
            break;

        case VITORIA:
            vitoria(&jogoGatinho, chao);
            break;

        case DESISTENCIA:
            desistencia(&jogoGatinho, chao);
            break;
        }
        // DrawTextureEx(gato.playerImg, gato.posicao, 0.0f, 3.0f, WHITE); // void DrawTextureEx(Texture2D texture, Vector2 position, float rotation, float scale, Color tint);
        EndDrawing();
    }

    UnloadTexture(chao);
    UnloadTexture(gatinhoImg);
    UnloadTexture(bruxinha);
    UnloadTexture(parede);
    UnloadTexture(saida);
    UnloadTexture(petisco);
    UnloadTexture(armadilha);

    CloseWindow(); // fecha a janela
    return 0;
}