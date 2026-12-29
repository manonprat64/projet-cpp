/**
 * \file Ring.cpp
 * \brief Implémentation de la classe Ring.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include "Ring.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace {
constexpr float TWO_PI = 6.28318530718f;
}

Ring::Ring(Vect2D center, float radius, float gapStart, float gapSize, float omega, sf::Color color)
    : center_(center), radius_(radius), gapStart_(gapStart), gapSize_(gapSize),
      omega_(omega), color_(color) {}

void Ring::update(float dt) {
    gapStart_ = std::fmod(gapStart_ + omega_ * dt, TWO_PI);
    if (!alive_)
        opacity_ = std::max(0.f, opacity_ - dt / fadeDuration_);
}

// On ramène (angle - gapStart_) dans [0, 2pi[ avant de le comparer à la taille de l'ouverture
bool Ring::isInGap(float angle) const {
    float delta = std::fmod(angle - gapStart_, TWO_PI);
    if (delta < 0.f)
        delta += TWO_PI;
    return delta < gapSize_;
}

Vect2D Ring::pointAt(float angle, float radius) const {
    return center_ + Vect2D(std::cos(angle), std::sin(angle)) * radius;
}

bool Ring::collide(Ball& ball) const {
    const Vect2D d = ball.position() - center_;
    const float contact = ball.radius() + thickness_ / 2.f;

    if (d.norm() + contact < radius_)
        return false; // la balle est trop loin du bord

    // Cas 1 : la balle est face à la partie pleine, la normale est le rayon du cercle
    if (!isInGap(std::atan2(d.y, d.x)))
        return ball.bounce(d.normalized());

    // Cas 2 : la balle est face à l'ouverture, elle peut encore cogner l'une des deux extrémités
    for (const float angle : {gapStart_, gapStart_ + gapSize_}) {
        const Vect2D toEnd = pointAt(angle, radius_) - ball.position();
        if (toEnd.norm() < contact && ball.bounce(toEnd.normalized()))
            return true;
    }
    return false;
}

bool Ring::isCrossedBy(const Ball& ball) const {
    return (ball.position() - center_).norm() > radius_;
}

// L'arc est une bande de triangles entre un cercle intérieur et un cercle extérieur
void Ring::drawArc(sf::RenderTarget& target, float thickness, float alpha) const {
    const int segments = 160;
    const float start = gapStart_ + gapSize_;
    const float length = TWO_PI - gapSize_;

    sf::Color color = color_;
    color.a = static_cast<std::uint8_t>(255.f * alpha * opacity_);

    sf::VertexArray strip(sf::PrimitiveType::TriangleStrip);
    for (int i = 0; i <= segments; ++i) {
        const float angle = start + length * static_cast<float>(i) / segments;
        const Vect2D in = pointAt(angle, radius_ - thickness / 2.f);
        const Vect2D out = pointAt(angle, radius_ + thickness / 2.f);
        strip.append(sf::Vertex{{in.x, in.y}, color});
        strip.append(sf::Vertex{{out.x, out.y}, color});
    }
    target.draw(strip);
}

void Ring::draw(sf::RenderTarget& target) const {
    if (opacity_ <= 0.f)
        return;
    // Effet néon : deux arcs larges et transparents sous l'arc principal
    drawArc(target, thickness_ + 10.f, 0.12f);
    drawArc(target, thickness_ + 5.f, 0.25f);
    drawArc(target, thickness_, 1.f);
}
