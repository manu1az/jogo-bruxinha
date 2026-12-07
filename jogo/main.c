#include "raylib.h"
#include "jogo.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA 1535
#define ALTURA_TELA 800
#define TECLAS "Pressione W, A, S, D para se mover"
#define INX 200
#define INY 200

int main(void)
{

    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);

    Jogo jogoGatinho = {0};
    jogoGatinho.turnos = 0;
    jogoGatinho.cristais = 0;

    TelaAtual tela = MENU;

    Texture2D gatinhoImg = LoadTexture("gato.png");
    Texture2D bruxinha = LoadTexture("bruxinha.png");
    Texture2D chao = LoadTexture("chao.png"); // acho que o chao e a parede provavelmente nem vem na main, mas to testando
    Texture2D parede = LoadTexture("parede.png");
    Texture2D petisco = LoadTexture("petisco.png");
    Texture2D saida = LoadTexture("saida.png");
    Texture2D madeira = LoadTexture("madeira.png");
      Texture2D armadilha = LoadTexture("armadilha.png");

    while (!WindowShouldClose()) // loop principal
    {
        switch (tela)
        {
        case MENU:
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER) ||
                IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            {
                if (carregarMapa("mapa.txt", &jogoGatinho))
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
            break;
            // falta a funcao p ver se chegou ao bloco de algum item

        case GAMEOVER:
            if (IsKeyPressed(KEY_R))
                tela = MENU;
            break;

        case VITORIA:
            if (IsKeyPressed(KEY_R))
                tela = MENU;
            break;

        case DESISTENCIA:
            if (IsKeyPressed(KEY_R))
                tela = MENU;
            break;        
        }

        BeginDrawing();
        ClearBackground(DARKPURPLE); // RAYWHITE tambem é bonito

        switch (tela)
        {
        case MENU:
            menu();
            break;

        case JOGO:
            /*
                        for (int i = 0; i < jogoGatinho.linhas; i++)
                        {
                            for (int j = 0; j < jogoGatinho.colunas; j++)
                            {

                                // Calcula a posição (X, Y) na tela baseada no tamanho do bloco
                                // (Exemplo considerando blocos de 32 pixels multiplicados por uma escala de 2.0f ou 3.0f)
                                float posX = j * (chao.width * 2.0f);
                                float posY = i * (chao.height * 2.0f);

                                // Desenha o chão em todas as posições de caminho livre '.'
                                if (jogoGatinho.mapa[i][j] == '.')
                                {
                                    DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE); // ver se é viável depois fazer uma troca com o srand de gerar o chao1 ou o chao2 depedendo se o n for par ou ímpar p n ficar tao repetitivo, ou cpa q deixar o chao diferente p fase diferentes
                                }
                                // Desenha a parede se o caractere for '#'
                                else if (jogoGatinho.mapa[i][j] == '#')
                                {
                                    DrawTextureEx(parede, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
                                }
                                else if (jogoGatinho.mapa[i][j] == 'R')
                                {
                                    DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
                                    DrawTextureEx(petisco, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
                                }
                                else if (jogoGatinho.mapa[i][j] == 'S')
                                {
                                    DrawTextureEx(saida, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
                                }
                                else if (jogoGatinho.mapa[i][j] == 'C')
                                {
                                    DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
                                    DrawTextureEx(madeira, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
                                }
                            }
                        }*/
            desenhaMapa(&jogoGatinho, parede, petisco, saida, madeira, chao, bruxinha, armadilha);
            // 2. Desenha o gato na posição correta que veio do mapa (linhaJ e colunaJ)
            // Convertemos a linha/coluna da matriz para pixels na tela:
            Vector2 posicaoGatoTela = {
                jogoGatinho.colunaJ * (chao.width * 2.0f),
                jogoGatinho.linhaJ * (chao.height * 2.0f)};
            DrawTextureEx(gatinhoImg, posicaoGatoTela, 0.0f, 2.0f, WHITE);
            /*
            // daqui
            DrawTextureEx(parede, (Vector2){INX, INY + chao.height * 3}, 0.0f, 3.0f, WHITE);
            DrawTextureEx(chao, gato.posicao, 0.0f, 3.0f, WHITE);
            int x = gato.posicao.x + chao.width * 3; // 3  vezes maior por causa do 3.0f da imagem desenhada
            DrawTextureEx(chao, (Vector2){x, gato.posicao.y}, 0.0f, 3.0f, WHITE);
            DrawTextureEx(gato.playerImg, gato.posicao, 0.0f, 3.0f, WHITE);
            DrawTextureEx(chao, (Vector2){400, 400}, 0.0f, 3.0f, WHITE);
            DrawTextureEx(bruxinha, (Vector2){400, 400}, 0.0f, 3.0f, WHITE); // esse 3.0f é a ampliação da imagem; sem ele fica muito pequeno
            // ate aqui é so teste pra ver como aparece na tela
            */
            jogando();
            if (jogoGatinho.mensagem[0] != '\0'){
                DrawText(jogoGatinho.mensagem, 20, 400, 20, YELLOW);
            }
            desenhaAspectos(&jogoGatinho);
            break;

        case GAMEOVER:
            gameover();
            break;

        case VITORIA:
                vitoria();
            break;

        case DESISTENCIA:
            desistencia();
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