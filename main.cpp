#include <SFML/Graphics.hpp>
#include <iostream>
#include <optional>
#include <random>
#include <string>

#define FRAME_RATE 60
#define WINDOW_WIDTH 400
#define WINDOW_HEIGHT 400

class EnemyAgent
{
    static bool areShapesAligned()
    {
        sf::Rect<float> referenceRect = reference->getGlobalBounds();
        sf::Rect<float> actorRect = actor->getGlobalBounds();
        
        return (
            referenceRect.position.y >= actorRect.position.y &&
            referenceRect.position.y + referenceRect.size.y <= 
            actorRect.position.y + actorRect.size.y
        );
    }
    
    static bool itIstime()
    {
        sf::Rect<float> referenceRect = reference->getGlobalBounds();
        return referenceRect.size.x + referenceRect.position.x >= windowHalfX;
    }
    
    static short getDirection()
    {
        sf::Rect<float> referenceRect = reference->getGlobalBounds();
        sf::Rect<float> actorRect = actor->getGlobalBounds();
        
        if (referenceRect.position.y < actorRect.position.y) return -1;
        return 1;
    }
    
public:
    static float* referenceSpeed;
    static float movementSpeed;
    static sf::Shape* reference;
    static sf::Shape* actor;
    static int windowHalfX;
    
    static void decide()
    {
        if (areShapesAligned()) return;
        if (*referenceSpeed < 0) return;
        actor->move({0, getDirection() * movementSpeed});
    }
};

float EnemyAgent::movementSpeed = 0;
float* EnemyAgent::referenceSpeed = nullptr;
sf::Shape* EnemyAgent::reference = nullptr;
sf::Shape* EnemyAgent::actor = nullptr;
int EnemyAgent::windowHalfX = 0;

bool areShapesColliding(sf::Shape &a, sf::Shape &b)
{
    return (bool)a.getGlobalBounds().findIntersection(b.getGlobalBounds());
}

bool isShapeOutY(sf::Shape &shape, sf::RenderWindow& window)
{
    sf::Rect shapeRect = shape.getGlobalBounds();
    return (
        shape.getPosition().y <= 0 ||
        shape.getPosition().y + shapeRect.size.y >= window.getSize().y
    );
}

bool isShapeOutX(sf::Shape &shape, sf::RenderWindow& window)
{
    sf::Rect shapeRect = shape.getGlobalBounds();
    return (
        shape.getPosition().x <= 0 ||
        shape.getPosition().x + shapeRect.size.x >= window.getSize().x
    );
}

int main()
{
    const float ballBasicSpeed = 300.0 / FRAME_RATE;
    const float playerMovement = ballBasicSpeed * 1.4;
    const float ballRadius = 10.0;
    const int barHeight = 70;
    const int barWidth = 10;
    const int ballSpawnRange = WINDOW_HEIGHT / 4;
    
    std::random_device device;
    std::mt19937 rng(device());
    std::uniform_int_distribution<std::mt19937::result_type> dist(1, ballSpawnRange);
    
    int ballStartingPoint = ballSpawnRange + dist(rng);
    float xBallSpeed = ballSpawnRange % 2 ? -ballBasicSpeed : ballBasicSpeed;
    float yBallSpeed = ballBasicSpeed*0.75;
    float yPlayerMovement = 0;
    bool gameStarted = 0;

    sf::RenderWindow window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Pong!", sf::Style::Close);
    sf::VideoMode desktop = sf::VideoMode::getDesktopMode();    
    window.setFramerateLimit(60);
    window.setPosition(
        sf::Vector2i(
            desktop.size.x,
            desktop.size.y/2 - window.getSize().y/2
        )
    );
    
    sf::Font font;
    if (!font.openFromFile("ARIAL.TTF")) return 1;
    sf::Text text(font);
    
    text.setString("0");
    text.setCharacterSize(24);
    text.setFillColor(sf::Color::Green);
    text.setStyle(sf::Text::Bold);
    
    sf::CircleShape ball(10.f);
    ball.setFillColor(sf::Color::White);
    ball.setPosition(sf::Vector2f(
        window.getSize().x/2.0 - ballRadius/2, 
        ballStartingPoint
    ));

    sf::RectangleShape player({barWidth, barHeight});
    player.setFillColor(sf::Color::Blue);
    player.setPosition(sf::Vector2f(
        0, window.getSize().y/2.0 - barHeight/2.0
    ));

    sf::RectangleShape enemy({barWidth, barHeight});
    enemy.setFillColor(sf::Color::Red);
    enemy.setPosition(sf::Vector2f(
        window.getSize().x-barWidth,
        window.getSize().y/2.0 - barHeight/2.0
    ));

    EnemyAgent::actor = &enemy;
    EnemyAgent::reference = &ball;
    EnemyAgent::windowHalfX = window.getSize().x/2;
    EnemyAgent::movementSpeed = playerMovement*0.8;
    EnemyAgent::referenceSpeed = &xBallSpeed;
    
    std::cout << "Press 'Space' on the window to start!";
    
    while (window.isOpen())
    {
        while(const std::optional event = window.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
                window.close();
            
            if (const sf::Event::KeyReleased *keyReleased = event->getIf<sf::Event::KeyReleased>())
                switch (keyReleased->scancode) {
                    case sf::Keyboard::Scancode::W:
                        yPlayerMovement = 0;
                        break;
                    case sf::Keyboard::Scancode::S:
                        yPlayerMovement = 0;
                        break;
                    default:
                        break;
                }
            
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                yPlayerMovement = -playerMovement;
            
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                yPlayerMovement = playerMovement;
            
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
                gameStarted = 1;
        }
        
        
        text.setPosition(sf::Vector2f(
            window.getSize().x/2.0 - text.getLocalBounds().size.x/2,
            WINDOW_HEIGHT/50.0
        ));
        
        if (!gameStarted) continue;

        player.move({0, yPlayerMovement});
        EnemyAgent::decide();
        ball.move({xBallSpeed, yBallSpeed});
        
        if (isShapeOutY(ball, window))
            yBallSpeed = -yBallSpeed;

        if (isShapeOutX(ball, window))
            window.close();

        if (areShapesColliding(player, ball) && xBallSpeed < 0)
        {
            int newScore = std::stoi(text.getString().toAnsiString())+1;
            text.setString(std::to_string(newScore));
            xBallSpeed = -xBallSpeed;
        }
        
        if (areShapesColliding(enemy, ball) && xBallSpeed > 0)
            xBallSpeed = -(xBallSpeed*1.01);
        
        window.clear();
        window.draw(ball);
        window.draw(player);
        window.draw(enemy);
        window.draw(text);
        window.display();
    }
    
    return 0;
}
