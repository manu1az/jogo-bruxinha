#include <stdio.h>
#include "raylib.h"
#include "jogo.h"


void fimJogo(Jogo *j, TelaAtual *tela){
  int x = j->linhaJ;
  int y = j->colunaJ;

  if(j->mapa[x][y] == 'S' && j->cristais >= j->minimoCristais){
    *tela = VITORIA;
  }else if(j->energia <= 0){
    *tela = GAMEOVER;
  }
  return;
}


// falta do EVENTO q sla oq vai ser