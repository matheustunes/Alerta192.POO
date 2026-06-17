// Implementacao da classe principal do jogo.
#include "Game.hpp"

// Classes filhas de Enemy usadas no spawn.
#include "PrinterMonster.hpp"
#include "Virus.hpp"

// algorithm e usado para remove_if; cmath para fmod; cstdio ficou disponivel para debug se necessario.
#include <algorithm>
#include <cmath>
#include <cstdio>

// Construtor: prepara Raylib, janela, audio, assets e estado inicial.
Game::Game()
    : state(GameState::MENU),
      currentMusic(nullptr),
      score(0),
      gameTimer(0.0f),
      enemySpawnTimer(0.0f),
      enemiesDefeated(0),
      backgroundScroll(0.0f),
      assetsLoaded(false)
{
    // Abre a janela do jogo.
    InitWindow(ScreenWidth, ScreenHeight, "Alerta192");

    // Ativa o sistema de audio da Raylib.
    InitAudioDevice();

    // Limita o jogo a 60 FPS.
    SetTargetFPS(60);

    // Carrega imagens e musicas.
    LoadAssets();

    // Comeca no menu.
    ChangeState(GameState::MENU);
}

// Destrutor: libera tudo quando o jogo fecha.
Game::~Game()
{
    UnloadAssets();
    CloseAudioDevice();
    CloseWindow();
}

// Loop principal do jogo.
void Game::Run()
{
    // Continua enquanto o jogador nao fecha a janela.
    while (!WindowShouldClose())
    {
        // Atualiza logica.
        Update();

        // Desenha frame atual.
        Draw();
    }
}

// Carrega todas as imagens e musicas do jogo.
void Game::LoadAssets()
{
    // Fundos das telas.
    menuTexture = LoadTexture("assets/images/menu.png");
    introTexture = LoadTexture("assets/images/intro.png");
    gameplayTexture = LoadTexture("assets/images/gameplay.png");

    // Sprites dos personagens e inimigos.
    playerTexture = LoadTexture("assets/images/player.png");
    virusTexture = LoadTexture("assets/images/enemy1.png");
    printerTexture = LoadTexture("assets/images/enemy2.png");
    bossTexture = LoadTexture("assets/images/finalenemy.png");

    // Musicas de cada momento do jogo.
    menuMusic = LoadMusicStream("assets/sounds/sound4stock-dark-sci-fi-suspense-trailer-444587.mp3");
    gameplayMusic = LoadMusicStream("assets/sounds/pixelmaniax-no-signal-home-pixelmaniaxx-532085.mp3");
    bossMusic = LoadMusicStream("assets/sounds/aberrantrealities-conspiracy-theory-obsession-526206.mp3");

    // Entrega as texturas para as classes que precisam delas.
    player.SetTexture(&playerTexture);
    boss.SetTexture(&bossTexture);

    // Marca que os assets foram carregados.
    assetsLoaded = true;
}

// Libera texturas e musicas da memoria.
void Game::UnloadAssets()
{
    // Se nao carregou, nao tenta descarregar.
    if (!assetsLoaded)
    {
        return;
    }

    // Para musicas antes de descarregar.
    StopMusicStream(menuMusic);
    StopMusicStream(gameplayMusic);
    StopMusicStream(bossMusic);

    // Descarrega musicas.
    UnloadMusicStream(menuMusic);
    UnloadMusicStream(gameplayMusic);
    UnloadMusicStream(bossMusic);

    // Descarrega texturas.
    UnloadTexture(menuTexture);
    UnloadTexture(introTexture);
    UnloadTexture(gameplayTexture);
    UnloadTexture(playerTexture);
    UnloadTexture(virusTexture);
    UnloadTexture(printerTexture);
    UnloadTexture(bossTexture);
}

// Reinicia uma partida do zero.
void Game::ResetMatch()
{
    // Zera pontuacao e cronometros.
    score = 0;
    gameTimer = 0.0f;
    enemySpawnTimer = 1.4f;
    enemiesDefeated = 0;
    backgroundScroll = 0.0f;

    // Remove tiros e inimigos antigos.
    bullets.clear();
    enemies.clear();

    // Coloca o jogador no inicio da fase.
    player.Reset(Vector2{70.0f, ScreenHeight * 0.5f - playerTexture.height * 0.5f});
}

