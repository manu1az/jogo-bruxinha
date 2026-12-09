#include <stdio.h>
#include "raylib.h"
#include "jogo.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define FRASE "Cade o meu gatinho?"
#define TECLAS "Pressione W, A, S, D para se mover.\nQ: desistir & L: sair"
#define INICIAR "Pressione ENTER ou clique para iniciar o jogo"
#define HISTORIA "Ao cairem da vassoura, o gato e a bruxa se separaram. Ajude o gato a reencontrar sua dona.\nColete madeiras para reconstruir a vassoura e colete petiscos para se manter vivo!\n"
#define OVER "Você perdeu!"
#define FINAL "Talvez algum dia o gatinho encontre sua dona. Não foi dessa vez."
#define VOLTA "Aperte R para voltar ao MENU e L para sair"
#define VIT "Você venceu! Parabéns!"
#define TEXT_VIT "Você conseguiu levar o gatinho de volta à bruxinha, sua dona, e coletou madeiras o suficiente para reconstruir a vassoura.\nEles poderão voltar para casa juntos agora."
#define DES "Você desistiu!"
#define TEXT_DES "Vai mesmo deixar de ajudar o gatinho?"
#define TEXT_RESUMO "desempenho:"

// funcoes de tela e menus

void menu(void)
{
  DrawText(FRASE, LARGURA_TELA / 2 - MeasureText(FRASE, 20) / 2, (ALTURA_TELA / 2) - 30, 20, WHITE);
  DrawText(NOME_JOGO, LARGURA_TELA / 2 - MeasureText(NOME_JOGO, 50) / 2, ALTURA_TELA / 2, 50, YELLOW);
  DrawText(INICIAR, LARGURA_TELA / 2 - MeasureText(INICIAR, 20) / 2, 30, 20, WHITE);
  DrawText(HISTORIA, LARGURA_TELA / 2 - MeasureText(HISTORIA, 20) / 2, ALTURA_TELA / 2 + 80, 20, WHITE);
  return;
}

void jogando()
{
  DrawText(TECLAS, 20, 10, 20, YELLOW);
}

void gameover(Jogo *j, Texture chao)
{

  //texto de gameover
  DrawText(OVER, LARGURA_TELA / 2 - MeasureText(OVER, 50) / 2, (ALTURA_TELA / 2) / 2, 50, YELLOW);
  DrawText(FINAL, LARGURA_TELA / 2 - MeasureText(FINAL, 20) / 2, ((ALTURA_TELA / 2) / 2) + 60, 20, YELLOW);
  DrawText(VOLTA, LARGURA_TELA / 2 - MeasureText(VOLTA, 20) / 2, ((ALTURA_TELA / 2) / 2) + 100, 20, WHITE);

  int alturaJogo = tamanhoJogo(j, chao);
  DrawText(TEXT_RESUMO, LARGURA_TELA / 2 - MeasureText(TEXT_RESUMO, 40) / 2, alturaJogo - 20, 40, DARKBLUE);
  desenhaAspectos(j, chao);

  return;
}

// tem q fzr a de vitoria tambem
void vitoria(Jogo *j, Texture2D chao)
{
  DrawText(VIT, LARGURA_TELA / 2 - MeasureText(VIT, 50) / 2, (ALTURA_TELA / 2) / 2, 50, YELLOW);
  DrawText(TEXT_VIT, LARGURA_TELA / 2 - MeasureText(TEXT_VIT, 20) / 2,  ((ALTURA_TELA / 2) / 2) + 60, 20, YELLOW);
  DrawText(VOLTA, LARGURA_TELA / 2 - MeasureText(VOLTA, 20) / 2, ((ALTURA_TELA / 2) / 2) + 120, 20, WHITE);

  //int alturaJogo = tamanhoJogo(j, chao);
  //DrawText(TEXT_RESUMO, LARGURA_TELA / 2 - MeasureText(TEXT_RESUMO, 40) / 2, alturaJogo - 20, 40, DARKBLUE);
  //mostra como acabou
  desenhaAspectos(j, chao);
  return;
}

void desistencia(Jogo *j, Texture2D chao)
{
  //texto de desistencia
  DrawText(DES, LARGURA_TELA / 2 - MeasureText(DES, 50) / 2, (ALTURA_TELA / 2) / 2, 50, YELLOW);
  DrawText(TEXT_DES, LARGURA_TELA / 2 - MeasureText(TEXT_DES, 20) / 2, ((ALTURA_TELA / 2) / 2) + 60, 20, YELLOW);
  DrawText(VOLTA, LARGURA_TELA / 2 - MeasureText(VOLTA, 20) / 2, ((ALTURA_TELA / 2) / 2) + 80, 20, WHITE);

  int alturaJogo = tamanhoJogo(j, chao);
  DrawText(TEXT_RESUMO, LARGURA_TELA / 2 - MeasureText(TEXT_RESUMO, 40) / 2, alturaJogo - 20, 40, DARKBLUE);
  //mostra como acabou
  desenhaAspectos(j, chao);

  return;
}

int tamanhoJogo(Jogo *j, Texture chao){
  int alturaY;
  int linhasMapa = j->linhas;
  alturaY = linhasMapa * (chao.height * 2.0f);
  return alturaY;
}

void desenhaAspectos(Jogo *j, Texture chao)
{
  //pra se adaptar a mapas diferentes, calcula-se a altura do texto com base na quantidade de linhas do mapa lido
  int alturaY = tamanhoJogo(j, chao); 
  DrawText(TextFormat("ENERGIA: %d", j->energia), LARGURA_TELA / 2 - MeasureText("ENERGIA: XX", 40) / 2, alturaY + 50, 40, YELLOW);                          // energia
  DrawText(TextFormat("MADEIRA: %d/%d", j->cristais, j->minimoCristais), LARGURA_TELA / 2 - MeasureText("MADEIRA: X/X", 40) / 2, alturaY + 90, 40, YELLOW); // cristais
  DrawText(TextFormat("TURNOS: %d", j->turnos), LARGURA_TELA / 2 - MeasureText("TURNOS: XX", 40) / 2, alturaY + 130, 40, YELLOW);
  return;
}

void reiniciar(Jogo *j)
{
  j->cristais = 0;
  j->turnos = 0;
  j->mensagem[0] = '\0';
  j->teclas_invertidas = 0;
}
