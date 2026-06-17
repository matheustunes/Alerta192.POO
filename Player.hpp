#ifndef PLAYER_HPP
#define PLAYER_HPP

// Raylib fornece Texture2D, Vector2 e Rectangle.
#include "raylib.h"

// Classe do jogador, responsavel por movimento, vida, tiro e hitbox.
class Player
{
public:
    // Cria jogador com valores padrao.
    Player();

    // Recebe a textura carregada pela classe Game.
    void SetTexture(Texture2D *texture);

    // Reinicia posicao, vida, invencibilidade e cooldown de tiro.
    void Reset(Vector2 startPosition);

    // Le teclado, move o jogador e atualiza timers.
    void Update(float deltaTime);

    // Desenha o jogador na tela.
    void Draw() const;

    // Aplica dano respeitando a invencibilidade temporaria.
    void Damage(int amount);

    // Indica se o cooldown permite atirar.
    bool CanShoot() const;

    // Reinicia o cooldown depois de atirar.
    void RegisterShot();

    // Retorna dados usados por colisao, tiro, boss e HUD.
    Rectangle GetRect() const;
    Vector2 GetBulletStart() const;
    Vector2 GetCenter() const;
    int GetLifePercent() const;
    bool IsDead() const;

private:
    // Textura visual do jogador.
    Texture2D *texture;

    // Posicao atual na tela.
    Vector2 position;

    // Velocidade de movimento.
    float speed;

    // Vida em porcentagem.
    int life;

    // Tempo restante sem poder tomar outro dano.
    float invincibilityTimer;

    // Tempo restante para poder atirar de novo.
    float shootCooldown;
};

#endif
