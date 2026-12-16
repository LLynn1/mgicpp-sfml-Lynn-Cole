
#ifndef SFML_GAME_H
#define SFML_GAME_H

#include <SFML/Graphics.hpp>

class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();
  bool init();
  void update(float dt);
  void render();
  void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
  void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
  void keyPressed(const sf::Event::KeyPressed* event);
  void keyReleased(const sf::Event::KeyReleased* event);
  void newAnimal();
 

 private:
  sf::RenderWindow& window;

  sf::Font font;
  sf::Text livesText{ font };
  sf::Text titleText{ font };
  sf::Text instructionsText{ font };
  sf::Text extraText{ font };
  sf::Text scoreText{ font };
  sf::Text turnLeftText{ font };
  sf::Text buttonText{ font };

  sf::RectangleShape button{ { 240.f, 70.f } };

  sf::Texture background_texture;
  sf::Sprite background = sf::Sprite(background_texture);

  sf::Sprite* character = nullptr;
  sf::Sprite* passport = nullptr;
  sf::Texture* animals = new sf::Texture[3];
  sf::Texture* passports = new sf::Texture[3];
  sf::Sprite* dragged = nullptr;
  sf::Vector2f drag_offset{};

  sf::Texture accept_button_texture;
  sf::Texture reject_button_texture;
  sf::Sprite* accept_button = nullptr;
  sf::Sprite* reject_button = nullptr;

  sf::Texture accept_stamp_texture;
  sf::Texture reject_stamp_texture;
  sf::Sprite* accept_stamp = nullptr;
  sf::Sprite* reject_stamp = nullptr;
  
  
  bool passport_accepted = false;
  bool passport_rejected = false;
  bool buttons_visible = false;
  bool should_accept;

  int lives;
  int score;
  int turnLeft;
  int days;
  int quota;

  void dragSprite(sf::Sprite* sprite);

  enum class GameState
  {
      MENU,
      PLAYING,
      GAMEOVER,
	  PAUSED,
      WIN
  };

  GameState current_state = GameState::MENU;

};

#endif // SFML_GAME_H