// Troca o estado atual do jogo.
void Game::ChangeState(GameState newState)
{
    // Salva o novo estado.
    state = newState;

    // Menu toca musica de menu.
    if (state == GameState::MENU)
    {
        PlayOnly(&menuMusic);
    }
    // Gameplay normal toca musica principal.
    else if (state == GameState::PLAYING)
    {
        PlayOnly(&gameplayMusic);
    }
    // Boss limpa a tela, cria o boss e toca musica propria.
    else if (state == GameState::BOSS)
    {
        enemies.clear();
        bullets.clear();
        boss.Spawn();
        PlayOnly(&bossMusic);
    }
    // Game over e vitoria param a musica.
    else if (state == GameState::GAME_OVER || state == GameState::VICTORY)
    {
        PlayOnly(nullptr);
    }
}

// Atualizacao geral chamada uma vez por frame.
void Game::Update()
{
    // Raylib precisa atualizar o stream da musica continuamente.
    if (currentMusic)
    {
        UpdateMusicStream(*currentMusic);
    }

    // Chama a atualizacao correta dependendo da tela atual.
    switch (state)
    {
    case GameState::MENU:
        UpdateMenu();
        break;
    case GameState::INTRO:
        UpdateIntro();
        break;
    case GameState::PLAYING:
        UpdatePlaying(GetFrameTime());
        break;
    case GameState::BOSS:
        UpdateBoss(GetFrameTime());
        break;
    case GameState::GAME_OVER:
        UpdateGameOver();
        break;
    case GameState::VICTORY:
        UpdateVictory();
        break;
    }
}

// Atualiza o menu.
void Game::UpdateMenu()
{
    // ENTER inicia nova partida e vai para introducao.
    if (IsKeyPressed(KEY_ENTER))
    {
        ResetMatch();
        ChangeState(GameState::INTRO);
    }
}

// Atualiza a tela de introducao.
void Game::UpdateIntro()
{
    // ENTER pula a historia e entra no gameplay.
    if (IsKeyPressed(KEY_ENTER))
    {
        ChangeState(GameState::PLAYING);
    }
}

// Atualiza o gameplay normal.
void Game::UpdatePlaying(float deltaTime)
{
    // Soma tempo de partida.
    gameTimer += deltaTime;

    // Move o fundo para dar efeito de scroll.
    backgroundScroll -= 120.0f * deltaTime;

    // Atualiza movimento e timers do jogador.
    player.Update(deltaTime);

    // Espaco dispara se o cooldown permitir.
    if (IsKeyDown(KEY_SPACE) && player.CanShoot())
    {
        bullets.emplace_back(player.GetBulletStart());
        player.RegisterShot();
    }

    // Controla o tempo ate nascer o proximo inimigo.
    enemySpawnTimer -= deltaTime;
    if (enemySpawnTimer <= 0.0f)
    {
        // Cria um novo inimigo.
        SpawnEnemy();

        // No comeco o spawn e mais lento.
        if (gameTimer < 45.0f)
        {
            enemySpawnTimer = static_cast<float>(GetRandomValue(75, 120)) / 100.0f;
        }
        // No meio da partida fica moderado, com mais impressoras.
        else if (gameTimer < 90.0f)
        {
            enemySpawnTimer = static_cast<float>(GetRandomValue(60, 95)) / 100.0f;
        }
        // Depois de 90 segundos fica mais intenso.
        else
        {
            enemySpawnTimer = static_cast<float>(GetRandomValue(45, 80)) / 100.0f;
        }
    }

    // Atualiza objetos da fase.
    UpdateBullets(deltaTime);
    UpdateEnemies(deltaTime);

    // Checa colisao de tiros, inimigos e jogador.
    CheckPlayingCollisions();

    // Remove objetos inativos.
    RemoveInactiveObjects();

    // Se o jogador morreu, vai para game over.
    if (player.IsDead())
    {
        ChangeState(GameState::GAME_OVER);
    }
    // Boss aparece por progresso maior ou por tempo maximo.
    else if ((score >= 420 && enemiesDefeated >= 45) || gameTimer >= 150.0f)
    {
        ChangeState(GameState::BOSS);
    }
}

