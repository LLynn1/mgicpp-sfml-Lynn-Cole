
#include "Game.h"
#include <iostream>

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL)); //seeds random number generator with the current time
}

Game::~Game()
{
	delete[] animals;
	delete[] passports;

	delete character;
	delete passport;

	delete accept_button;
	delete reject_button;

	delete accept_stamp;
	delete reject_stamp;
}

// We call this once after the game class is instantiated
bool Game::init()
{
	if (!background_texture.loadFromFile("../Data/Images/WhackaMole Worksheet/background.png"))
	{
		std::cout << "Failed to load background texture" << std::endl;
		return false;
	}
	background.setTexture(background_texture);

	if (!accept_button_texture.loadFromFile("../Data/Images/Critter Crossing/accept button.png") || !reject_button_texture.loadFromFile("../Data/Images/Critter Crossing/reject button.png"))
	{
		std::cout << "Failed to load decision buttons\n";
		return false;
	}

	if (!font.openFromFile("../Data/Fonts/OpenSans-Bold.ttf"))
	{
		std::cout << "Failed to load font" << std::endl;
		return false;
	}

	titleText.setString("Critter Crossing");
	titleText.setCharacterSize(48);
	titleText.setFillColor(sf::Color::White);
	titleText.setOutlineColor(sf::Color::Black);
	titleText.setOutlineThickness(2.f);
	titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });

	instructionsText.setString("						Click the accept button if the animal\n			matches the passport, or the reject button if it doesn't.");
	instructionsText.setCharacterSize(24);
	instructionsText.setFillColor(sf::Color::White);
	instructionsText.setPosition({ window.getSize().x / 2 - instructionsText.getLocalBounds().size.x / 2, 300.f });

	scoreText.setString("Score:");
	scoreText.setCharacterSize(24);
	scoreText.setFillColor(sf::Color::White);
	scoreText.setOutlineColor(sf::Color::Black);
	scoreText.setOutlineThickness(2.f);
	scoreText.setPosition({ 10.f, 20.f });

	turnLeftText.setString("Turns Left:");
	turnLeftText.setCharacterSize(24);
	turnLeftText.setFillColor(sf::Color::White);
	turnLeftText.setOutlineColor(sf::Color::Black);
	turnLeftText.setOutlineThickness(2.f);
	turnLeftText.setPosition({ 10.f, 60.f });

	livesText.setString("Lives: 3");
	livesText.setCharacterSize(24);
	livesText.setFillColor(sf::Color::White);
	livesText.setOutlineColor(sf::Color::Black);
	livesText.setOutlineThickness(2.f);
	livesText.setPosition({ 10.f, 100.f });

	extraText.setFillColor(sf::Color::White);
	extraText.setCharacterSize(24);
	extraText.setPosition({ 10.f, 140.f });

	
	button.setPosition({ 500.f, 300.f });
	button.setFillColor(sf::Color(139, 69, 19));
	button.setOutlineColor(sf::Color::Black);
	button.setOutlineThickness(2.f);

	buttonText.setString("Start");
	buttonText.setCharacterSize(28);
	buttonText.setFillColor(sf::Color::White);
	buttonText.setOutlineColor(sf::Color::Black);
	buttonText.setOutlineThickness(2.f);
	buttonText.setPosition({ 500.f, 415.f });
	

	accept_button = new sf::Sprite(accept_button_texture);
	reject_button = new sf::Sprite(reject_button_texture);


	accept_stamp_texture.loadFromFile("../Data/Images/Critter Crossing/accept.png");
	reject_stamp_texture.loadFromFile("../Data/Images/Critter Crossing/reject.png");

	accept_stamp = new sf::Sprite(accept_stamp_texture);
	reject_stamp = new sf::Sprite(reject_stamp_texture);

	accept_button->setScale({ 0.65f, 0.65f });
	reject_button->setScale({ 0.65f, 0.65f });
	accept_button->setPosition({ 820.f, 300.f });
	reject_button->setPosition({ 820.f, 390.f });

	animals[0].loadFromFile("../Data/Images/Critter Crossing/penguin.png");
	animals[1].loadFromFile("../Data/Images/Critter Crossing/elephant.png");
	animals[2].loadFromFile("../Data/Images/Critter Crossing/moose.png");

	passports[0].loadFromFile("../Data/Images/Critter Crossing/penguin passport.png");
	passports[1].loadFromFile("../Data/Images/Critter Crossing/elephant passport.png");
	passports[2].loadFromFile("../Data/Images/Critter Crossing/moose passport.png");

	character = new sf::Sprite(animals[0]);
	passport = new sf::Sprite(passports[0]);

	character->setScale({ 1.8f, 1.8f });
	character->setPosition(sf::Vector2f(window.getSize().x / 12,window.getSize().y / 12));

	passport->setScale({ 0.6f, 0.6f });
	passport->setPosition(sf::Vector2f(window.getSize().x / 2,window.getSize().y / 3));

	days = 0;
	score = 0;
	turnLeft = 5;
	lives = 3;
	quota = 50;

	newAnimal();
	
  return true;
}

