#ifndef BOSS_HPP
#define BOSS_HPP

// Raylib fornece textura, vetor e retangulo.
#include "raylib.h"

// Classe do boss final: servidor principal corrompido.
class Boss
{
public:
    // Cria boss inicialmente inativo.
    Boss();

    // Recebe textura, aparece na tela, atualiza, desenha e toma dano.
    void SetTexture(Texture2D *texture);
    void Spawn();
    void Update(float deltaTime, Vector2 playerCenter);
    void Draw() const;
    void TakeDamage(int damage);

    // Informacoes usadas por colisao, HUD e vitoria.
    Rectangle GetRect() const;
    int GetHP() const;
    bool IsActive() const;
    bool IsDead() const;

private:
    // Textura, posicao, velocidade, vida e status do boss.
    Texture2D *texture;
    Vector2 position;
    float speed;
    int hp;
    bool active;
};

#endif