// Atualiza a luta contra o boss.
void Game::UpdateBoss(float deltaTime)
{
    // Continua contando tempo.
    gameTimer += deltaTime;

    // Fundo continua mexendo, um pouco mais devagar.
    backgroundScroll -= 90.0f * deltaTime;

    // Atualiza jogador e boss.
    player.Update(deltaTime);
    boss.Update(deltaTime, player.GetCenter());

    // Jogador continua podendo atirar no boss.
    if (IsKeyDown(KEY_SPACE) && player.CanShoot())
    {
        bullets.emplace_back(player.GetBulletStart());
        player.RegisterShot();
    }

    // Move tiros e checa colisao com boss.
    UpdateBullets(deltaTime);
    CheckBossCollisions();
    RemoveInactiveObjects();

    // Se jogador morreu durante o boss, perde.
    if (player.IsDead())
    {
        ChangeState(GameState::GAME_OVER);
    }
    // Se boss morreu, soma bonus e vence.
    else if (boss.IsDead())
    {
        score += 100;
        ChangeState(GameState::VICTORY);
    }
}

// Atualiza tela de derrota.
void Game::UpdateGameOver()
{
    // R reinicia a partida.
    if (IsKeyPressed(KEY_R))
    {
        ResetMatch();
        ChangeState(GameState::INTRO);
    }
}

// Atualiza tela de vitoria.
void Game::UpdateVictory()
{
    // R permite jogar de novo.
    if (IsKeyPressed(KEY_R))
    {
        ResetMatch();
        ChangeState(GameState::INTRO);
    }
}

// Desenha a tela atual.
void Game::Draw()
{
    // Inicia o desenho do frame.
    BeginDrawing();

    // Limpa a tela antes de desenhar.
    ClearBackground(BLACK);

    // Desenha de acordo com o estado atual.
    switch (state)
    {
    case GameState::MENU:
        // Fundo e textos do menu.
        DrawBackground(menuTexture, false);
        DrawCenteredText("ALERTA192", 80, 52, RAYWHITE);
        DrawCenteredText("Pressione ENTER", 470, 28, YELLOW);
        break;
    case GameState::INTRO:
        // Fundo da introducao e historia curta.
        DrawBackground(introTexture, false);
        DrawRectangle(70, 340, ScreenWidth - 140, 150, Color{0, 0, 0, 165});
        DrawText("Plantao noturno na Secretaria de Saude.", 100, 365, 24, RAYWHITE);
        DrawText("Virus invadiram o sistema, impressoras foram corrompidas", 100, 400, 22, RAYWHITE);
        DrawText("e o servidor principal acordou como ameaca final.", 100, 430, 22, RAYWHITE);
        DrawText("ENTER para iniciar o atendimento.", 100, 462, 22, YELLOW);
        break;
    case GameState::PLAYING:
        // Fase normal: fundo, inimigos, tiros, player e HUD.
        DrawBackground(gameplayTexture, true);
        for (const auto &enemy : enemies)
        {
            enemy->Draw();
        }
        for (const Bullet &bullet : bullets)
        {
            bullet.Draw();
        }
        player.Draw();
        DrawHUD();
        break;
    case GameState::BOSS:
        // Fase boss: fundo, boss, tiros, player e HUD.
        DrawBackground(gameplayTexture, true);
        boss.Draw();
        for (const Bullet &bullet : bullets)
        {
            bullet.Draw();
        }
        player.Draw();
        DrawHUD();
        break;
    case GameState::GAME_OVER:
        // Tela de derrota com overlay escuro.
        DrawBackground(gameplayTexture, false);
        DrawRectangle(0, 0, ScreenWidth, ScreenHeight, Color{0, 0, 0, 190});
        DrawCenteredText("SISTEMA DERRUBADO", 210, 44, RED);
        DrawCenteredText("Pressione R para reiniciar", 285, 28, RAYWHITE);
        break;
    case GameState::VICTORY:
        // Tela de vitoria com overlay escuro.
        DrawBackground(gameplayTexture, false);
        DrawRectangle(0, 0, ScreenWidth, ScreenHeight, Color{0, 0, 0, 175});
        DrawCenteredText("SERVIDOR RECUPERADO!", 200, 44, GREEN);
        DrawCenteredText("A Secretaria de Saude voltou ao ar.", 270, 26, RAYWHITE);
        DrawCenteredText("Pressione R para jogar novamente", 320, 24, YELLOW);
        break;
    }

    // Finaliza o desenho do frame.
    EndDrawing();
}

