#ifndef BULLET_HPP
#define BULLET_HPP

// Raylib fornece Vector2, Rectangle e funcoes de desenho.
#include "raylib.h"

// Classe que representa um tiro disparado pelo jogador.
class Bullet
{
public:
    // Cria o tiro na posicao inicial.
    Bullet(Vector2 startPosition);

    // Move e desenha o tiro.
    void Update(float deltaTime);
    void Draw() const;

    // Dados usados por colisao e remocao.
    Rectangle GetRect() const;
    bool IsActive() const;
    void Deactivate();

private:
    // Posicao atual, velocidade horizontal e status do tiro.
    Vector2 position;
    float speed;
    bool active;
};

#endif
