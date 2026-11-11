#include <stdio.h>
#include "raylib.h"

typedef struct
{
  Vector2 posicao;
  int vida;
  Texture2D playerImg;
} Player;

typedef struct
{
  int petiscos; // recuperacao
  int madeira;  // cristais; oq eu precisa ser coletado p ganhar - nao precisa ser madeirakkkk
} Itens;        // trocar o nome sla oq pôr

void movimento(char c, Vector2 *posicao)
{
  switch (c)
  {
  case 'W':
  case 'w':
    posicao->y -= 1; // Sobe (aproxima do 0)
    break;
  case 'S':
  case 's':
    posicao->y += 1; // Desce (afasta do 0)
    break;
  case 'D':
  case 'd':
    posicao->x += 1; // Direita
    break;
  case 'A':
  case 'a':
    posicao->x -= 1; // Esquerda
    break;
  }
}
