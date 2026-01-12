#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <fstream>
#include "UserManger.h"
#include "User.h"
#include "Button.h"
#include "InputBox.h"
#include "Bullet.h"
#include "Explosion.h"
#include "Enemy.h"
#include "RegularEnemy.h"
#include "HeavyEnemy.h"
#include "Player.h"
#include "PowerUp.h"
using namespace sf;
using namespace std;
bool LoginMenu(UserManager &userMgr, User* &currentUser);
int Mainmenu(bool gamestarted);
int game(bool gameStarted, User* currentUser);
void checkCollisions(vector<Bullet> &bullets,vector<Enemy*> &enemies,Player &player,
                     bool &gameOver,Texture &explosionTexture,vector<Explosion> &explosions,
                     Sound &smallSound,Sound &bigSound,VideoMode desktop,vector<PowerUp> &powerups,
                     Texture &powerUpTexture, vector<Bullet> &enemyBullets);
void showHighScores(Font &font);
void loadHighScores();
void updateAndSaveHighScores(int newScore);                     

// ---- Variables ----
int score =0;
int past = 0;
const int HIGH_SCORE_COUNT = 5;
int highScores[HIGH_SCORE_COUNT] = {0};
int main()
{
    srand(time(0));
    UserManager userMgr;
    User* loggedInUser = nullptr;

    if (!LoginMenu(userMgr, loggedInUser)) {
        return 0; 
    }
    cout << "Welcome " << loggedInUser->getName() << "!" << endl;
    loadHighScores();

    int from_main_menu = 0;
    bool gameStarted = false;

    while (true) {
        from_main_menu = Mainmenu(gameStarted);

        if (from_main_menu == 1) {
            gameStarted = true;
            // Run the game
            int gameResult = game(gameStarted, loggedInUser);

            if (gameResult == 1) continue; // Restart
            if (gameResult == -1) break;   // Close
        }
        else if (from_main_menu == 2) {
             Font font;
             font.loadFromFile("C:/Windows/Fonts/arial.ttf");
             showHighScores(font);
        }
        else if (from_main_menu == 3) {
            break; // Exit
        }
    }
}
bool LoginMenu(UserManager &userMgr, User* &currentUser) {
    VideoMode desktop = VideoMode::getDesktopMode();
    RenderWindow window(desktop, "Login System", Style::Default);
    window.setFramerateLimit(60);

    Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        cout << "Error: Font not found" << endl;
        return false;
    }

    Texture logoTexture;
    Sprite logoSprite;
    if (logoTexture.loadFromFile("assets/spaceinvaderlogo.png")) {
        logoSprite.setTexture(logoTexture);
        logoSprite.setScale(1.0f, 1.0f);
    } else {
        cout << "Error loading logo image!\n";
    } 

    Texture backgroundTexture;
    Sprite background;
    if (backgroundTexture.loadFromFile("assets/gameBackground.png")) {
        background.setTexture(backgroundTexture);
        background.setScale(
            (float)desktop.width / backgroundTexture.getSize().x,
            (float)desktop.height / backgroundTexture.getSize().y);
    }

    float centerX = desktop.width / 2.0f;
    float startY = desktop.height / 2.0f - 50; 
    FloatRect logoBounds = logoSprite.getLocalBounds();
    logoSprite.setOrigin(logoBounds.width / 2.0f, logoBounds.height / 2.0f);
    logoSprite.setPosition(centerX, startY - 180);

    Text userLabel("Username:", font, 30);
    userLabel.setPosition(centerX - 350, startY + 10);
    
    Text passLabel("Password:", font, 30);
    passLabel.setPosition(centerX - 350, startY + 90);

    Text statusMsg("", font, 25); 
    statusMsg.setPosition(centerX - 120, startY + 320);

    InputBox userBox(font, Vector2f(300, 50), Vector2f(centerX - 150, startY));
    InputBox passBox(font, Vector2f(300, 50), Vector2f(centerX - 150, startY + 80), true); 

    Button loginBtn(font, "LOGIN", Vector2f(200, 60), Vector2f(centerX - 220, startY + 180), Color(30, 30, 30));
    Button regBtn(font, "REGISTER", Vector2f(200, 60), Vector2f(centerX + 20, startY + 180), Color(30, 30, 30));
    Button exitBtn(font, "EXIT", Vector2f(200, 60), Vector2f(centerX - 100, startY + 260), Color(30, 30, 30));

    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
                return false;
            }

            if (event.type == Event::MouseButtonPressed) {
                Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));

                userBox.setSelected(userBox.isHovered(mousePos));
                passBox.setSelected(passBox.isHovered(mousePos));

                if (loginBtn.isPressed(mousePos, Mouse::Left, event)) {
                    string u = userBox.getString();
                    string p = passBox.getString();
                    
                    if (userMgr.loginUser(u, p, currentUser)) {
                        window.close();
                        return true; 
                    } else {
                        statusMsg.setString("Login Failed: Invalid Credentials");
                        statusMsg.setFillColor(Color::Red);
                    }
                }

                if (regBtn.isPressed(mousePos, Mouse::Left, event)) {
                    string u = userBox.getString();
                    string p = passBox.getString();

                    if (u.length() < 3 || p.length() < 3) {
                        statusMsg.setString("Error: Too short (min 3 chars)");
                        statusMsg.setFillColor(Color::Red);
                    }
                    else if (userMgr.registerUser(u, p)) {
                        statusMsg.setString("Registration Successful! Please Login.");
                        statusMsg.setFillColor(Color::Green);
                    } else {
                        statusMsg.setString("Error: Username already exists.");
                        statusMsg.setFillColor(Color::Red);
                    }
                }

                if (exitBtn.isPressed(mousePos, Mouse::Left, event)) {
                    window.close();
                    return false;
                }
            }
            userBox.handleInput(event);
            passBox.handleInput(event);
        }

        Vector2f mousePos = window.mapPixelToCoords(Mouse::getPosition(window));
        loginBtn.update(mousePos);
        regBtn.update(mousePos);
        exitBtn.update(mousePos);

        window.clear(Color(10, 10, 10)); 
        window.draw(background);
        
        window.draw(logoSprite);
        window.draw(userLabel);
        window.draw(passLabel);
        
        userBox.render(window);
        passBox.render(window);
        
        loginBtn.render(window);
        regBtn.render(window);
        exitBtn.render(window);
        
        window.draw(statusMsg);
        
        window.display();
    }

    return false; 
}
int game(bool gameStarted, User* currentUser)
{
    score = 0;
    past = 0;

    VideoMode desktop = VideoMode::getDesktopMode();
    RenderWindow gameWindow(desktop, "Space Shooter", Style::Default);
    gameWindow.setFramerateLimit(60);

    // --- LOAD ASSETS ---
    Texture backgroundTexture, shipTexture, bulletTexture, enemyTexture, enemy2Texture, explosionTexture, powerUpTexture;
    backgroundTexture.loadFromFile("assets/game_background.png");
    shipTexture.loadFromFile("assets/spaceship.png");
    bulletTexture.loadFromFile("assets/bullet.png");
    enemyTexture.loadFromFile("assets/enemy1.png");
    enemy2Texture.loadFromFile("assets/enemy2.png");
    explosionTexture.loadFromFile("assets/explosion.png");
    powerUpTexture.loadFromFile("assets/2.png");

    Sprite backgroundSprite(backgroundTexture);
    backgroundSprite.setScale((float)desktop.width / backgroundTexture.getSize().x, (float)desktop.height / backgroundTexture.getSize().y);
    backgroundSprite.setColor(Color(255, 255, 255, 100));

    // Sounds
    SoundBuffer bufferBullet, bufferExplosion, bigShipExplosion;
    bufferBullet.loadFromFile("assets/shoot.wav");
    bufferExplosion.loadFromFile("assets/invaderkilled.wav");
    bigShipExplosion.loadFromFile("assets/big_explosion.wav");

    Sound soundBullet(bufferBullet); soundBullet.setVolume(30); soundBullet.setPitch(0.6f);
    Sound soundExplosion(bufferExplosion); soundExplosion.setVolume(60); soundExplosion.setPitch(0.8f);
    Sound bigExplosion(bigShipExplosion); bigExplosion.setVolume(100);

    Player player(shipTexture, desktop.width, desktop.height);
    
    vector<Enemy*> enemies; 
    vector<Bullet> bullets;
    vector<Bullet> enemyBullets; 
    vector<Explosion> explosions;
    vector<PowerUp> powerups;

    // Clocks
    Clock spawnClock, spawnClock1, fireClock, gameClock, soundClock;
    float spawnInterval = 2.0f;
    float spawnIntervalEnemy2 = 5.0f; 
    float fireInterval = 0.18f;

    while (gameWindow.isOpen())
    {
        float dt = gameClock.restart().asSeconds();
        Event event;
        while (gameWindow.pollEvent(event))
        {
            if (event.type == Event::Closed) gameWindow.close();
            if (Keyboard::isKeyPressed(Keyboard::Escape)) {
                gameWindow.close();
                for(auto e : enemies) delete e;
                return 1;
            }
        }

        // 1. Player Update
        player.update(dt, desktop.width, desktop.height);

        // 2. Fire Bullets
        if (Keyboard::isKeyPressed(Keyboard::Space) && fireClock.getElapsedTime().asSeconds() > fireInterval)
        {
            Bullet newBullet(bulletTexture, 600.0f);
            Vector2f pos = player.getPosition();
            FloatRect bounds = player.getBounds();
            int level = player.getWeaponLevel();

            if (level == 1) {
                // Normal Shot
                Bullet newBullet(bulletTexture, 600.0f);
                newBullet.setPosition(pos.x + bounds.width / 2 - newBullet.getBounds().width / 2, pos.y);
                bullets.push_back(newBullet);
            }
            else if (level == 2) {
                // Double Shot
                Bullet b1(bulletTexture, 600.0f);
                b1.setPosition(pos.x, pos.y + 20);
                bullets.push_back(b1);

                Bullet b2(bulletTexture, 600.0f);
                b2.setPosition(pos.x + bounds.width - 15, pos.y + 20);
                bullets.push_back(b2);
            }
            fireClock.restart();
            soundBullet.setPitch(0.8f + static_cast<float>(rand())/(float)(RAND_MAX/0.4f));
            if (soundClock.getElapsedTime().asSeconds() > 0.1f) {
                soundBullet.play();
                soundClock.restart();
            }
        }

        // 3. Spawn Regular Enemies
        if (spawnClock.getElapsedTime().asSeconds() > spawnInterval)
        {
            int margin = 200;
            float x = margin + rand() % (desktop.width - 2 * margin);
            enemies.push_back(new RegularEnemy(enemyTexture, Vector2f(x, 0)));
            spawnClock.restart();
        }

        if (score > 50)
        {
            if (spawnClock1.getElapsedTime().asSeconds() > spawnIntervalEnemy2)
            {
                int margin = 200;
                float x = margin + rand() % (desktop.width - 2 * margin);
                enemies.push_back(new HeavyEnemy(enemy2Texture, Vector2f(x, 0)));
                spawnClock1.restart();
            }
        }

        // 5. Update Entities
        for (auto *e : enemies) {
            e->update(dt);
            
            // --Enemy Shooting Logic ---
            if (e->attemptFire(dt)) {
                Bullet b(bulletTexture, -300.0f);
                Vector2f ePos = e->getPosition();
                FloatRect eBounds = e->getBounds();
                b.setPosition(ePos.x + eBounds.width/2 - 10, ePos.y + eBounds.height);
                b.setColor(Color::Red);
                b.setRotation(180.f);
                enemyBullets.push_back(b);
            }
        }
        for (auto &b : bullets){
            b.update(dt);
        } 
        for (int i=0; i < powerups.size(); i++) {
            powerups[i].update(dt);
            
            if (player.getBounds().intersects(powerups[i].getBounds())) {
                player.activatePowerUp(); 
                powerups.erase(powerups.begin() + i);
                i--;
            }
            else if (powerups[i].isOffScreen(desktop.height)) {
                powerups.erase(powerups.begin() + i);
                i--;
            }
        }

        // 6. Check Collisions & Cleanup
        bool gameOver = false;
        checkCollisions(bullets, enemies, player, gameOver, explosionTexture, explosions, soundExplosion, bigExplosion, desktop, powerups, powerUpTexture, enemyBullets);

        // Remove off-screen bullets
        for (int i = 0; i < bullets.size(); i++) {
            if (bullets[i].isOffScreen(desktop.height)) {
                bullets.erase(bullets.begin() + i);
                i--;
            }
        }
        // Update Enemy Bullets
        for (int i = 0; i < enemyBullets.size(); i++) {
            enemyBullets[i].update(dt);
        }

        gameWindow.clear(Color::Black);
        gameWindow.draw(backgroundSprite);
        
        // Draw Everything
        player.draw(gameWindow);
        for (auto *e : enemies) {
            e->draw(gameWindow);
        }
        for (auto &b : bullets){ b.draw(gameWindow);
        }
        for (auto &p : powerups){
             p.draw(gameWindow);
        }
        for (auto &eb : enemyBullets) {
            eb.draw(gameWindow);
        }
        // Explosions logic
        for (auto it = explosions.begin(); it != explosions.end();) {
            if (it->getScaleX() == 0.3f) { 
                bigExplosion.play();
            }
            
            if (it->isExpired(dt)) it = explosions.erase(it);
            else {
                it->draw(gameWindow);
                ++it;
            }
        }

        // Score Text
        Font font; font.loadFromFile("C:/Windows/Fonts/arial.ttf");
        Text scoreText("Score: " + to_string(score), font, 35);
        scoreText.setPosition(20, 20);
        gameWindow.draw(scoreText);

        Text chancesText("Chances: " + to_string(3 - past), font, 35);
        chancesText.setPosition(desktop.width - 250, 20);
        gameWindow.draw(chancesText);

        if (player.getWeaponLevel() > 1) {
            Text powerText("DOUBLE FIRE ACTIVE!", font, 25);
            powerText.setFillColor(Color::Green);
            powerText.setPosition(desktop.width/2 - 100, 20);
            gameWindow.draw(powerText);
        }
        gameWindow.display();

        if (past >= 3){
            gameOver = true;
        } 

        if (gameOver) {
            if (currentUser) {
                if (score > currentUser->getHighscore()) {
                    currentUser->setHighscore(score);
                }
            }
            updateAndSaveHighScores(score);
            
            // Game Over Screen
            Text goText("GAME OVER", font, 100);
            goText.setFillColor(Color::Red);
            FloatRect r = goText.getLocalBounds();
            goText.setOrigin(r.width/2, r.height/2);
            goText.setPosition(desktop.width/2, desktop.height/2);

            while(gameOver) {
                Event e;
                while(gameWindow.pollEvent(e)) {
                    if (e.type == Event::Closed || Keyboard::isKeyPressed(Keyboard::Enter)) {
                        gameOver = false;
                        gameWindow.close();
                        // Cleanup Memory
                        for (auto e : enemies) delete e; 
                        return 1;
                    }
                }
                gameWindow.clear();
                gameWindow.draw(goText);
                gameWindow.draw(scoreText);
                gameWindow.display();
            }
        }
    }
    for (auto e : enemies) delete e;
    return 3;
}
void checkCollisions(vector<Bullet> &bullets,
                     vector<Enemy*> &enemies,
                     Player &player,
                     bool &gameOver,
                     Texture &explosionTexture,
                     vector<Explosion> &explosions,
                     Sound &smallSound,
                     Sound &bigSound,
                     VideoMode desktop,
                     vector<PowerUp> &powerups,
                     Texture &powerUpTexture,
                     vector<Bullet> &enemyBullets)
{
    // 1. Bullets vs Enemies
    for (auto b = bullets.begin(); b != bullets.end();) {
        bool hit = false;
        for (auto e = enemies.begin(); e != enemies.end();) {
            if (b->getBounds().intersects((*e)->getBounds())) {
                (*e)->takeDamage(15);
                explosions.emplace_back(explosionTexture, b->getPosition(), 0.05f);
                smallSound.setPitch(0.8f + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / 0.4f)));
                smallSound.play();
                
                if ((*e)->isDead()) {
                    float scale = (*e)->getExplosionScale();
                    explosions.emplace_back(explosionTexture, (*e)->getPosition(), scale);
                    bigSound.play();
                    score += 10;
                    if (rand() % 5 == 0) { 
                         powerups.emplace_back(powerUpTexture, (*e)->getPosition());
                    }
                    delete *e; 
                    e = enemies.erase(e);
                } else {
                    ++e;
                }
                hit = true;
                break; 
            } else {
                ++e;
            }
        }
        if (hit) b = bullets.erase(b);
        else ++b;
    }

    for (auto e = enemies.begin(); e != enemies.end();) {
        if (player.getBounds().intersects((*e)->getBounds())) {
            bigSound.play();
            gameOver = true;
        }

        if ((*e)->isOffScreen(desktop.height)) {
            past++;
            delete *e;
            e = enemies.erase(e);
        } else {
            ++e;
        }
    }
    for (int i = 0; i < enemyBullets.size(); i++) {
        if (player.getBounds().intersects(enemyBullets[i].getBounds())) {
            player.takeDamage(10);
            explosions.emplace_back(explosionTexture, player.getPosition(), 0.05f);
            enemyBullets.erase(enemyBullets.begin() + i);
            i--;

            if (player.getHealth() <= 0) {
                bigSound.play();
                gameOver = true;
            }
        }
    }
}
int Mainmenu(bool gamestarted)
{
    VideoMode desktop = VideoMode::getDesktopMode();
    RenderWindow menuWindow(desktop, "Main Menu", Style::Default);
    menuWindow.setFramerateLimit(60);

    Texture backgroundMenu;
    backgroundMenu.loadFromFile("assets/gameBackground.png");
    Sprite backgroundSprite(backgroundMenu);
    backgroundSprite.setScale((float)desktop.width / backgroundMenu.getSize().x, (float)desktop.height / backgroundMenu.getSize().y);

    Texture logo;
    logo.loadFromFile("assets/spaceinvaderlogo.png");
    Sprite logoSprite(logo);
    logoSprite.setPosition(desktop.width/2 - 225, desktop.height/2 - 400);

    Font font;
    font.loadFromFile("C:/Windows/Fonts/arial.ttf");

    Vector2f buttonSize(250, 70);
    float startY = desktop.height / 2 - 50;
    float centerX = desktop.width / 2 - buttonSize.x / 2;

    Button playButton(font, "PLAY GAME", buttonSize, {centerX, startY}, Color(30, 30, 30));
    Button highScoreButton(font, "HIGH SCORES", buttonSize, {centerX, startY + 100}, Color(30, 30, 30));
    Button exitButton(font, "EXIT", buttonSize, {centerX, startY + 200}, Color(30, 30, 30));

    while (menuWindow.isOpen())
    {
        Event event;
        while (menuWindow.pollEvent(event))
        {
            if (event.type == Event::Closed) menuWindow.close();

            if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left)
            {
                Vector2f mousePos = menuWindow.mapPixelToCoords(Mouse::getPosition(menuWindow));

                if (playButton.isHovered(mousePos)) { menuWindow.close(); return 1; }
                if (highScoreButton.isHovered(mousePos)) { return 2; }
                if (exitButton.isHovered(mousePos)) { menuWindow.close(); return 3; }
            }
        }

        Vector2f mousePos = menuWindow.mapPixelToCoords(Mouse::getPosition(menuWindow));
        playButton.update(mousePos);
        highScoreButton.update(mousePos);
        exitButton.update(mousePos);

        menuWindow.clear(Color::Black);
        menuWindow.draw(backgroundSprite);
        menuWindow.draw(logoSprite);
        
        playButton.render(menuWindow);
        highScoreButton.render(menuWindow);
        exitButton.render(menuWindow);
        
        menuWindow.display();
    }
    return 3;
}
void showHighScores(Font &font) {
    VideoMode desktop = VideoMode::getDesktopMode();
    RenderWindow scoreWindow(desktop, "High Scores", Style::Default);

    Text titleText("TOP 5 HIGH SCORES", font, 60);
    FloatRect r = titleText.getLocalBounds();
    titleText.setOrigin(r.width/2, r.height/2);
    titleText.setPosition(desktop.width/2, 150);

    Text scoreTexts[HIGH_SCORE_COUNT];
    for (int i = 0; i < HIGH_SCORE_COUNT; ++i) {
        scoreTexts[i].setFont(font);
        scoreTexts[i].setString(to_string(i + 1) + ".   " + to_string(highScores[i]));
        scoreTexts[i].setCharacterSize(40);
        FloatRect sr = scoreTexts[i].getLocalBounds();
        scoreTexts[i].setOrigin(sr.width/2, sr.height/2);
        scoreTexts[i].setPosition(desktop.width/2, 280 + i * 70);
    }

    Vector2f buttonSize(200, 60);
    Button backButton(font, "BACK", buttonSize, {desktop.width/2 - buttonSize.x/2, desktop.height - 200.0f}, Color(30,30,30));

    while (scoreWindow.isOpen()) {
        Event event;
        while (scoreWindow.pollEvent(event)) {
            if (event.type == Event::Closed) scoreWindow.close();
            if (event.type == Event::MouseButtonPressed) {
                 Vector2f mousePos = scoreWindow.mapPixelToCoords(Mouse::getPosition(scoreWindow));
                 if (backButton.isHovered(mousePos)) { scoreWindow.close(); return; }
            }
        }
        Vector2f mousePos = scoreWindow.mapPixelToCoords(Mouse::getPosition(scoreWindow));
        backButton.update(mousePos);

        scoreWindow.clear(Color(10, 10, 10)); 
        scoreWindow.draw(titleText);
        for (int i = 0; i < HIGH_SCORE_COUNT; ++i) scoreWindow.draw(scoreTexts[i]);
        backButton.render(scoreWindow);
        scoreWindow.display();
    }
}
void loadHighScores() {
    ifstream fin("assets/highScore.txt");
    if (fin.is_open()) {
        for (int i = 0; i < HIGH_SCORE_COUNT; ++i) {
            if (!(fin >> highScores[i])) highScores[i] = 0;
        }
        fin.close();
    }
}
void updateAndSaveHighScores(int newScore) {
    int insertIndex = -1;
    for (int i = 0; i < HIGH_SCORE_COUNT; ++i) {
        if (newScore > highScores[i]) { insertIndex = i; break; }
    }
    if (insertIndex != -1) {
        for (int i = HIGH_SCORE_COUNT - 2; i >= insertIndex; --i) highScores[i + 1] = highScores[i];
        highScores[insertIndex] = newScore;
        ofstream fout("assets/highScore.txt"); 
        if (fout.is_open()) {
            for (int i = 0; i < HIGH_SCORE_COUNT; ++i) fout << highScores[i] << endl;
            fout.close();
        }
    }
}