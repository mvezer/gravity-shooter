#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Text.hpp>
#include <cmath>

#define FPS_COUNTER_SAMPLE_SIZE 10000

class FpsCounter {
private:
  sf::Font firaCodeFont;
  sf::Text fps_text;
  sf::RenderWindow window;
  std::vector<float> deltas = std::vector<float>(FPS_COUNTER_SAMPLE_SIZE, 0.f);
  sf::Clock clock;
  unsigned int sample_ptr;
  float fps = 0;

public:
  FpsCounter(sf::RenderWindow &window) {
    this->fps_text = sf::Text("", firaCodeFont, 16);
    this->fps_text.setFillColor(sf::Color::Yellow);
    this->firaCodeFont.loadFromFile(
        "/usr/share/fonts/NerdFonts/ttf/FiraCodeNerdFont-Regular.ttf");
    sample_ptr = 0;
  }

  void tick() {
    float elapsed = clock.restart().asSeconds();
    deltas[sample_ptr % FPS_COUNTER_SAMPLE_SIZE] = elapsed;
    float sum = 0.f;
    for (int i = 0; i < FPS_COUNTER_SAMPLE_SIZE - 1; ++i) {
      sum += deltas[i];
    }
    if (sample_ptr == 0) {
      fps = 0.f;
    } else if (sample_ptr < FPS_COUNTER_SAMPLE_SIZE) {
      float avg = sum / sample_ptr;
      fps = 1.f / avg;
    } else {
      float avg = sum / (FPS_COUNTER_SAMPLE_SIZE);
      fps = 1.f / avg;
    }
    sample_ptr++;
  }

  void draw() {
    this->fps_text.setString("FPS: " + std::to_string(fps));
    this->fps_text.setPosition(sf::Vector2f(10.f, 10.f));
    window.draw(this->fps_text);
  }
};
