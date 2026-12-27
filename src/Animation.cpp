/**
 * \file Animation.cpp
 * \brief Implémentation de la classe Animation.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include "Animation.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace {
constexpr float PI = 3.14159265359f;

const Vect2D CENTER(360.f, 540.f);
constexpr int RING_COUNT = 10;
constexpr float FIRST_RADIUS = 62.f;
constexpr float RADIUS_STEP = 30.f;
constexpr float BALL_RADIUS = 10.f;
constexpr float BALL_SPEED = 420.f;     // en pixels/s
constexpr float MAX_STEP = 1.f / 480.f; // pas de temps maximal de la physique


Animation::Animation(unsigned int seed)
    : rng_(seed), font_(ASSETS_DIR "/DejaVuSans-Bold.ttf"),
      ball_(CENTER, Vect2D(), BALL_RADIUS) {
    restart();
}

float Animation::random(float min, float max) {
    return std::uniform_real_distribution<float>(min, max)(rng_);
}

void Animation::restart() {
    bounces_ = 0;
    notes_.restart();

    // La balle part du centre dans une direction aléatoire
    const float angle = random(0.f, 2.f * PI);
    ball_ = Ball(CENTER, Vect2D(std::cos(angle), std::sin(angle)) * BALL_SPEED, BALL_RADIUS);

    rings_.clear();
    for (int i = 0; i < RING_COUNT; ++i) {
        const float radius = FIRST_RADIUS + RADIUS_STEP * static_cast<float>(i);
        const float gapStart = random(0.f, 2.f * PI);
        const float gapSize = random(50.f, 70.f) * PI / 180.f;
        const float direction = (i % 2 == 0) ? 1.f : -1.f; // un anneau sur deux tourne à l'envers
        const float omega = direction * random(0.5f, 1.2f);
         const sf::Color color(static_cast<std::uint8_t>(random(80.f, 255.f)),
                              static_cast<std::uint8_t>(random(80.f, 255.f)),
                              static_cast<std::uint8_t>(random(80.f, 255.f)));
        rings_.emplace_back(CENTER, radius, gapStart, gapSize, omega, color);
    }
}

// On découpe dt en petits pas : la balle ne peut donc pas traverser un anneau entre deux calculs
void Animation::update(float dt) {
    const int steps = std::max(1, static_cast<int>(std::ceil(dt / MAX_STEP)));
    for (int i = 0; i < steps; ++i)
        step(dt / static_cast<float>(steps));
    ball_.recordTrail();
}

void Animation::step(float dt) {
    ball_.update(dt);
    for (Ring& ring : rings_)
        ring.update(dt);

    // Seul le plus petit anneau encore présent peut arrêter la balle
    const auto current = std::find_if(rings_.begin(), rings_.end(),
                                      [](const Ring& ring) { return ring.isAlive(); });
    if (current == rings_.end())
        return;

    if (current->collide(ball_)) {
        ++bounces_;
        notes_.playNext();
    } else if (current->isCrossedBy(ball_)) {
        current->remove(); // la balle est sortie par l'ouverture : l'anneau s'efface
    }
}

int Animation::ringsLeft() const {
    return static_cast<int>(std::count_if(rings_.begin(), rings_.end(),
                                          [](const Ring& ring) { return ring.isAlive(); }));
}

void Animation::drawText(sf::RenderTarget& target, const std::string& text, unsigned int size,
                         float y, sf::Color color) const {
    sf::Text label(font_, text, size);
    const sf::FloatRect box = label.getLocalBounds();
    label.setOrigin({box.position.x + box.size.x / 2.f, 0.f});
    label.setPosition({static_cast<float>(WIDTH) / 2.f, y});
    label.setFillColor(color);
    target.draw(label);
}

void Animation::draw(sf::RenderTarget& target) const {
    for (const Ring& ring : rings_)
        ring.draw(target);
    ball_.draw(target);

    const sf::Color soft(200, 200, 215);
    drawText(target, "BALL ESCAPE", 34, 24.f, sf::Color::White);
    if (isFinished()) {
        drawText(target, "La balle est libre !", 44, 84.f, sf::Color(90, 220, 60));
        drawText(target, "Touche R pour recommencer", 20, 150.f, soft);
    } else {
        drawText(target, std::to_string(ringsLeft()), 64, 68.f, sf::Color(255, 110, 90));
        drawText(target, "ANNEAUX RESTANTS", 20, 146.f, soft);
    }
    drawText(target, "REBONDS  " + std::to_string(bounces_), 26, 905.f, sf::Color::White);
}
