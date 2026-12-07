#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "jogo.h"
#define EVENTO "Teclas trocadas. Boa sorte!"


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

void teclaTrocada(Jogo *jogo){
  char direcao = '\0';

  if(IsKeyPressed(KEY_W)){
    direcao = jogo->teclas_invertidas ? 'S' : 'W';
  }else if (IsKeyPressed(KEY_S)){
    direcao = jogo->teclas_invertidas ? 'W' : 'S';
  }else if (IsKeyPressed(KEY_A)){
    direcao = jogo->teclas_invertidas ? 'D' : 'A';
  }else if (IsKeyPressed(KEY_D)){
    direcao = jogo->teclas_invertidas ? 'A' : 'D';
  }

  if (direcao != '\0')
    movimento(jogo, direcao);
}

void ativaEvento(Jogo *jogo){
  jogo->teclas_invertidas = 1;
  strcpy(jogo->mensagem, EVENTO);
}
