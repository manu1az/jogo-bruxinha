#include <stdio.h>
#include "raylib.h"

typedef struct bbb
{
  Vector2 posicao;
  int energia;
  Texture2D playerImg;
}Player;

void movimento(char c, Vector2 *posicao);