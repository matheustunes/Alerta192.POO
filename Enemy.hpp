#ifndef ENEMY_HPP
#define ENEMY_HPP

// Raylib fornece textura, vetor e retangulo de colisao.
#include "raylib.h"

// Classe base dos inimigos. Virus e impressora herdam dela.
class Enemy
{
public:
    // Recebe textura, posicao inicial, velocidade, vida e pontuacao.
    Enemy(Texture2D *texture, Vector2 startPosition, float moveSpeed, int health, int scoreValue);

    // Destrutor virtual permite apagar filhos por ponteiro de Enemy.
    virtual ~Enemy() = default;

    // Funcoes virtuais podem ser sobrescritas por inimigos especiais.
    virtual void Update(float deltaTime);
    virtual void Draw() const;
    virtual void TakeDamage(int damage);

    // Informacoes usadas por colisao, pontuacao e limpeza da lista.
    Rectangle GetRect() const;
    bool IsAlive() const;
    bool IsActive() const;
    int GetScoreValue() const;

protected:
    // Dados protegidos ficam acessiveis para classes filhas.
    Texture2D *texture;
    Vector2 position;
    float speed;
    int hp;
    int points;
    bool active;
};

#endif
