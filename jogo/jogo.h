// aqui tem função de TODOS os casos, em vez de ter vários "player.h", "jogo.h". depois eu copio e colo todos os h aqui
#include <stdio.h>
#include "raylib.h"

#ifndef JOGO_H
#define JOGO_H
#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_MSG 80

#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()

/*
typedef struct {
    int r;
    int g;
    int b;
} Cor;

Cores[2] =  
*/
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
    int teclas_invertidas;
} Jogo;

/* mapa.c */
int carregarMapa(const char *nomeArquivo, Jogo *j); /* 1 = ok, 0 = erro */
int telaCabe(Jogo *j);                              /* ncurses: 1 se mapa + painel cabem */
//void desenharJogo(Jogo *j);
//int movimentoValido(Jogo *j, int comando); ta la ebaixo o q eu usei

/* jogador.c */
//void moverJogador(int *linha, int *coluna, int comando); //usei movimento() em vez dessa

/* eventos.c */
void processarCasa(Jogo *j); /* cristal/evento; atualiza mensagem */
int chegouNaSaida(Jogo *j);  // se a posição do gato coincidir com a posição fixada da bruxa em cada nível?
int mostrarFimDeJogo(Jogo *j, int resultado);

// provavelmente vou repetir algo, mas nao consigo seguir o raciocinio ja pronto do sor ent vou criar eu mesma

void menu();
void jogando();
void gameover(void);
void desenhaAspectos(Jogo *j);
void vitoria();
void desistencia();


typedef struct
{
    int petiscos; // recuperacao
    int madeira;  // cristais; oq eu precisa ser coletado p ganhar - nao precisa ser madeirakkkk
} Itens;          // trocar o nome sla oq pôr

void painel();


typedef enum
{
    MENU,
    JOGO,
    GAMEOVER,
    VITORIA,
    DESISTENCIA
} TelaAtual;


void desenhaMapa(Jogo *jogo, Texture2D parede, Texture2D petisco, Texture2D saida, Texture2D madeira, Texture2D chao, Texture2D bruxinha, Texture2D armadilha);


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



