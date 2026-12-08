#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "jogo.h"

#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_BUFFER (MAX_COLUNAS + 2)

// usar DrawTextureEx pra desenhar (incluindo chao e parede) e colocar a ampliação como 3.0f (aumentar 3x a imagem)
// se precisar ver o tamanho do mapa e etc, considerar que a largura de cada bloco é chao.width*3 (pq foi ampliada 3x)

/*
ex:
##########################
#P..#.........R.....#....#
#A....AC#..#..#........###
#.#E.......#..A..C.##....#
#....#####R....##......#S#
##########################
  se v[i][j] for #, desenha um bloco de parede
  se v[i][j] for ., desenha um caminho livre
  entendi assim
  tudo que é coletável vira um caminho livre depois, então ja começa como livre
  tem a função DrawRectangle, mas não sei o tamanho
  aí se o bloco tem algum item, desenhar no mesmo laço mas depois de desenhar o caminho livre
*/

int carregarMapa(const char *ArquivoMapa, Jogo *j)
{

  char linha[TAM_BUFFER];

  FILE *arquivo = fopen(ArquivoMapa, "r");

  if (arquivo == NULL)
  {
    printf("Erro: não foi possível abrir o arquivo\n");
    return 0; // erro para abrir o arquivo
  }

  // le as duas primeiras linhas do mapa.txt
  fscanf(arquivo, "%d %d", &j->linhas, &j->colunas);
  fscanf(arquivo, "%d %d", &j->energia, &j->minimoCristais);

  fgets(linha, sizeof(linha), arquivo); // limpa a quebra de linha

  // le o mapa
  for (int i = 0; i < j->linhas; i++)
  {
    if (fgets(j->mapa[i], sizeof(j->mapa[i]), arquivo) != NULL)
    {
      j->mapa[i][strcspn(j->mapa[i], "\r\n")] = '\0'; // limpa quebra de linha
    }
    else
    {
      printf("Erro ao ler a linha %d do mapa", i);
      fclose(arquivo);
      return 0;
    }
  }

  fclose(arquivo);

  // procura no mapa a posição do gatinho(P)
  int encontrouP = 0;
  for (int i = 0; i < j->linhas; i++)
  {
    for (int k = 0; k < j->colunas; k++)
    {
      if (j->mapa[i][k] == 'P')
      {
        j->linhaJ = i;
        j->colunaJ = k;
        j->mapa[i][k] = '.'; // vira caminho livre
        encontrouP = 1;
        break;
      }
    }
    if (encontrouP)
      break;
  }

  return 1;
}

void desenhaMapa(Jogo *jogo, Texture2D parede, Texture2D petisco, Texture2D saida, Texture2D madeira, Texture2D chao, Texture2D bruxinha, Texture2D armadilha, Texture2D eventoImg)
{
  for (int i = 0; i < jogo->linhas; i++)
  {
    for (int j = 0; j < jogo->colunas; j++)
    {

      // Calcula a posição (X, Y) na tela baseada no tamanho do bloco
      // (Exemplo considerando blocos de 32 pixels multiplicados por uma escala de 2.0f ou 3.0f)
      float posX = j * (chao.width * 2.0f);
      float posY = i * (chao.height * 2.0f);

      // Desenha o chão em todas as posições de caminho livre '.'
      if (jogo->mapa[i][j] == '.')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE); // ver se é viável depois fazer uma troca com o srand de gerar o chao1 ou o chao2 depedendo se o n for par ou ímpar p n ficar tao repetitivo, ou cpa q deixar o chao diferente p fase diferentes
      }
      // Desenha a parede se o caractere for '#'
      else if (jogo->mapa[i][j] == '#')
      {
        DrawTextureEx(parede, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
      }
      else if (jogo->mapa[i][j] == 'R')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
        DrawTextureEx(petisco, (Vector2){posX, posY}, 0.0f, 1.0f, WHITE);
      }
      else if (jogo->mapa[i][j] == 'S')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
        DrawTextureEx(saida, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
        DrawTextureEx(bruxinha, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
      }
      else if (jogo->mapa[i][j] == 'C')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
        DrawTextureEx(madeira, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
      }
      else if (jogo->mapa[i][j] == 'A')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
        DrawTextureEx(armadilha, (Vector2){posX, posY}, 0.0f, 1.0f, WHITE);
      }
      else if (jogo->mapa[i][j] == 'E')
      {
        DrawTextureEx(eventoImg, (Vector2){posX, posY}, 0.0f, 2.0f, WHITE);
      }
    }
  }
}

void processarCasa(Jogo *j); /* cristal/evento; atualiza mensagem */
int chegouNaSaida(Jogo *j);  // se a posição do gato coincidir com a posição fixada da bruxa em cada nível?