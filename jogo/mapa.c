#include <stdio.h>
#include <string.h>
#include <math.h>
#include "raylib.h"
#include "jogo.h"

#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_BUFFER (MAX_COLUNAS + 2)

// usar DrawTextureEx pra desenhar (incluindo chao e parede) e colocar a ampliação como 3.0f (aumentar 3x a imagem)
// se precisar ver o tamanho do mapa e etc, considerar que a largura de cada bloco é chao.width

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
  j->erroMapa[0] = '\0';

  FILE *arquivo = fopen(ArquivoMapa, "r");

  if (arquivo == NULL)
  {
    printf("Erro: não foi possível abrir o arquivo\n");
    snprintf(j->erroMapa, sizeof(j->erroMapa), "Nao foi possivel abrir o mapa");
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
      snprintf(j->erroMapa, sizeof(j->erroMapa), "Erro ao ler o mapa");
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

  if (!verificarMapa(j))
  {
    // guarda a mensagem de que tem erro no mapa
    snprintf(j->erroMapa, sizeof(j->erroMapa), "Mapa errado. Altere o mapa para jogar");
    return 0;
  }
  return 1;
}

// com a matriz do mapa ja pronto, verifica se tem algum elemento fora do escopo escolhido e imprime um recado
int verificarMapa(Jogo *jogo)
{
  for (int i = 0; i < jogo->linhas; i++)
  {
    for (int j = 0; j < jogo->colunas; j++)
    {
      if (jogo->mapa[i][j] != 'P' &&
          jogo->mapa[i][j] != '.' &&
          jogo->mapa[i][j] != '#' &&
          jogo->mapa[i][j] != 'C' &&
          jogo->mapa[i][j] != 'R' &&
          jogo->mapa[i][j] != 'A' &&
          jogo->mapa[i][j] != 'E' && // basta que 1 seja falso para dar erro total
          jogo->mapa[i][j] != 'S')
      {
        printf("Erro: símbolo inválido '%c' na posição (%d, %d) do mapa\n",
               jogo->mapa[i][j], i + 1, j + 1);
        return 0;
      }
    }
  }
  return 1;
}

void desenhaMapa(Jogo *jogo, Texture2D parede, Texture2D petisco, Texture2D saida, Texture2D madeira, Texture2D chao, Texture2D bruxinha, Texture2D armadilha, Texture2D eventoImg)
{
  float escala = calculaEscalaMapa(jogo, chao);

  for (int i = 0; i < jogo->linhas; i++)
  {
    for (int j = 0; j < jogo->colunas; j++)
    {

      // Calcula a posição (X, Y) na tela baseada no tamanho do bloco
      float posX = j * (chao.width * escala);
      float posY = i * (chao.height * escala);

      // Desenha o chão em todas as posições de caminho livre '.'
      if (jogo->mapa[i][j] == '.')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, escala, WHITE);
      }
      // Desenha a parede se o caractere for '#'
      else if (jogo->mapa[i][j] == '#')
      {
        DrawTextureEx(parede, (Vector2){posX, posY}, 0.0f, escala, WHITE);
      }
      else if (jogo->mapa[i][j] == 'R')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, escala, WHITE);
        DrawTextureEx(petisco, (Vector2){posX, posY}, 0.0f, escala / 2.0f, WHITE);
      }
      else if (jogo->mapa[i][j] == 'S')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, escala, WHITE);
        DrawTextureEx(saida, (Vector2){posX, posY}, 0.0f, escala, WHITE);
        DrawTextureEx(bruxinha, (Vector2){posX, posY}, 0.0f, escala, WHITE);
      }
      else if (jogo->mapa[i][j] == 'C')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, escala, WHITE);
        DrawTextureEx(madeira, (Vector2){posX, posY}, 0.0f, escala, WHITE);
      }
      else if (jogo->mapa[i][j] == 'A')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, escala, WHITE);
        DrawTextureEx(armadilha, (Vector2){posX, posY}, 0.0f, escala / 2.0f, WHITE);
      }
      else if (jogo->mapa[i][j] == 'E')
      {
        DrawTextureEx(chao, (Vector2){posX, posY}, 0.0f, escala, WHITE);
        DrawTextureEx(eventoImg, (Vector2){posX, posY}, 0.0f, escala, WHITE);
      }
    }
  }
}

float calculaEscalaMapa(Jogo *jogo, Texture2D chao)
{
  if (jogo->colunas <= 0 || jogo->linhas <= 0 || chao.width <= 0 || chao.height <= 0)
    return 1.0f;

  float escalaX = (float)LARGURA_TELA / (jogo->colunas * chao.width);
  float escalaY = (float)ALTURA_TELA / (jogo->linhas * chao.height);
  float escala;

  if (escalaX < escalaY)
  {
    escala = escalaX;
  }
  else
  {
    escala = escalaY;
  }
  return escala;
}