#include "Button.h"
#include <SFML/Graphics.hpp>

Button::Button(const sf::Font& font, const std::string& label,
	sf::Vector2f position, sf::Vector2f size)
	: shape(size), text(font, label, 24)
{
	text.setOutlineColor(sf::Color::Black);
	text.setOutlineThickness(1.f);
	text.setFillColor(sf::Color::Color(255, 255, 255));

	shape.setPosition(position);
	shape.setFillColor(sf::Color::Color(139, 69, 19));
	setLabel(label);
}


void Button::draw(sf::RenderWindow& window) const 
{

	window.draw(shape);
	window.draw(text);
}

void Button::setLabel(const std::string& label) 
{
	text.setString(label);
	const sf::FloatRect bounds = text.getLocalBounds();

	text.setOrigin({ bounds.position.x + bounds.size.x / 2.f,bounds.position.y + bounds.size.y / 2.f });
	text.setPosition({ shape.getPosition().x + shape.getSize().x / 2.f,shape.getPosition().y + shape.getSize().y / 2.f });

}

void Button::setPosition(sf::Vector2f position)
{
	shape.setPosition(position);

	const sf::FloatRect bounds = text.getLocalBounds();
	text.setOrigin({bounds.position.x + bounds.size.x / 2.f,bounds.position.y + bounds.size.y / 2.f});
	text.setPosition(shape.getPosition() + shape.getSize() / 2.f);
}

bool Button::contains(sf::Vector2f point) const 
{
	return shape.getGlobalBounds().contains(point);
}