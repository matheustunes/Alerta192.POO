// Implementacao da impressora corrompida.
#include "PrinterMonster.hpp"

// Impressora: velocidade 115, vida 2 e vale 10 pontos.
PrinterMonster::PrinterMonster(Texture2D *texture, Vector2 startPosition)
    : Enemy(texture, startPosition, 115.0f, 2, 10)
{
}
