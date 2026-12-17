
#ifndef SFML_GAME_H
#define SFML_GAME_H
#include "Button.h"
#include <string>
#include <SFML/Graphics.hpp>
#include <memory>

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
  std::unique_ptr<Button> startButton;
  std::unique_ptr<Button> exitButton;
  std::unique_ptr<Button> upgrade1Button;
  std::unique_ptr<Button> upgrade2Button;   
  std::unique_ptr<Button> upgrade3Button;   
  std::unique_ptr<Button> nameButton;
  std::unique_ptr<Button> dobButton;
   

  sf::RenderWindow& window;

  sf::Font font;
  sf::Text livesText{ font };
  sf::Text titleText{ font };
  sf::Text instructionsText{ font };
  sf::Text extraText{ font };
  sf::Text cashText{ font };
  sf::Text turnLeftText{ font };
  sf::Text speechText{ font };
  sf::Text passportText{ font };

  sf::Texture wood_texture;
  sf::Sprite wood = sf::Sprite(wood_texture);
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

  std::string animals_names[10];
  std::string animals_dobs[10];

  int animal_name_index;
  int passport_name_index;
  int animal_dob_index;
  int passport_dob_index;

  int lives;
  int cash;
  int maxCash;
  int pay;
  int turnLeft;
  int days;
  int quota;
  int upgrade1Cost = 10;
  int upgrade2Cost = 15;
  int upgrade3Cost = 20;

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