// Desenha fundo normal ou fundo com scroll infinito.
void Game::DrawBackground(Texture2D &background, bool scrolling)
{
    // Se a imagem gameplay.png faltar, desenha um fundo simples de emergencia.
    if (background.id == 0)
    {
        ClearBackground(Color{8, 13, 24, 255});
        for (int x = 0; x < ScreenWidth; x += 64)
        {
            DrawLine(x, 0, x, ScreenHeight, Color{20, 38, 58, 255});
        }
        for (int y = 0; y < ScreenHeight; y += 64)
        {
            DrawLine(0, y, ScreenWidth, y, Color{20, 38, 58, 255});
        }
        return;
    }

    // Se nao precisa scroll, desenha a imagem ocupando a tela toda.
    if (!scrolling)
    {
        DrawTexturePro(
            background,
            Rectangle{0.0f, 0.0f, static_cast<float>(background.width), static_cast<float>(background.height)},
            Rectangle{0.0f, 0.0f, static_cast<float>(ScreenWidth), static_cast<float>(ScreenHeight)},
            Vector2{0.0f, 0.0f},
            0.0f,
            WHITE);
        return;
    }

    // Largura em que a imagem sera desenhada.
    float scaledWidth = static_cast<float>(ScreenWidth);

    // fmod faz o deslocamento voltar ao inicio sem travar.
    float x = std::fmod(backgroundScroll, scaledWidth);
    if (x > 0.0f)
    {
        x -= scaledWidth;
    }

    // Desenha duas copias lado a lado para criar scroll infinito.
    for (int i = 0; i < 2; ++i)
    {
        DrawTexturePro(
            background,
            Rectangle{0.0f, 0.0f, static_cast<float>(background.width), static_cast<float>(background.height)},
            Rectangle{x + scaledWidth * i, 0.0f, scaledWidth, static_cast<float>(ScreenHeight)},
            Vector2{0.0f, 0.0f},
            0.0f,
            WHITE);
    }
}

// Desenha informacoes do jogador e da partida.
void Game::DrawHUD() const
{
    // Barra escura no topo para facilitar leitura.
    DrawRectangle(0, 0, ScreenWidth, 46, Color{0, 0, 0, 150});

    // Textos principais do HUD.
    DrawText(TextFormat("Vida: %d%%", player.GetLifePercent()), 18, 13, 22, RAYWHITE);
    DrawText(TextFormat("Pontuacao: %d", score), 180, 13, 22, RAYWHITE);
    DrawText(TextFormat("Timer: %.0fs", gameTimer), 405, 13, 22, RAYWHITE);
    DrawText(TextFormat("Fase: %s", GetWaveName()), 560, 13, 22, RAYWHITE);

    // HP do boss aparece apenas na luta final.
    if (state == GameState::BOSS)
    {
        DrawText(TextFormat("Boss HP: %d", boss.GetHP()), 790, 13, 22, RED);
    }
}

// Desenha texto centralizado horizontalmente.
void Game::DrawCenteredText(const char *text, int y, int fontSize, Color color) const
{
    // Mede largura para calcular o centro.
    int width = MeasureText(text, fontSize);

    // Desenha texto no centro da tela.
    DrawText(text, ScreenWidth / 2 - width / 2, y, fontSize, color);
}

// Cria um inimigo novo na direita da tela.
void Game::SpawnEnemy()
{
    // Chance inicial de nascer impressora: quase tudo e virus no comeco.
    int printerChance = 5;

    // Depois de 45 segundos aparecem mais impressoras.
    if (gameTimer >= 45.0f)
    {
        printerChance = 25;
    }

    // Depois de 90 segundos a fase fica mais caotica.
    if (gameTimer >= 90.0f)
    {
        printerChance = 50;
    }

    // Sorteia se nasce impressora ou virus.
    bool spawnPrinter = GetRandomValue(0, 100) < printerChance;

    // Escolhe textura conforme o tipo sorteado.
    Texture2D *texture = spawnPrinter ? &printerTexture : &virusTexture;

    // Sempre nasce alem da direita, nunca atras do jogador.
    float x = static_cast<float>(ScreenWidth + GetRandomValue(20, 220));

    // Sorteia uma altura valida na tela.
    int maxY = ScreenHeight - 86;
    float y = static_cast<float>(GetRandomValue(55, maxY > 55 ? maxY : 55));

    // Cria a classe correta usando polimorfismo.
    if (spawnPrinter)
    {
        enemies.push_back(std::make_unique<PrinterMonster>(texture, Vector2{x, y}));
    }
    else
    {
        enemies.push_back(std::make_unique<Virus>(texture, Vector2{x, y}));
    }
}

