// Implementacao da classe Bullet.
#include "Bullet.hpp"

// Construtor: cria o tiro na posicao recebida, com velocidade alta e ativo.
Bullet::Bullet(Vector2 startPosition)
    : position(startPosition), speed(720.0f), active(true)
{
}

// Atualiza a posicao do tiro a cada frame.
void Bullet::Update(float deltaTime)
{
    // Move o tiro para a direita usando deltaTime para manter velocidade estavel.
    position.x += speed * deltaTime;

    // Se sair da tela, marca como inativo para ser removido.
    if (position.x > GetScreenWidth() + 20)
    {
        active = false;
    }
}

// Desenha o tiro somente se ele estiver ativo.
void Bullet::Draw() const
{
    if (!active)
    {
        return;
    }

    // O tiro e um pequeno retangulo amarelo arredondado.
    DrawRectangleRounded(GetRect(), 0.6f, 8, YELLOW);
}

// Retorna a hitbox do tiro para colisao.
Rectangle Bullet::GetRect() const
{
    return Rectangle{position.x, position.y, 18.0f, 6.0f};
}

// Informa se o tiro ainda deve existir.
bool Bullet::IsActive() const
{
    return active;
}

// Desativa o tiro quando bate em algo.
void Bullet::Deactivate()
{
    active = false;
}
