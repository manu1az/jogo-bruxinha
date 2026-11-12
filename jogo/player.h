#include <stdio.h>
#include "raylib.h"

typedef struct bbb
{
  Vector2 posicao;
  int vida;
  Texture2D playerImg;
}Player;

void movimento(char c, Vector2 *posicao);