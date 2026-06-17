#ifndef GAME_HPP
#define GAME_HPP

// Arquivos das classes usadas pela classe Game.
#include "Boss.hpp"
#include "Bullet.hpp"
#include "Enemy.hpp"
#include "Player.hpp"

// Biblioteca Raylib para janela, imagens, sons, teclado e colisao.
#include "raylib.h"

// memory permite usar unique_ptr; vector guarda listas de tiros e inimigos.
#include <memory>
#include <vector>

// Estados/telas possiveis do jogo.
enum class GameState
{
    MENU,      // Tela inicial.
    INTRO,     // Tela da historia.
    PLAYING,   // Gameplay normal.
    BOSS,      // Luta contra o servidor final.
    GAME_OVER, // Tela de derrota.
    VICTORY    // Tela de vitoria.
};

// Classe principal: carrega recursos, controla estados, atualiza e desenha tudo.
class Game
{
public:
    // Construtor abre janela, audio e carrega assets.
    Game();

    // Destrutor libera memoria, texturas, musicas e fecha Raylib.
    ~Game();

    // Loop principal do jogo.
    void Run();

private:
    // Tamanho fixo da janela.
    static constexpr int ScreenWidth = 1024;
    static constexpr int ScreenHeight = 576;

    // Carregamento e descarregamento de imagens e musicas.
    void LoadAssets();
    void UnloadAssets();

    // Reinicia variaveis de uma partida nova.
    void ResetMatch();

    // Troca tela/estado e ajusta musica quando necessario.
    void ChangeState(GameState newState);

    // Atualizacao geral e atualizacoes especificas de cada estado.
    void Update();
    void UpdateMenu();
    void UpdateIntro();
    void UpdatePlaying(float deltaTime);
    void UpdateBoss(float deltaTime);
    void UpdateGameOver();
    void UpdateVictory();

    // Desenho geral e funcoes auxiliares de desenho.
    void Draw();
    void DrawBackground(Texture2D &background, bool scrolling);
    void DrawHUD() const;
    void DrawCenteredText(const char *text, int y, int fontSize, Color color) const;
    const char *GetWaveName() const;

    // Funcoes da gameplay: criar inimigos, mover objetos e checar colisao.
    void SpawnEnemy();
    void UpdateBullets(float deltaTime);
    void UpdateEnemies(float deltaTime);
    void CheckPlayingCollisions();
    void CheckBossCollisions();
    void RemoveInactiveObjects();

    // Garante que apenas uma musica toque por vez.
    void PlayOnly(Music *music);

    // Estado atual e personagens principais.
    GameState state;
    Player player;
    Boss boss;

    // Texturas usadas nas telas e personagens.
    Texture2D menuTexture;
    Texture2D introTexture;
    Texture2D gameplayTexture;
    Texture2D playerTexture;
    Texture2D virusTexture;
    Texture2D printerTexture;
    Texture2D bossTexture;

    // Musicas de menu, gameplay e boss.
    Music menuMusic;
    Music gameplayMusic;
    Music bossMusic;
    Music *currentMusic;

    // Listas dinamicas de tiros e inimigos.
    std::vector<Bullet> bullets;
    std::vector<std::unique_ptr<Enemy>> enemies;

    // Variaveis de pontuacao, tempo e dificuldade.
    int score;
    float gameTimer;
    float enemySpawnTimer;
    int enemiesDefeated;
    float backgroundScroll;

    // Evita tentar descarregar assets antes de carregar.
    bool assetsLoaded;
};

#endif
