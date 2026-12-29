/**
 * \file Ball.cpp
 * \brief Implémentation de la classe Ball.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include "Ball.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>

Ball::Ball(Vect2D pos, Vect2D vel, float radius)
    : pos_(pos), vel_(vel), radius_(radius) {}

// Schéma d'Euler semi-implicite : la vitesse d'abord, puis la position
void Ball::update(float dt) {
    vel_.y += gravity_ * dt; // l'axe y de SFML est dirigé vers le bas
    pos_ += vel_ * dt;
}

// Réflexion v' = v - 2 (v.n) n : la norme de la vitesse est conservée.
// Renvoie false si la balle s'éloigne déjà de l'obstacle : il n'y a alors pas de rebond.
bool Ball::bounce(Vect2D n) {
    const float vn = vel_.dot(n); // composante normale de la vitesse
    if (vn <= 0.f)
        return false;

    const Vect2D tangent(-n.y, n.x);
    const float vt = vel_.dot(tangent); // composante tangentielle, inchangée par le rebond
    const float speed = vel_.norm();

    // Si le choc est trop rasant, on augmente la composante normale à vitesse totale
    // constante. Sinon la balle glisserait le long de l'anneau en jouant plein de notes.
    const float newVn = std::max(vn, minNormalRatio_ * speed);
    const float newVt = std::copysign(std::sqrt(std::max(0.f, speed * speed - newVn * newVn)), vt);

    vel_ = tangent * newVt - n * newVn;
    return true;
}

void Ball::recordTrail() {
    trail_.push_back(pos_);
    if (trail_.size() > trailLength_)
        trail_.pop_front();
}

void Ball::draw(sf::RenderTarget& target) const {
    // Traînée : des disques de plus en plus gros et opaques en approchant de la balle
    for (std::size_t i = 0; i < trail_.size(); ++i) {
        const float t = static_cast<float>(i + 1) / static_cast<float>(trail_.size());
        const float r = radius_ * (0.25f + 0.65f * t);
        sf::CircleShape dot(r);
        dot.setOrigin({r, r});
        dot.setPosition({trail_[i].x, trail_[i].y});
        dot.setFillColor(sf::Color(255, 110, 90, static_cast<std::uint8_t>(110.f * t)));
        target.draw(dot);
    }

    sf::CircleShape shape(radius_);
    shape.setOrigin({radius_, radius_}); // point d'ancrage au centre du disque
    shape.setPosition({pos_.x, pos_.y});
    shape.setFillColor(sf::Color::White);
    target.draw(shape);
}
