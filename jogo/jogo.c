#include <stdio.h>
#include "player.h"
#include "raylib.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define FRASE "Cade o meu gatinho?"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()
#define TECLAS "Pressione W, A, S, D para se mover"

void menu(void)
{
  DrawText(FRASE, LARGURA_TELA / 2 - MeasureText(FRASE, 20) / 2, ALTURA_TELA / 2 - 30, 20, BLACK);
  DrawText(NOME_JOGO, LARGURA_TELA / 2 - MeasureText(NOME_JOGO, 50) / 2, ALTURA_TELA / 2, 50, WHITE); 
  return;
}

void jogando(void)
{

  return;
}


