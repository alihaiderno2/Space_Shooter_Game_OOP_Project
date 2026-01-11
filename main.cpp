#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <fstream>
#include "UserManger.h"
#include "User.h"
#include "Button.h"
#include "InputBox.h"

using namespace sf;
using namespace std;
bool LoginMenu(UserManager &userMgr, User* &currentUser);

int main()
{
    srand(time(0));
    UserManager userMgr;
    User* loggedInUser = nullptr;

    if (!LoginMenu(userMgr, loggedInUser)) {
        return 0; 
    }

    cout << "User Logged In: " << loggedInUser->getName() << endl;
    cout << "High Score: " << loggedInUser->getHighscore() << endl;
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