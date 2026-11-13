#include <stdio.h>
#include "player.h"
#include "raylib.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define FRASE "Cade o meu gatinho?"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()
#define TECLAS "Pressione W, A, S, D para se mover.\nQ: desistir"
#define INICIAR "Pressione ENTER para iniciar o jogo"
#define HISTORIA "Ao cairem da vassoura, o gato e a bruxa se separaram. Ajude o gato a reencontrar sua dona.\nColete madeiras para reconstruir a vassoura e colete petiscos para se manter vivo!\n"
#define OVER "Você perdeu!"
#define FINAL "Talvez algum dia o gatinho encontre sua dona. Não foi dessa vez."
#define VOLTA "Aperte Q para voltar ao INICIO"

void menu(void)
{
  DrawText(FRASE, LARGURA_TELA / 2 - MeasureText(FRASE, 20) / 2, ALTURA_TELA / 2 - 30, 20, WHITE);
  DrawText(NOME_JOGO, LARGURA_TELA / 2 - MeasureText(NOME_JOGO, 50) / 2, ALTURA_TELA / 2, 50, YELLOW);
  DrawText(INICIAR, LARGURA_TELA /2 - MeasureText(INICIAR, 20) / 2, 30, 20, WHITE);
  DrawText(HISTORIA, LARGURA_TELA / 2 - MeasureText(HISTORIA, 20) /2, ALTURA_TELA/2 + 80, 20, WHITE);
  return;
}

void jogando()
{
  DrawText(TECLAS, 20, 30, 20, WHITE);
}

void gameover(void){
  DrawText(OVER, LARGURA_TELA / 2 - MeasureText(OVER, 50) / 2, ALTURA_TELA / 2, 50, YELLOW);
  DrawText(FINAL, LARGURA_TELA / 2 - MeasureText(FINAL, 20) / 2, ALTURA_TELA / 2 + 70, 20, YELLOW);
  DrawText(VOLTA, LARGURA_TELA / 2 - MeasureText(FINAL, 20) / 2, ALTURA_TELA / 2 + 100, 20, WHITE);
  return;
}

//tem q fzr a de vitoria tambem

void painel(){ //depois eu ajusto a posição; tudo depende do mapa
DrawText("PETISCOS: ", LARGURA_TELA / 2 - MeasureText("ENERGIA: ", 20) / 2, ALTURA_TELA / 2 + 100, 20, WHITE); //energia
DrawText("MADEIRAS: ", LARGURA_TELA / 2 - MeasureText("CRISTAIS: ", 20) / 2, ALTURA_TELA / 2 + 130, 20, WHITE); //cristais
DrawText("TURNOS: ", LARGURA_TELA / 2 - MeasureText("TURNOS: ", 20) / 2, ALTURA_TELA / 2 + 160, 20, WHITE);
  return;
}
