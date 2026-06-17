// Implementacao do inimigo Virus.
#include "Virus.hpp"

// Virus: velocidade 145, vida 1 e vale 4 pontos.
Virus::Virus(Texture2D *texture, Vector2 startPosition)
    : Enemy(texture, startPosition, 145.0f, 1, 4)
{
}
