#include <SFML/Graphics.hpp>

class Spaceship : sf::Sprite {
public:
  Spaceship(sf::Sprite &sprite, sf::Vector2f position) : sf::Sprite(sprite) {}
};
