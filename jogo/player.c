#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "jogo.h"
#define PAREDE "Movimento invalido!"

// funções de movimento do personagem

void movimento(Jogo *j, char c)
{
  if (strcmp(j->mensagem, PAREDE) == 0) //verifica se a mensagem atual é "movimento invalido"
    j->mensagem[0] = '\0'; //some a mensagem assim que o jogador tenta outro movimento

  if (movimentoValido(j, c) == 1)
  {
    interacao(j, c);

    if (c == 'W')
      j->linhaJ--;
    else if (c == 'A')
      j->colunaJ--;
    else if (c == 'S')
      j->linhaJ++;
    else if (c == 'D')
      j->colunaJ++;

    j->energia--;
    j->turnos++;
  }
}

int movimentoValido(Jogo *jogo, char c) // valida se nao bateu contra parede
{
  int linhaProx = jogo->linhaJ;
  int colunaProx = jogo->colunaJ;

  if (c == 'W')
    linhaProx--;
  else if (c == 'A')
    colunaProx--;
  else if (c == 'S')
    linhaProx++;
  else if (c == 'D')
    colunaProx++;

  if (jogo->mapa[linhaProx][colunaProx] == '#' || linhaProx < 0 || linhaProx > ((jogo->linhas) - 1)|| colunaProx < 0 || colunaProx > jogo->colunas - 1)
  {
    strcpy(jogo->mensagem, PAREDE); //mensagem de movimento invalido
    return 0;
  }

  return 1;
}

void movTecla(Jogo *jogo)
{
  if (IsKeyPressed(KEY_W))
    movimento(jogo, 'W');
  else if (IsKeyPressed(KEY_A))
    movimento(jogo, 'A');
  else if (IsKeyPressed(KEY_S))
    movimento(jogo, 'S');
  else if (IsKeyPressed(KEY_D))
    movimento(jogo, 'D');
}

// interacoes

void interacao(Jogo *jogo, char c) // valida se nao bateu contra parede
{
  int linhaProx = jogo->linhaJ;
  int colunaProx = jogo->colunaJ;

  if (c == 'W')
    linhaProx--;
  else if (c == 'A')
    colunaProx--;
  else if (c == 'S')
    linhaProx++;
  else if (c == 'D')
    colunaProx++;

  if (jogo->mapa[linhaProx][colunaProx] == 'R')
  {
    jogo->energia++;
    jogo->mapa[linhaProx][colunaProx] = '.';
  }

  if (jogo->mapa[linhaProx][colunaProx] == 'A')
  {
    if (jogo->energia > 0){
      jogo->energia--;
    }
      jogo->mapa[linhaProx][colunaProx] = '.';
  }

  if (jogo->mapa[linhaProx][colunaProx] == 'C')
  {
    jogo->cristais++;
    jogo->mapa[linhaProx][colunaProx] = '.';
  }

  if (jogo->mapa[linhaProx][colunaProx] == 'E')
  {
    ativaEvento(jogo);
    jogo->mapa[linhaProx][colunaProx] = '.';
  }

  if (jogo->mapa[linhaProx][colunaProx] == '#')
  {
    
  }

  return;
}
