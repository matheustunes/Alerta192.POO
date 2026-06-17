// Inclui a classe principal que controla todo o jogo.
#include "Game.hpp"

int main()
{
    // Cria o objeto do jogo.
    Game game;

    // Inicia o loop principal: atualizar, desenhar e manter a janela aberta.
    game.Run();

    // Retorna 0 para indicar que o programa terminou corretamente.
    return 0;
}
