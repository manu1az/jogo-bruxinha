#include <stdio.h>
#include "raylib.h"

typedef struct
{
  float posX;
  float posy;
  int vida;
  Texture2D playerImg;
} Player;

typedef struct
{
  int petiscos; // recuperacao
  int madeira;  // cristais; oq eu precisa ser coletado p ganhar - nao precisa ser madeirakkkk
} Itens;        // trocar o nome sla oq pôr

void movimento(char c, *posX, *posY)
{
  switch (c)
  {
  case 'W':
  case 'w':
    *posY + 1;
    break;
  case 'S':
  case 's':
    *posY - 1;
    break;
  case 'D':
  case 'd':
    *posX - 1; // lembro do eder falando algo q o negocio era ao contrario dps confiro
    break;
  case 'A':
  case 'a':
    *posX + 1;
    break;
  }

  return 0;
}
