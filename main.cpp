#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Transform.hpp>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Mouse.hpp>
#include <cmath>
// #include <iostream>
#include <string>

#include "utils/fps-counter.cpp"
#include "utils/sprite-manager.cpp"

#define MAX_ANGULAR_VELOCITY 0.3f
#define ANGULAR_ACCELERATION 0.3f
#define ANGULAR_DECELERATION 0.3f
#define MAX_LINEAR_VELOCITY 200.f
#define LINEAR_ACCELERATION 150.f
#define LINEAR_DECELERATION 300.f

class Player {
 private:
  sf::Sprite sprite;
  float angularVelocity = 0.f;
  float linearVelocity = 0.f;
  int rotation = 0;
  int direction = 0;

 public:
  Player(sf::Sprite sprite) { this->sprite = sprite; }
  void rotateRight() { this->rotation = 1; }
  void rotateLeft() { this->rotation = -1; }
  void stopRotation() { this->rotation = 0; }
  void goForward() { this->direction = 1; }
  void goBackward() { this->direction = -1; }
  void stop() { this->direction = 0; }
  sf::Sprite getSprite() { return this->sprite; }
  void update(float delta) {
    if (this->rotation == 1) {
      this->angularVelocity = std::min(this->angularVelocity + ANGULAR_ACCELERATION * delta, MAX_ANGULAR_VELOCITY);
    } else if (this->rotation == -1) {
      this->angularVelocity = std::max(this->angularVelocity - ANGULAR_ACCELERATION * delta, -MAX_ANGULAR_VELOCITY);
    } else if (this->rotation == 0) {
      if (this->angularVelocity > 0) {
        this->angularVelocity = std::max(this->angularVelocity - ANGULAR_DECELERATION * delta, 0.f);
      } else if (this->angularVelocity < 0) {
        this->angularVelocity = std::min(this->angularVelocity + ANGULAR_ACCELERATION * delta, 0.f);
      }
    }
    if (this->direction == 1) {
      this->linearVelocity = std::min(this->linearVelocity + LINEAR_ACCELERATION * delta, MAX_LINEAR_VELOCITY);
    } else if (this->direction == -1) {
      this->linearVelocity = std::max(this->linearVelocity - LINEAR_DECELERATION * delta, -MAX_LINEAR_VELOCITY);
    } else {
      if (this->linearVelocity > 0) {
        this->linearVelocity = std::max(this->linearVelocity - LINEAR_DECELERATION * delta, 0.f);
      } else if (this->linearVelocity < 0) {
        this->linearVelocity = std::min(this->linearVelocity + LINEAR_ACCELERATION * delta, 0.f);
      }
    }

    if (this->angularVelocity) {
      this->sprite.rotate(this->angularVelocity);
    }
    if (this->linearVelocity) {
      // std::cout << "linear velocity: " << this->linearVelocity << std::endl;
      sf::Transform rotation;
      rotation.rotate(this->sprite.getRotation());
      this->sprite.move(rotation.transformPoint(sf::Vector2f(0, this->linearVelocity * delta)));
    }
  }
};

int main(int argc, char const *argv[]) {
  sf::RenderWindow window(sf::VideoMode(200, 200), "Sprites");
  sf::Clock deltaClock;
  FpsCounter fpsCounter(window);
  SpriteManager sprite_manager;
  sf::Sprite spaceship1 = sprite_manager.createSprite("spaceship_sprite1", "spaceship");
  sf::Sprite spaceship2 = sprite_manager.createSprite("spaceship_sprite2", "spaceship");
  spaceship1.setPosition(sf::Vector2f(100.f, 100.f));
  spaceship2.setPosition(sf::Vector2f(200.f, 100.f));
  spaceship2.setScale(4.f, 4.f);
  spaceship2.setRotation(60.f);
  spaceship2.setOrigin(sf::Vector2f(6.f, 8.f));
  Player player(spaceship2);

  while (window.isOpen()) {
    sf::Time elapsed = deltaClock.restart();
    sf::Event event;
    while (window.pollEvent(event)) {
      if (event.type == sf::Event::Closed) {
        window.close();
      }
      if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Escape) {
          window.close();
        }
        if (event.key.code == sf::Keyboard::Left) {
          player.rotateLeft();
        }
        if (event.key.code == sf::Keyboard::Right) {
          player.rotateRight();
        }
        if (event.key.code == sf::Keyboard::Up) {
          player.goForward();
        }
        if (event.key.code == sf::Keyboard::Down) {
          player.goBackward();
        }
        // if (event.type == sf::Event::MouseButtonReleased) {
        //   sf::Vector2i mousePos = sf::Mouse::getPosition(window);
        //   spawnGravityObject(mousePos.x, mousePos.y, objects, circleShapes);
        // }
      }
      if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Left || event.key.code == sf::Keyboard::Right) {
          player.stopRotation();
        }
        if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::Down) {
          player.stop();
        }
      }
    }
    window.clear();
    fpsCounter.tick();
    fpsCounter.draw();
    player.update(elapsed.asSeconds());
    window.draw(spaceship1);
    window.draw(player.getSprite());
    window.display();
  }

  return 0;
}
