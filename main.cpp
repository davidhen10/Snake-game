#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <algorithm>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int GRID_SIZE = 20;
const float SNAKE_SPEED = 0.1f;

enum class Direction { Up, Down, Left, Right };
enum class GameState { Start, Playing, GameOver };

struct SnakeSegment {
    int x, y;
    SnakeSegment(int x, int y) : x(x), y(y) {}
};

class Game {
private:
    sf::RenderWindow window;
    std::vector<SnakeSegment> snake;
    Direction direction;
    sf::Vector2i food;
    sf::Font font;
    sf::Text scoreText;
    sf::Text highScoreText;
    sf::Text messageText;
    int score;
    int highScore;
    sf::Clock clock;
    float elapsedTime;
    GameState gameState;

    void spawnFood() {
        food.x = rand() % (WINDOW_WIDTH / GRID_SIZE);
        food.y = rand() % (WINDOW_HEIGHT / GRID_SIZE);
    }

    void reset() {
        snake.clear();
        snake.emplace_back(WINDOW_WIDTH / (2 * GRID_SIZE), WINDOW_HEIGHT / (2 * GRID_SIZE));
        direction = Direction::Right;
        score = 0;
        spawnFood();
        gameState = GameState::Playing;
    }

    void move() {
        SnakeSegment& head = snake.front();
        SnakeSegment newHead = head;

        switch (direction) {
            case Direction::Up:    newHead.y--; break;
            case Direction::Down:  newHead.y++; break;
            case Direction::Left:  newHead.x--; break;
            case Direction::Right: newHead.x++; break;
        }

        if (newHead.x < 0 || newHead.x >= WINDOW_WIDTH / GRID_SIZE ||
            newHead.y < 0 || newHead.y >= WINDOW_HEIGHT / GRID_SIZE) {
            gameState = GameState::GameOver;
            return;
        }

        for (size_t i = 1; i < snake.size(); ++i) {
            if (newHead.x == snake[i].x && newHead.y == snake[i].y) {
                gameState = GameState::GameOver;
                return;
            }
        }

        snake.insert(snake.begin(), newHead);

        if (newHead.x == food.x && newHead.y == food.y) {
            score++;
            spawnFood();
        } else {
            snake.pop_back();
        }
    }

    void handleInput() {
        if (gameState == GameState::Playing) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && direction != Direction::Down)
                direction = Direction::Up;
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && direction != Direction::Up)
                direction = Direction::Down;
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && direction != Direction::Right)
                direction = Direction::Left;
            else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && direction != Direction::Left)
                direction = Direction::Right;
        } else if (gameState == GameState::Start || gameState == GameState::GameOver) {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
                reset();
        }
    }

    void draw() {
        window.clear(sf::Color::Black);

        if (gameState == GameState::Playing) {
            for (const auto& segment : snake) {
                sf::RectangleShape shape(sf::Vector2f(GRID_SIZE - 1, GRID_SIZE - 1));
                shape.setPosition(segment.x * GRID_SIZE, segment.y * GRID_SIZE);
                shape.setFillColor(sf::Color::Green);
                window.draw(shape);
            }

            sf::RectangleShape foodShape(sf::Vector2f(GRID_SIZE - 1, GRID_SIZE - 1));
            foodShape.setPosition(food.x * GRID_SIZE, food.y * GRID_SIZE);
            foodShape.setFillColor(sf::Color::Red);
            window.draw(foodShape);

            scoreText.setString("Score: " + std::to_string(score));
            window.draw(scoreText);

            highScoreText.setString("High Score: " + std::to_string(highScore));
            window.draw(highScoreText);
        } else if (gameState == GameState::Start) {
            messageText.setString("SNAKE GAME\n\nPress SPACE to start\n\nHigh Score: " + std::to_string(highScore));
            window.draw(messageText);
        } else if (gameState == GameState::GameOver) {
            messageText.setString("GAME OVER\n\nScore: " + std::to_string(score) + 
                                  "\nHigh Score: " + std::to_string(highScore) + 
                                  "\n\nPress SPACE to restart");
            window.draw(messageText);
        }

        window.display();
    }

    void loadHighScore() {
        std::ifstream file("highscore.txt");
        if (file.is_open()) {
            file >> highScore;
            file.close();
        }
    }

    void saveHighScore() {
        std::ofstream file("highscore.txt");
        if (file.is_open()) {
            file << highScore;
            file.close();
        }
    }

public:
    Game() : window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Snake Game"), 
             score(0), highScore(0), elapsedTime(0), gameState(GameState::Start) {
        srand(static_cast<unsigned>(time(nullptr)));
        
        if (!font.loadFromFile("arial.ttf")) {
            throw std::runtime_error("Failed to load font");
        }
        
        scoreText.setFont(font);
        scoreText.setCharacterSize(20);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(10, 10);
        
        highScoreText.setFont(font);
        highScoreText.setCharacterSize(20);
        highScoreText.setFillColor(sf::Color::White);
        highScoreText.setPosition(10, 40);
        
        messageText.setFont(font);
        messageText.setCharacterSize(30);
        messageText.setFillColor(sf::Color::White);
        messageText.setPosition(WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 2 - 100);
        
        loadHighScore();
    }

    void run() {
        while (window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    window.close();
            }

            handleInput();

            if (gameState == GameState::Playing) {
                elapsedTime += clock.restart().asSeconds();
                if (elapsedTime >= SNAKE_SPEED) {
                    move();
                    elapsedTime = 0;
                }

                if (gameState == GameState::GameOver) {
                    if (score > highScore) {
                        highScore = score;
                        saveHighScore();
                    }
                }
            } else {
                clock.restart();
            }

            draw();
        }
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}