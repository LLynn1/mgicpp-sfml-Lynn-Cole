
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
	if (!wood_texture.loadFromFile("../Data/Images/kenney_physicspack/PNG/Wood elements/elementWood011.png"))
	{
		std::cout << "Failed to load wood texture" << std::endl;
		return false;
	}
	

	if (!background_texture.loadFromFile("../Data/Images/WhackaMole Worksheet/background.png"))
	{
		std::cout << "Failed to load background texture" << std::endl;
		return false;
	}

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

	background.setTexture(background_texture, true);
	background.setScale({ 1.0f * window.getSize().x / background.getLocalBounds().size.x, 1.0f * window.getSize().y / background.getLocalBounds().size.y });
	wood.setTexture(wood_texture, true);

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

	cashText.setString("cash:");
	cashText.setCharacterSize(24);
	cashText.setFillColor(sf::Color::White);
	cashText.setOutlineColor(sf::Color::Black);
	cashText.setOutlineThickness(2.f);
	cashText.setPosition({ 10.f, 20.f });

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
	
	speechText.setFillColor(sf::Color::White);
	speechText.setCharacterSize(24);
	speechText.setOutlineColor(sf::Color::Black);
	speechText.setOutlineThickness(2.f);

	passportText.setCharacterSize(14);
	passportText.setOutlineColor(sf::Color::Black);
	passportText.setOutlineThickness(1.f);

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


	animals_names[0] = "Charlie";
	animals_names[1] = "Oliver";
	animals_names[2] = "Milo";
	animals_names[3] = "Teddy";
	animals_names[4] = "Benny";
	animals_names[5] = "Archie";
	animals_names[6] = "Poppy";
	animals_names[7] = "Daisy";
	animals_names[8] = "Rosie";
	animals_names[9] = "Freddie";

	animals_dobs[0] = "14/03/2015";
	animals_dobs[1] = "27/11/1998";
	animals_dobs[2] = "05/07/2020";
	animals_dobs[3] = "19/02/2012";
	animals_dobs[4] = "30/08/2001";
	animals_dobs[5] = "11/12/2017";
	animals_dobs[6] = "22/05/1995";
	animals_dobs[7] = "03/10/2010";
	animals_dobs[8] = "16/01/2022";
	animals_dobs[9] = "09/06/2005";

	character = new sf::Sprite(animals[0]);
	passport = new sf::Sprite(passports[0]);

	character->setScale({ 1.8f, 1.8f });
	character->setPosition(sf::Vector2f(window.getSize().x / 12,window.getSize().y / 12));

	passport->setScale({ 0.6f, 0.6f });
	passport->setPosition(sf::Vector2f(window.getSize().x / 2,window.getSize().y / 3));

	startButton = std::make_unique<Button>(font, "Start", sf::Vector2f(420.f, 300.f), sf::Vector2f(240.f, 70.f));
	exitButton = std::make_unique<Button>(font, "Exit", sf::Vector2f(420.f, 400.f), sf::Vector2f(240.f, 70.f));

	upgrade1Button = std::make_unique<Button>(font, "Extra Animal", sf::Vector2f(120.f, 250.f), sf::Vector2f(240.f, 70.f));
	upgrade2Button = std::make_unique<Button>(font, "Extra Life", sf::Vector2f(120.f, 350.f), sf::Vector2f(240.f, 70.f));
	upgrade3Button = std::make_unique<Button>(font, "Pay Increase", sf::Vector2f(120.f, 450.f), sf::Vector2f(240.f, 70.f));

	nameButton = std::make_unique<Button>(font, "Name?", sf::Vector2f(820.f, 50.f), sf::Vector2f(240.f, 70.f));
	dobButton = std::make_unique<Button>(font, "DOB?", sf::Vector2f(820.f, 150), sf::Vector2f(240.f, 70.f));

	days = 0;
	cash = 0;
	maxCash = 0;
	pay = 10;
	turnLeft = 6;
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
		if (cash >= quota)
		{
			maxCash =+ pay;
			days++;
			current_state = GameState::WIN;
			newAnimal();
			turnLeft = 5 + days;
			quota = 50 + (days * 15);
			std::cout << "Day " << days << " completed. New quota: " << quota << std::endl;
		}

		else if(cash < quota)
		{
			current_state = GameState::GAMEOVER;
		}

	}

	if (current_state == GameState::PLAYING)
	{
		livesText.setString("Lives: " + std::to_string(lives));
		cashText.setString("quota: " + std::to_string(cash) + " / " + std::to_string(quota));
		turnLeftText.setString("Turns Left: " + std::to_string(turnLeft));
		passportText.setPosition({ passport->getPosition().x + 120.f, passport->getPosition().y + 240.f });
	}

}

