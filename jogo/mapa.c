#include <stdio.h>
#include "player.h"
#include "raylib.h"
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