// Atualiza todos os tiros ativos.
void Game::UpdateBullets(float deltaTime)
{
    for (Bullet &bullet : bullets)
    {
        bullet.Update(deltaTime);
    }
}

// Atualiza todos os inimigos ativos.
void Game::UpdateEnemies(float deltaTime)
{
    for (auto &enemy : enemies)
    {
        enemy->Update(deltaTime);
    }
}

// Checa colisoes durante a fase normal.
void Game::CheckPlayingCollisions()
{
    // Primeiro: tiros contra inimigos.
    for (Bullet &bullet : bullets)
    {
        // Ignora tiros ja desativados.
        if (!bullet.IsActive())
        {
            continue;
        }

        // Testa o tiro contra cada inimigo.
        for (auto &enemy : enemies)
        {
            // Se colidiu, tiro some e inimigo toma dano.
            if (enemy->IsActive() && CheckCollisionRecs(bullet.GetRect(), enemy->GetRect()))
            {
                bullet.Deactivate();
                enemy->TakeDamage(1);

                // Se inimigo morreu, soma pontos e contador de derrotados.
                if (!enemy->IsAlive())
                {
                    score += enemy->GetScoreValue();
                    enemiesDefeated++;
                }
                break;
            }
        }
    }

    // Segundo: inimigos contra jogador.
    for (auto &enemy : enemies)
    {
        // Se encostou no jogador, causa dano e remove o inimigo.
        if (enemy->IsActive() && CheckCollisionRecs(player.GetRect(), enemy->GetRect()))
        {
            player.Damage(10);
            enemy->TakeDamage(99);
        }
    }
}

// Retorna o nome da fase atual para mostrar no HUD.
const char *Game::GetWaveName() const
{
    // Durante o boss, o nome muda para Servidor.
    if (state == GameState::BOSS)
    {
        return "Servidor";
    }
    // Primeiros 45 segundos: foco em virus.
    if (gameTimer < 45.0f)
    {
        return "Virus";
    }
    // De 45 a 90 segundos: impressoras aparecem mais.
    if (gameTimer < 90.0f)
    {
        return "Impressoras";
    }
    // Depois de 60 segundos: fase mais intensa.
    return "Caos";
}

// Checa colisoes durante a luta contra o boss.
void Game::CheckBossCollisions()
{
    // Tiros contra o boss.
    for (Bullet &bullet : bullets)
    {
        if (bullet.IsActive() && boss.IsActive() && CheckCollisionRecs(bullet.GetRect(), boss.GetRect()))
        {
            bullet.Deactivate();
            boss.TakeDamage(1);
        }
    }

    // Boss encostando no jogador causa dano.
    if (boss.IsActive() && CheckCollisionRecs(player.GetRect(), boss.GetRect()))
    {
        player.Damage(10);
    }
}

// Remove tiros e inimigos marcados como inativos.
void Game::RemoveInactiveObjects()
{
    // Apaga tiros que sairam da tela ou acertaram algo.
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(), [](const Bullet &bullet) {
            return !bullet.IsActive();
        }),
        bullets.end());

    // Apaga inimigos mortos ou que sairam da tela.
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(), [](const std::unique_ptr<Enemy> &enemy) {
            return !enemy->IsActive();
        }),
        enemies.end());
}

// Toca apenas a musica informada, parando a anterior.
void Game::PlayOnly(Music *music)
{
    // Se ja esta tocando essa musica, nao reinicia.
    if (currentMusic == music)
    {
        return;
    }

    // Para a musica atual, se existir.
    if (currentMusic)
    {
        StopMusicStream(*currentMusic);
    }

    // Guarda a nova musica.
    currentMusic = music;

    // Toca a nova musica, se ela nao for nula.
    if (currentMusic)
    {
        PlayMusicStream(*currentMusic);
    }
}
