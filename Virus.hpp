#ifndef VIRUS_HPP
#define VIRUS_HPP

// Virus reaproveita comportamento da classe base Enemy.
#include "Enemy.hpp"

// Inimigo simples: lento, morre com 1 tiro e vale poucos pontos.
class Virus : public Enemy
{
public:
    // Define os valores especificos do virus.
    Virus(Texture2D *texture, Vector2 startPosition);
};

#endif
