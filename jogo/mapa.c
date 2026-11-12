#include <stdio.h>
#include <string.h>
#include "player.h"
#include "raylib.h"
#include "jogo.h"

#define MAX_LINHAS 20
#define MAX_COLUNAS 40
#define TAM_BUFFER (MAX_COLUNAS + 2)
//PERGUNTAS
// precisa ter uma tela diferente para desistecia vs perdeu

// usar DrawTextureEx pra desenhar (incluindo chao e parede) e colocar a ampliação como 3.0f (aumentar 3x a imagem)
//se precisar ver o tamanho do mapa e etc, considerar que a largura de cada bloco é chao.width*3 (pq foi ampliada 3x)

/*
ex: 
##########################
#P..#.........R.....#....#
#A....AC#..#..#........###
#.#E.......#..A..C.##....#
#....#####R....##......#S#
##########################
  se v[i][j] for #, desenha um bloco de parede
  se v[i][j] for ., desenha um caminho livre
  entendi assim
  tudo que é coletável vira um caminho livre depois, então ja começa como livre
  tem a função DrawRectangle, mas não sei o tamanho
  aí se o bloco tem algum item, desenhar no mesmo laço mas depois de desenhar o caminho livre
*/

int carregarMapa(const char *nomeArquivo, Jogo *j){

  char linha[TAM_BUFFER];

  FILE *arquivo = fopen(nomeArquivo, "r");

  if (arquivo == NULL){
    printf("Erro: não foi possível abrir o arquivo\n");
    return 0; // erro para abrir o arquivo
  }

    //le as duas primeiras linhas do mapa.txt
  fscanf(arquivo, "%d %d", &j->linhas, &j->colunas);
  fscanf(arquivo, "%d %d", &j->energia, &j->minimoCristais);

  fgets(linha, sizeof(linha), arquivo); //limpa a quebra de linha

  // le o mapa
  for(int i=0; i < j->linhas; i++){
    if (fgets(j->mapa[i], sizeof(j->mapa[i]), arquivo) != NULL){
      j->mapa[i][strcspn(j->mapa[i], "\r\n")] = '\0'; //limpa quebra de linha
    }else {
      printf("Erro ao ler a linha %d do mapa", i);
      fclose(arquivo);
      return 0;
    }

  }

  fclose(arquivo);
  
  //procura no mapa a posição do gatinho(P)
  int encontrouP = 0;
  for (int i=0; i < j->linhas; i++){
    for (int k=0; k < j->colunas; k++){
      if (j->mapa[i][k] == 'P'){
        j->linhaJ = i;
        j->colunaJ = k;
        j->mapa[i][k] = '.'; //vira caminho livre
        encontrouP = 1;
        break;
      }
    }
    if (encontrouP) break;
  }

  return 1;
}
