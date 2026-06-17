// Implementacao do boss final.
#include "Boss.hpp"

// raymath traz Clamp.
#include "raymath.h"

// cmath traz sqrt para calcular distancia.
#include <cmath>

namespace
{
// Tamanho visual do boss na tela.
constexpr float BossWidth = 168.0f;
constexpr float BossHeight = 135.0f;
}

// Construtor: boss comeca parado, sem textura e inativo.
Boss::Boss()
    : texture(nullptr), position{0.0f, 0.0f}, speed(82.0f), hp(28), active(false)
{
}

// Recebe a textura carregada no Game.
void Boss::SetTexture(Texture2D *newTexture)
{
    texture = newTexture;
}

// Faz o boss aparecer na fase final.
void Boss::Spawn()
{
    // Boss comeca com 28 pontos de vida para durar mais na apresentacao.
    hp = 28;

    // Marca como ativo para atualizar, desenhar e colidir.
    active = true;

    // Posiciona o boss na direita e centralizado verticalmente.
    if (texture)
    {
        position = Vector2{
            static_cast<float>(GetScreenWidth()) - BossWidth - 35.0f,
            static_cast<float>(GetScreenHeight()) * 0.5f - BossHeight * 0.5f};
    }
}

// Atualiza o boss para perseguir lentamente o jogador.
void Boss::Update(float deltaTime, Vector2 playerCenter)
{
    // Se o boss nao esta ativo ou sem textura, nao faz nada.
    if (!active || !texture)
    {
        return;
    }

    // Calcula o centro do boss.
    Vector2 bossCenter{
        position.x + BossWidth * 0.5f,
        position.y + BossHeight * 0.5f};

    // Vetor que aponta do boss ate o jogador.
    Vector2 direction{playerCenter.x - bossCenter.x, playerCenter.y - bossCenter.y};

    // Tamanho do vetor, usado para normalizar a direcao.
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

    // Se esta longe o suficiente, move em direcao ao player.
    if (length > 1.0f)
    {
        direction.x /= length;
        direction.y /= length;

        // Movimento usa deltaTime para manter velocidade estavel.
        position.x += direction.x * speed * deltaTime;
        position.y += direction.y * speed * deltaTime;
    }

    // Mantem o boss preso dentro da tela.
    position.x = Clamp(position.x, 0.0f, static_cast<float>(GetScreenWidth()) - BossWidth);
    position.y = Clamp(position.y, 0.0f, static_cast<float>(GetScreenHeight()) - BossHeight);
}

// Desenha o boss se ele estiver ativo.
void Boss::Draw() const
{
    if (active && texture)
    {
        // Desenha redimensionado para nao ficar gigante.
        DrawTexturePro(
            *texture,
            Rectangle{0.0f, 0.0f, static_cast<float>(texture->width), static_cast<float>(texture->height)},
            Rectangle{position.x, position.y, BossWidth, BossHeight},
            Vector2{0.0f, 0.0f},
            0.0f,
            WHITE);
    }
}

// Aplica dano no boss.
void Boss::TakeDamage(int damage)
{
    // Se nao esta ativo, nao pode tomar dano.
    if (!active)
    {
        return;
    }

    // Diminui a vida.
    hp -= damage;

    // Quando vida acaba, desativa o boss.
    if (hp <= 0)
    {
        hp = 0;
        active = false;
    }
}

// Retorna a hitbox do boss.
Rectangle Boss::GetRect() const
{
    // Hitbox minima se faltar textura.
    if (!texture)
    {
        return Rectangle{position.x, position.y, 1.0f, 1.0f};
    }

    // Hitbox menor que a imagem para deixar a colisao justa.
    return Rectangle{
        position.x + BossWidth * 0.12f,
        position.y + BossHeight * 0.12f,
        BossWidth * 0.76f,
        BossHeight * 0.76f};
}

// Vida atual do boss para mostrar no HUD.
int Boss::GetHP() const
{
    return hp;
}

// Indica se o boss esta ativo na tela.
bool Boss::IsActive() const
{
    return active;
}

// Indica se o boss morreu.
bool Boss::IsDead() const
{
    return hp <= 0;
}