// Runs after update, use it to tell the window what to draw this frame
void Game::render()
{
	if (current_state == GameState::MENU)
	{
		window.clear(sf::Color::Color(0, 0, 139));
		background.setColor(sf::Color(100, 100, 100));
		window.draw(background);
		titleText.setString("Critter Crossing");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);
		instructionsText.setPosition({ window.getSize().x / 2 - instructionsText.getLocalBounds().size.x / 2, 200.f });
		window.draw(instructionsText);

		startButton->draw(window);
		exitButton->draw(window);

		return;
	}

	if (current_state == GameState::PLAYING)
	{
		window.clear();
		background.setColor(sf::Color(255, 255, 255));
		background.setPosition({ 0.f, -200.f });
		window.draw(background);
		window.draw(*character);
		background.setPosition({ 0.f, 0.f });
		wood.setPosition({ -50.f, window.getSize().y - wood.getLocalBounds().size.y * 4.6f });
		wood.setScale({ 8.5f, 5.f });
		window.draw(wood);

		window.draw(*passport);
		window.draw(passportText);
		window.draw(livesText);
		window.draw(cashText);
		window.draw(turnLeftText);
		if (speechText.getString() != "")
		{
			window.draw(speechText);
		}

		titleText.setString("Day " + std::to_string(days));
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		titleText.setCharacterSize(48);
		window.draw(titleText);

		if (days >= 1)
		{
			nameButton->draw(window);
		}

		if (days >= 2)
		{
			dobButton->draw(window);
		}
		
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
		background.setColor(sf::Color(100, 100, 100));
		character->setColor(sf::Color(100, 100, 100));
		wood.setColor(sf::Color(100, 100, 100));

		window.draw(background);
		window.draw(wood);
		window.draw(*character);

		wood.setColor(sf::Color(255, 255, 255));
		character->setColor(sf::Color(255, 255, 255));
		titleText.setString("PAUSED");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);

		window.draw(livesText);
		window.draw(cashText);
		window.draw(turnLeftText);

		startButton->setLabel("Resume");
		startButton->draw(window);

		exitButton->draw(window);
		
		return;
	}

	if (current_state == GameState::GAMEOVER)
	{
		window.clear(sf::Color::Color(139, 0, 0));
		background.setColor(sf::Color(200, 100, 100));
		window.draw(background);
		titleText.setString("Game Over");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);

		extraText.setString("You have failed to meet your quota of " + std::to_string(quota) + " Cash" + "\n					Total cash generated: " + std::to_string(maxCash));
		extraText.setCharacterSize(24);
		extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 150.f });
		window.draw(extraText);

		extraText.setString("You survived to day " + std::to_string(days));
		extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 250.f });
		window.draw(extraText);

		startButton->setLabel("Return to Menu");
		startButton->draw(window);
		return;
	}

	if (current_state == GameState::WIN)
	{
		window.clear(sf::Color::Color(0, 139, 0));
		background.setColor(sf::Color(100, 100, 100));
		window.draw(background);
		titleText.setString("Day Completed");
		titleText.setPosition({ window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 20.f });
		window.draw(titleText);

		extraText.setString("You have completed day " + std::to_string(days) + " and met your quota of " + std::to_string(quota) + " points");
		extraText.setCharacterSize(24);
		extraText.setPosition({ window.getSize().x / 2 - extraText.getLocalBounds().size.x / 2, 150.f });
		window.draw(extraText);

		startButton->setPosition(sf::Vector2f({window.getSize().x / 2 - titleText.getLocalBounds().size.x / 2, 600.f }));
		startButton->setLabel("Next Day");
		startButton->draw(window);

		upgrade1Button->draw(window);
		extraText.setString("One more animal a day. Cost: " + std::to_string(upgrade1Cost));
		extraText.setPosition({ 400.f, 260.f });
		window.draw(extraText);

		upgrade2Button->draw(window);
		extraText.setString("One more life. Cost: " + std::to_string(upgrade2Cost));
		extraText.setPosition({ 400.f, 360.f });
		window.draw(extraText);

		upgrade3Button->draw(window);
		extraText.setString("Pay increase. Cost: " + std::to_string(upgrade3Cost));
		extraText.setPosition({ 400.f, 460.f });
		window.draw(extraText);

		cashText.setString("Cash: " + std::to_string(cash));
		window.draw(cashText);
		return;
	}
}


