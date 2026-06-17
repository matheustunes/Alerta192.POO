// Implementacao da classe Player.
#include "Player.hpp"

// raymath traz Vector2Normalize e Clamp.
#include "raymath.h"

namespace
{
// Tamanho usado para desenhar o player na tela.
constexpr float PlayerWidth = 82.0f;
constexpr float PlayerHeight = 82.0f;
}

// Construtor: define valores iniciais do jogador.
Player::Player()
    : texture(nullptr),
      position{80.0f, 300.0f},
      speed(310.0f),
      life(100),
      invincibilityTimer(0.0f),
      shootCooldown(0.0f)
{
}

// Guarda a textura carregada pela classe Game.
void Player::SetTexture(Texture2D *newTexture)
{
    texture = newTexture;
}

// Reinicia o jogador para uma nova partida.
void Player::Reset(Vector2 startPosition)
{
    // Volta para a posicao inicial.
    position = startPosition;

    // Vida comeca em 100%.
    life = 100;

    // Remove invencibilidade e cooldown antigos.
    invincibilityTimer = 0.0f;
    shootCooldown = 0.0f;
}

// Atualiza movimento, limite da tela e timers.
void Player::Update(float deltaTime)
{
    // Direcao comeca zerada e muda conforme as teclas.
    Vector2 direction{0.0f, 0.0f};

    // Movimento para cima.
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    {
        direction.y -= 1.0f;
    }

    // Movimento para baixo.
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    {
        direction.y += 1.0f;
    }

    // Movimento para esquerda.
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    {
        direction.x -= 1.0f;
    }

    // Movimento para direita.
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    {
        direction.x += 1.0f;
    }

    // Se existe movimento, normaliza para diagonal nao ficar mais rapida.
    if (direction.x != 0.0f || direction.y != 0.0f)
    {
        direction = Vector2Normalize(direction);

        // Multiplica por deltaTime para movimento ficar igual em qualquer FPS.
        position.x += direction.x * speed * deltaTime;
        position.y += direction.y * speed * deltaTime;
    }

    // Prende o personagem dentro da tela.
    position.x = Clamp(position.x, 0.0f, static_cast<float>(GetScreenWidth()) - PlayerWidth);
    position.y = Clamp(position.y, 0.0f, static_cast<float>(GetScreenHeight()) - PlayerHeight);

    // Diminui o tempo de invencibilidade apos tomar dano.
    if (invincibilityTimer > 0.0f)
    {
        invincibilityTimer -= deltaTime;
    }

    // Diminui o tempo ate poder atirar novamente.
    if (shootCooldown > 0.0f)
    {
        shootCooldown -= deltaTime;
    }
}

// Desenha o jogador.
void Player::Draw() const
{
    // Se a textura nao foi carregada, evita erro.
    if (!texture)
    {
        return;
    }

    // Pisca durante a invencibilidade para indicar dano recente.
    Color tint = WHITE;
    if (invincibilityTimer > 0.0f && static_cast<int>(invincibilityTimer * 12.0f) % 2 == 0)
    {
        tint = Color{255, 255, 255, 120};
    }

    // Desenha a imagem redimensionada para o tamanho configurado.
    DrawTexturePro(
        *texture,
        Rectangle{0.0f, 0.0f, static_cast<float>(texture->width), static_cast<float>(texture->height)},
        Rectangle{position.x, position.y, PlayerWidth, PlayerHeight},
        Vector2{0.0f, 0.0f},
        0.0f,
        tint);
}

// Aplica dano no jogador.
void Player::Damage(int amount)
{
    // Se ainda esta invencivel, ignora dano.
    if (invincibilityTimer > 0.0f)
    {
        return;
    }

    // Reduz a vida.
    life -= amount;

    // Garante que a vida nao fique negativa.
    if (life < 0)
    {
        life = 0;
    }

    // Depois do dano, fica 1 segundo invencivel.
    invincibilityTimer = 1.0f;
}

// Retorna se o jogador pode atirar agora.
bool Player::CanShoot() const
{
    return shootCooldown <= 0.0f;
}

// Ativa o cooldown de 0.25s apos disparar.
void Player::RegisterShot()
{
    shootCooldown = 0.25f;
}

// Retorna o retangulo de colisao do jogador.
Rectangle Player::GetRect() const
{
    // Hitbox minima caso a textura nao exista.
    if (!texture)
    {
        return Rectangle{position.x, position.y, 1.0f, 1.0f};
    }

    // Hitbox menor que a imagem para colisao mais justa.
    return Rectangle{
        position.x + PlayerWidth * 0.18f,
        position.y + PlayerHeight * 0.12f,
        PlayerWidth * 0.64f,
        PlayerHeight * 0.76f};
}

// Ponto onde o tiro nasce, na frente do jogador.
Vector2 Player::GetBulletStart() const
{
    if (!texture)
    {
        return position;
    }

    return Vector2{position.x + PlayerWidth - 4.0f, position.y + PlayerHeight * 0.52f};
}

// Centro do jogador, usado pelo boss para perseguir.
Vector2 Player::GetCenter() const
{
    if (!texture)
    {
        return position;
    }

    return Vector2{position.x + PlayerWidth * 0.5f, position.y + PlayerHeight * 0.5f};
}

// Vida atual em porcentagem.
int Player::GetLifePercent() const
{
    return life;
}

// Jogador morre quando vida chega a zero.
bool Player::IsDead() const
{
    return life <= 0;
}