void Game::update(float dt)
{
	dragSprite(dragged);

	if (lives <= 0)
	{
		current_state = GameState::GAMEOVER;
	}

	if (turnLeft <= 0)
	{
		if (score >= quota)
		{
			current_state = GameState::WIN;
			days++;
			turnLeft = 5 + days;
			quota = 50 + (days * 15);
			std::cout << "Day " << days << " completed. New quota: " << quota << std::endl;
		}

		else if(score < quota)
		{
			current_state = GameState::GAMEOVER;
		}

		
	}

	if (current_state == GameState::PLAYING)
	{
		livesText.setString("Lives: " + std::to_string(lives));
		scoreText.setString("Score: " + std::to_string(score) + " / " + std::to_string(quota));
		turnLeftText.setString("Turns Left: " + std::to_string(turnLeft));
	}

	const auto bounds = buttonText.getGlobalBounds();

	button.setPosition({bounds.position.x + bounds.size.x / 2.f - button.getSize().x / 2.f,bounds.position.y + bounds.size.y / 2.f - button.getSize().y / 2.f});
}

// Runs after update, use it to tell the window what to draw this frame
void Game::render()
{
	if (current_state == GameState::MENU)
	{
		window.clear(sf::Color::Color(0, 0, 139));
		window.draw(background);
		titleText.setString("Critter Crossing");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);
		instructionsText.setPosition ({ window.getSize().x / 2 - instructionsText.getLocalBounds().size.x / 2, 350.f });
		window.draw(instructionsText);
		//extraText.setString("Press Enter to Start");
		//extraText.setCharacterSize(24);
		//extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 300.f });
		//window.draw(extraText); 
		buttonText.setString("Start");
		buttonText.setCharacterSize(28);
		buttonText.setPosition({ 500.f, 290.f });
		window.draw(button);
		window.draw(buttonText);
		return;
	}

	if (current_state == GameState::PLAYING)
	{
		window.clear();
		window.draw(background);
		window.draw(*character);
		window.draw(*passport);
		window.draw(livesText);
		window.draw(scoreText);
		window.draw(turnLeftText);

		if (buttons_visible)
		{
			window.draw(*accept_button);
			window.draw(*reject_button);
		}

		if (passport_accepted)
		{
			accept_stamp->setPosition(passport->getPosition() + sf::Vector2f(140.f, 300.f));
			window.draw(*accept_stamp);
		}

		if (passport_rejected)
		{
			reject_stamp->setPosition(passport->getPosition() + sf::Vector2f(140.f, 300.f));
			window.draw(*reject_stamp);
		}
	}

	if (current_state == GameState::PAUSED)
	{
		window.clear(sf::Color::Color(139, 139, 0));
		window.draw(background);
		titleText.setString("PAUSED");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);
		//extraText.setString("Press Enter to continue");
		//extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 300.f });
		//extraText.setCharacterSize(24);
		//window.draw(extraText);
		buttonText.setString("Resume");
		buttonText.setPosition({ 480.f, 290.f });
		window.draw(button);
		window.draw(buttonText);
		window.draw(instructionsText);
		return;
	}

	if (current_state == GameState::GAMEOVER)
	{
		window.clear(sf::Color::Color(139, 0, 0));
		window.draw(background);
		titleText.setString("Game Over");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);
		extraText.setString("You have failed to meet your quota of " + std::to_string(quota) + " points");
		extraText.setCharacterSize(24);
		extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 350.f });
		window.draw(extraText);
		//extraText.setString("Press Enter to return to the menu");
		//extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 350.f });
		//window.draw(extraText);
		buttonText.setString("Resume");
		buttonText.setPosition({ 480.f, 290.f });
		window.draw(button);
		window.draw(buttonText);
		extraText.setString("You survived to day " + std::to_string(days));
		extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 400.f });
		window.draw(extraText);
		return;
	}

	if (current_state == GameState::WIN)
	{
		window.clear(sf::Color::Color(0, 139, 0));
		window.draw(background);
		titleText.setString("Day Completed");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);
		extraText.setString("You have completed day " + std::to_string(days) + " and met your quota of " + std::to_string(quota) + " points");
		extraText.setCharacterSize(24);
		extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 350.f });
		window.draw(extraText);
		//extraText.setString("Press any key to Enter the next day");
		//extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 300.f });
		//window.draw(extraText);
		buttonText.setString("Next Day");
		buttonText.setPosition({ 480.f, 290.f });
		window.draw(button);
		window.draw(buttonText);
		return;
	}
}

