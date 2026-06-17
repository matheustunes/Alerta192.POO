// Implementacao da classe base dos inimigos.
#include "Enemy.hpp"

namespace
{
// Tamanho padrao para desenhar os inimigos, independente do tamanho da imagem.
constexpr float EnemyWidth = 76.0f;
constexpr float EnemyHeight = 76.0f;
}

// Construtor base usado por Virus e PrinterMonster.
Enemy::Enemy(Texture2D *texture, Vector2 startPosition, float moveSpeed, int health, int scoreValue)
    : texture(texture),
      position(startPosition),
      speed(moveSpeed),
      hp(health),
      points(scoreValue),
      active(true)
{
}

// Move o inimigo da direita para a esquerda.
void Enemy::Update(float deltaTime)
{
    position.x -= speed * deltaTime;

    // Quando sai totalmente pela esquerda, fica inativo para ser removido.
    if (position.x + EnemyWidth < 0)
    {
        active = false;
    }
}

// Desenha o inimigo se ele estiver vivo e ativo.
void Enemy::Draw() const
{
    if (!active || hp <= 0)
    {
        return;
    }

    // DrawTexturePro permite redimensionar a imagem para o tamanho do jogo.
    DrawTexturePro(
        *texture,
        Rectangle{0.0f, 0.0f, static_cast<float>(texture->width), static_cast<float>(texture->height)},
        Rectangle{position.x, position.y, EnemyWidth, EnemyHeight},
        Vector2{0.0f, 0.0f},
        0.0f,
        WHITE);
}

// Aplica dano e desativa o inimigo quando a vida chega a zero.
void Enemy::TakeDamage(int damage)
{
    hp -= damage;

    if (hp <= 0)
    {
        active = false;
    }
}

// Retorna uma hitbox menor que a imagem para colisao mais justa.
Rectangle Enemy::GetRect() const
{
    // Hitbox um pouco menor que a arte para a colisao parecer justa.
    return Rectangle{
        position.x + EnemyWidth * 0.15f,
        position.y + EnemyHeight * 0.15f,
        EnemyWidth * 0.70f,
        EnemyHeight * 0.70f};
}

// Verifica se a vida ainda e maior que zero.
bool Enemy::IsAlive() const
{
    return hp > 0;
}

// Verifica se o inimigo ainda deve ficar na lista.
bool Enemy::IsActive() const
{
    return active;
}

// Retorna quantos pontos o jogador ganha ao derrotar esse inimigo.
int Enemy::GetScoreValue() const
{
    return points;
}
