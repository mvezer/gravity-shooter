#include <SFML/Graphics.hpp>
#include <iostream>
#include <map>
#include <string>

class SpriteManager {
 private:
  std::map<std::string, sf::Texture> textures = {};
  std::map<std::string, sf::Sprite> sprites;

 public:
  void loadTexture(std::string texturePath, std::string asset_id, int x1, int y1, int x2, int y2) {
    if (textures.find(asset_id) != textures.end()) {
      std::cout << "ERROR: Texture with ID (" << asset_id << ") already loaded" << std::endl;
      return;
    }
    this->textures.insert({asset_id, sf::Texture()});
    this->textures[asset_id].loadFromFile(texturePath, sf::IntRect({x1, y1}, {x2, y2}));
  }
  SpriteManager() { this->loadTexture("assets/spaceships.png", "spaceship", 2, 1, 13, 16); }

  sf::Sprite &createSprite(std::string sprite_id, std::string texture_id) {
    // if (sprites.find(sprite_id) != sprites.end()) {
    //   return NULL;
    // };
    this->sprites.insert({sprite_id, sf::Sprite()});
    this->sprites[sprite_id].setTexture(textures[texture_id]);
    return this->sprites[sprite_id];
  }

  sf::Sprite &getSprite(std::string sprite_id) {
    return sprites[sprite_id];
    // if (this->sprites.find(sprite_id) != sprites.end()) {
    //   return sprites[sprite_id];
    // }
  }
};
