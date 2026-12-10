# jogo-bruxinha
Manuela Brandolt Lazzari (600717) e Júlia Menegassi (619695)

Nesse jogo, o player é o gato preto que tem que encontrar sua dona, a bruxa.
Para iniciar o jogo, pressione ENTER quando estiver no menu ou apenas clique na tela.
As teclas para se mover são WASD. Para desistir durante o jogo, pressione "Q" ou "q". 
Na tela de "Você perdeu!" ou "Você desistiu!", pressione "r" ou "R" para voltar à tela inicial e poder tentar novamente.
Você deve coletar o mínimo de madeiras para poder concluir o jogo vitorioso. Ademais, deve chegar à saída com 0+ de energia. Para aumentar sua energia, colete os petiscos espalhados pelo mapa.


Interace: Raylib
comando de compilação windows:
gcc main.c player.c mapa.c jogo.c eventos.c -o jogo_gato.exe -std=c11 -Wall -Wextra -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
.\jogo_gato.exe

Teclas: W, A, S, D ou w, a, s, d
- L: fecha
- Q: desiste
- R: voltar ao menu
(as teclas podem ser usadas nos momentos em que seus respectivos textos aparecem no jogo)
- Evento da dupla 'E': inverte das teclas: S sobe, W desce, D vai para a esquerda, A vai para a direita;
- Cobra 'A': diminui a energia em 1
- Petisco 'R': aumenta a energia em 1
- Mapa carregado do arquivo "mapa.txt" ou "mapa2.txt"
"mapaErro.txt" é mapa exemplar de um com erro, para teste


- tela com tamanho mínimo pode ser usado com o mapa.txt, mapa2.txt requer tamanho de tela maior.
para mapa.txt:
- Largura: 1500
- Altura: 550

Testes (casos em ordem do enunciado, com exceção do exclusivo para ncurses):
- mapa aparece após dar clique ou ENTER no menu;
- se colocar como mapa um arquivo que não existe, mostra a mensagem de erro na tela do menu;
- mostra a mensagem de erro na tela do menu;
- mensagem de aviso de movimento inválido ao bater contra a parede;
- mensagem de aviso de movimento inválido ao bater contra a parede;
- aumenta a quantidade de madeira (cristal adptado para o jogo), vira chão vazio depois;
- aumenta energia, imagem do petisco some e vira chão vazio;
- armadilha é a cobra, e diminui em 1 a energia do jogador;
- as imagens dos eventos somem, porque foi transformado em "." na matriz de mapa;
- não aparece informação nenhuma; partida continua normalmente;
- muda a tela para a tela de vitória;
- muda a tela para a tela de perda;
- muda a tela para tela de desistência (ao clicar Q/q);
- telas com opção de jogar novamente (r/R) (volta ao menu inicial) ou fechar o jogo (l/L de leave);


Divisão de responsabilidades: Não houve separação definida. Manuela Lazzari fez as artes. Funções foram feitas e detalhadas por ambas partes da dupla. Funções e implementações do evento especial da dupla feitas totalmente pela Júlia, funções de telas feitas totalmente pela Manuela.


Caminho de vitória versão mapa.txt:
2x para direita, 1x para baixo, 3x para direita, 1x para cima, 9x para direita, 2x para baixo, 1x para direita, 1x para baixo, 4x para direita, 1x para cima, 2x para direita, 1x para baixo. Deve encerrar com 6 de energia, e 28 de turnos.

Caminho de vitória versão mapa2.txt: 
4x para a direita, 2x para baixo, 6x para direita, 2x para baixo, 2x para direita, 2x para cima, 4x para direita, 2x para baixo, 1x para esquerda, 2x para baixo, 5x para a direita, 2 vezes para cima. Deve encerrar com 4 de energia e 34 de turnos.