void Game::newAnimal()
{
	speechText.setString("");

	int animal_index = rand() % 3;
	int name_index = rand() % 10;
	int dob_index = rand() % 10;
	int passport_index = animal_index;
	int roll = rand() % 100;
	int wrongCount;

	animal_name_index = name_index;
	animal_dob_index = dob_index;
	
	passport_name_index = animal_name_index;
	passport_dob_index = animal_dob_index;

	character->setTexture(animals[animal_index], true);
	passport->setTexture(passports[passport_index]);


	if (roll < 50)
	{
		wrongCount = 0;   
	}
	else if (roll < 75)
	{
		wrongCount = 1;       
	}
	else if (roll < 95)
	{
		wrongCount = 2;       
	}
	else
	{
		wrongCount = 3;       
	}

	int checks[3] = { 0, 1, 2 };

	// Shuffle  three checks so the wrong details are random
	for (int i = 0; i < 3; i++)
	{
		int other = rand() % 3;
		int temp = checks[i];
		checks[i] = checks[other];
		checks[other] = temp;
	}

	for (int i = 0; i < wrongCount; i++)
	{
		if (checks[i] == 0) // Species
		{
			passport_index = (animal_index + 1 + rand() % 2) % 3;
		}

		else if (checks[i] == 1) // Name
		{
			passport_name_index = (animal_name_index + 1 + rand() % 9) % 10;
		}
		else if (checks[i] == 2) // DOB
		{
			passport_dob_index = (animal_dob_index + 1 + rand() % 9) % 10;
		}
	}


	if (days < 1)
	{
		if (animal_index == passport_index)
		{

			should_accept = true;
		}

		else
		{
			should_accept = false;
		}
	}

	else if (days >= 1 && days < 2)
	{
		if (animal_index == passport_index && animal_name_index == passport_name_index)
		{
			should_accept = true;
		}
		else
		{
			should_accept = false;
		}
	}

	else if (days >= 2)
	{
		if (animal_index == passport_index && animal_name_index == passport_name_index && animal_dob_index == passport_dob_index)
		{
			should_accept = true;
		}
		else
		{
			should_accept = false;
		}
	}

	if (days >= 1 && days < 2)
	{
		passportText.setString("Name: " + animals_names[passport_name_index]);
	}

	if (days >= 2)
	{
		passportText.setString("Name: " + animals_names[passport_name_index] + "\n\nDOB: " + animals_dobs[passport_dob_index]);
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

		if (buttons_visible && accept_button->getGlobalBounds().contains(click) && !passport_accepted && !passport_rejected)
		{
			passport_accepted = true;
			passport_rejected = false;
			buttons_visible = false;
			std::cout << "Decision selected: ACCEPT" << std::endl;
		}

		else if (buttons_visible && reject_button->getGlobalBounds().contains(click) && !passport_accepted && !passport_rejected)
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

		if (startButton->contains(click) && (current_state == GameState::PAUSED || current_state == GameState::WIN || current_state == GameState::MENU))
		{
			current_state = GameState::PLAYING;
		}

		if (startButton->contains(click) && current_state == GameState::GAMEOVER)
		{
			current_state = GameState::MENU;
			init();
		}

		if (exitButton->contains(click) && current_state == GameState::MENU)
		{
			window.close();
		}

		if (nameButton->contains(click) && current_state == GameState::PLAYING)
		{
			speechText.setString("\"My name is: " + animals_names[animal_name_index] + "\"");
			speechText.setPosition({ window.getSize().x / 2 - speechText.getLocalBounds().size.x / 2.5f, 200.f });
		}

		if (dobButton->contains(click) && current_state == GameState::PLAYING)
		{
			speechText.setString("\"My date of birth is: " + animals_dobs[animal_dob_index] + "\"");
			speechText.setPosition({ window.getSize().x / 2 - speechText.getLocalBounds().size.x / 2.5f, 200.f });
		}

		if (upgrade1Button->contains(click) && current_state == GameState::WIN)
		{
			if (cash >= upgrade1Cost)
			{
				cash -= upgrade1Cost;
				upgrade1Cost += 5 * days;
				turnLeft += 1;
				std::cout << "Upgrade 1 purchased" << std::endl;
			}

			else
			{
				std::cout << "Not enough cash for Upgrade 1" << std::endl;
			}

		}

		if (upgrade2Button->contains(click) && current_state == GameState::WIN)
		{
			if (cash >= upgrade2Cost)
			{
				cash -= upgrade2Cost;
				upgrade2Cost += 5 * days;
				lives += 1;
				std::cout << "Upgrade 2 purchased" << std::endl;
			}

			else
			{
				std::cout << "Not enough cash for Upgrade 2" << std::endl;
			}
		}

		if (upgrade3Button->contains(click) && current_state == GameState::WIN)
		{
			if (cash >= upgrade3Cost)
			{
				cash -= upgrade3Cost;
				upgrade3Cost += 5 * days;
				pay += 5 * days/2;

				std::cout << "Upgrade 3 purchased" << std::endl;
			}

			else
			{
				std::cout << "Not enough cash for Upgrade 3" << std::endl;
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
					cash += pay;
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
	
	// Testing GameSate 
	/*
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
	}*/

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


