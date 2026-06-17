#ifndef PRINTER_MONSTER_HPP
#define PRINTER_MONSTER_HPP

// Impressora corrompida tambem e um tipo de Enemy.
#include "Enemy.hpp"

// Inimigo mais resistente: precisa de 2 tiros e vale mais pontos.
class PrinterMonster : public Enemy
{
public:
    // Define os valores especificos da impressora.
    PrinterMonster(Texture2D *texture, Vector2 startPosition);
};

#endif
