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


void teclaTrocada(Jogo *jogo){
  char direcao = '\0'; //sinaliza que nenhuma tecla de movimento valida foi pressionada

  if (IsKeyPressed(KEY_W))
  {
    if (jogo->teclas_invertidas) //se for diferente de 0 recebe 'S' senao recebe 'W'
    {
      direcao = 'S';
    }
    else
    {
      direcao = 'W';
    }
  }
  else if (IsKeyPressed(KEY_S))
  {
    if (jogo->teclas_invertidas)
    {
      direcao = 'W';
    }
    else
    {
      direcao = 'S';
    }
  }
  else if (IsKeyPressed(KEY_A))
  {
    if (jogo->teclas_invertidas)
    {
      direcao = 'D';
    }
    else
    {
      direcao = 'A';
    }
  }
  else if (IsKeyPressed(KEY_D))
  {
    if (jogo->teclas_invertidas)
    {
      direcao = 'A';
    }
    else
    {
      direcao = 'D';
    }
  }

  if (direcao != '\0')
    movimento(jogo, direcao);
}

void ativaEvento(Jogo *jogo){
  jogo->teclas_invertidas = 1;
  strcpy(jogo->mensagem, EVENTO);
}
