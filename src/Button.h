#ifndef SFML_BUTTON_H
#define SFML_BUTTON_H

#include <string>
#include <SFML/Graphics.hpp>

class Button
{

public:
	Button(const sf::Font& font, const std::string& label, sf::Vector2f position, sf::Vector2f size);

	void draw(sf::RenderWindow& window) const;
	bool contains(sf::Vector2f point) const;
	void setPosition(sf::Vector2f position);
	void setLabel(const std::string& label);

private:
	sf::RectangleShape shape;
	sf::Text text;

};

#endif // SFML_BUTTON_H