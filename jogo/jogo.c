#include <stdio.h>
#include "player.h"
#include "raylib.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()
#define TECLAS "Pressione W, A, S, D para se mover"


void MENU(void){
  DrawText("Cade o meu gatinho?", LARGURA_TELA/2 - MeasureText(NOME_JOGO, 20), ALTURA_TELA/2 - 30, 20, BLACK); // teste
  DrawText(NOME_JOGO, LARGURA_TELA/2 - MeasureText(NOME_JOGO, 20), ALTURA_TELA/2, 50, WHITE);
}