void Game::newAnimal()
{
	int animal_index = rand() % 3;
	int passport_index = rand() % 3;
	character->setTexture(animals[animal_index], true);
	passport->setTexture(passports[passport_index]);

	if (animal_index == passport_index)
	{
		should_accept = true;
	}

	else
	{
		should_accept = false;
	}

	character->setTexture(animals[animal_index], true);
	character->setScale({ 1.8f, 1.8f });
	character->setPosition(sf::Vector2f(window.getSize().x / 12, window.getSize().y / 12));
	
	passport->setTexture(passports[passport_index]);
	passport->setScale({ 0.6f, 0.6f });
	passport->setPosition(sf::Vector2f( window.getSize().x / 2, window.getSize().y / 3));

	passport_accepted = false;
	passport_rejected = false;

	turnLeft--;
	turnLeftText.setString("Turns Left: " + std::to_string(turnLeft));
	window.draw(turnLeftText);
}

void Game::dragSprite(sf::Sprite* sprite)
{
	if (sprite != nullptr)
	{
		sf::Vector2i mouse_position = sf::Mouse::getPosition(window);
		sf::Vector2f mouse_positionf = static_cast<sf::Vector2f>(mouse_position);

		sf::Vector2f drag_position = mouse_positionf - drag_offset;
		sprite->setPosition({ drag_position.x, drag_position.y });
	}
}

void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	// Event contains mouse position and which button was clicked
	// Don't need to extract position to a variable like this, this is just to show you it's a Vector2i

	sf::Vector2i position = event->position;

	if (event->button == sf::Mouse::Button::Right)
	{
		buttons_visible = !buttons_visible;
	}

	if (event->button == sf::Mouse::Button::Left)
	{
		sf::Vector2f click = static_cast<sf::Vector2f>(event->position);

		if (buttons_visible && accept_button->getGlobalBounds().contains(click))
		{
			passport_accepted = true;
			passport_rejected = false;
			buttons_visible = false;
			std::cout << "Decision selected: ACCEPT" << std::endl;
		}

		else if (buttons_visible && reject_button->getGlobalBounds().contains(click))
		{
			passport_accepted = false;
			passport_rejected = true;
			buttons_visible = false;
			std::cout << "Decision selected: REJECT" << std::endl;
		}

		else if (passport->getGlobalBounds().contains(click))
		{
			dragged = passport;
			drag_offset = click - passport->getPosition();
		}

		if (button.getGlobalBounds().contains(click))
		{
			if (current_state == GameState::MENU || current_state == GameState::PAUSED || current_state == GameState::WIN)
			{
				current_state = GameState::PLAYING;
			}

			else if (current_state == GameState::GAMEOVER)
			{
				init();
				current_state = GameState::MENU;
			}
		}

	}

}

//Works the same as MouseButtonPressed
//Called by event polling when a MouseButtonReleased event is found

void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	if (event->button == sf::Mouse::Button::Left)
	{
		bool was_dragging_passport = (dragged == passport);
		dragged = nullptr;

		if (was_dragging_passport && passport->getPosition().x < 100.f && passport->getPosition().y < 100.f)
		{
			if (!passport_accepted && !passport_rejected)
			{
				std::cout << "Passport needs a stamp first" << std::endl;
			}
			else
			{
				bool correct = (passport_accepted == should_accept);

				if (correct)
				{
					std::cout << "Correct decision" << std::endl;
					score += 15;
				}
				else
				{
					std::cout << "Wrong decision" << std::endl;
					lives--;
				}

				newAnimal();
			}
		}
	}
}

// Called by event polling when a KeyPressed event is found
void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	// You can tell which button was pressed by the scancode to SFML's definitions of keyboard keys
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was pressed
	}

	if (event->scancode == sf::Keyboard::Scancode::Escape)
	{
		window.close();
	}

	if (event->scancode == sf::Keyboard::Scancode::P)
	{
		if (current_state == GameState::PLAYING)
		{
			current_state = GameState::PAUSED;
		}
		else if (current_state == GameState::PAUSED)
		{
			current_state = GameState::PLAYING;
		}
	}
	
	if (event->scancode == sf::Keyboard::Scancode::Enter && (current_state == GameState::PAUSED || current_state == GameState::WIN || current_state == GameState::MENU))
	{
		current_state = GameState::PLAYING;
	}
	if (event->scancode == sf::Keyboard::Scancode::Enter && current_state == GameState::GAMEOVER)
	{
		init();
		current_state = GameState::MENU;
	}

	// Testing GameSate
	if (event->scancode == sf::Keyboard::Scancode::Num1)
	{
		current_state = GameState::MENU;
	}
	if (event->scancode == sf::Keyboard::Scancode::Num2)
	{
		current_state = GameState::PLAYING;
	}
	if (event->scancode == sf::Keyboard::Scancode::Num3)
	{
		current_state = GameState::GAMEOVER;
	}
	if (event->scancode == sf::Keyboard::Scancode::Num4)
	{
		current_state = GameState::WIN;
	}
	if (event->scancode == sf::Keyboard::Scancode::Num5)
	{
		current_state = GameState::PAUSED;
	}

}

// Called by event polling when a KeyReleased event is found
void Game::keyReleased(const sf::Event::KeyReleased* event)
{
	// Works the same way as KeyPressed
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was released
	}

}


