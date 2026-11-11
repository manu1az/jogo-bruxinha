#include "raylib.h"

#define NOME_JOGO "Jogo da Bruxinha"
#define LARGURA_TELA GetScreenWidth()
#define ALTURA_TELA GetScreenHeight()

int main(void) {
    InitWindow(LARGURA_TELA, ALTURA_TELA, NOME_JOGO);
    
    // Loop principal do jogo
    while (!WindowShouldClose()) { //enquanto a página nao fecha
        BeginDrawing();
            ClearBackground(PINK); // Pinta o fundo de branco
            DrawText("Cade o meu gatinho?", 190, 200, 20, WHITE);
        EndDrawing();
    }
    // Fecha a janela e libera a memória
    CloseWindow(); 
    return 0;
}