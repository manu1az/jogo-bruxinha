// aqui tem função de TODOS os casos, em vez de ter vários "player.h", "jogo.h". depois eu copio e colo todos os h aqui
#include <stdio.h>
#include "raylib.h"

#ifndef JOGO_H
#define JOGO_H
#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_MSG 80

#define LARGURA_TELA 1535
#define ALTURA_TELA 700


/* resultado da partida */
/*
#define EM_ANDAMENTO 0
#define VITORIA 1
#define DERROTA 2
#define DESISTENCIA 3*/
typedef struct
{
    char mapa[MAX_LINHAS][MAX_COLUNAS];
    int linhas, colunas; /* dimensoes lidas do arquivo */
    int linhaJ, colunaJ; /* posicao atual do jogador */
    int energia;         /* energia inicial vem do arquivo */
    int minimoCristais;  /* lido do arquivo */
    int cristais, turnos;
    char mensagem[TAM_MSG]; /* ultima mensagem mostrada na tela */
    char erroMapa[TAM_MSG];
    int teclas_invertidas;
} Jogo;

/* mapa.c */
int carregarMapa(const char *nomeArquivo, Jogo *j); /* 1 = ok, 0 = erro */

int tamanhoJogo(Jogo *j, Texture chao);
void menu();
void jogando();
void gameover(Jogo *j, Texture chao);
void desenhaAspectos(Jogo *j, Texture chao);
void vitoria(Jogo *j, Texture2D chao);
void desistencia(Jogo *j, Texture2D chao);


void painel();


typedef enum
{
    MENU,
    JOGO,
    GAMEOVER,
    VITORIA,
    DESISTENCIA
} TelaAtual;

int verificarMapa(Jogo *jogo);
void desenhaMapa(Jogo *jogo, Texture2D parede, Texture2D petisco, Texture2D saida, Texture2D madeira, Texture2D chao, Texture2D bruxinha, Texture2D armadilha, Texture2D eventoImg);
float calculaEscalaMapa(Jogo *jogo, Texture2D chao);
void movimento(Jogo *j, char c);
void movTecla(Jogo *jogo);
int movimentoValido(Jogo *jogo, char c);
void interacao(Jogo *j, char c);
void teclaTrocada(Jogo *jogo);
void ativaEvento(Jogo *jogo);

//eventos.c
void fimJogo(Jogo *j, TelaAtual *tela);
void reiniciar(Jogo *j);

#endif



