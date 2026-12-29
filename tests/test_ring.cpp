/**
 * \file test_ring.cpp
 * \brief Tests unitaires de la classe Ring.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include <catch2/catch_test_macros.hpp>
#include "Ring.hpp"

namespace {
/// Anneau de rayon 100 centré en (0, 0), dont l'ouverture va des angles -0,5 à 0,5 (à droite)
Ring makeRing(float omega = 0.f) {
    return Ring({0.f, 0.f}, 100.f, -0.5f, 1.f, omega, sf::Color::White);
}
}

TEST_CASE("La balle au centre ne touche pas l'anneau", "[Ring]") {
    Ball ball({0.f, 0.f}, {50.f, 0.f}, 10.f);
    REQUIRE_FALSE(makeRing().collide(ball));
    REQUIRE_FALSE(makeRing().isCrossedBy(ball));
}

TEST_CASE("La balle rebondit sur la partie pleine", "[Ring]") {
    Ball ball({-92.f, 0.f}, {-50.f, 0.f}, 10.f);
    REQUIRE(makeRing().collide(ball));
    REQUIRE(ball.velocity().x > 0.f);
}

TEST_CASE("La balle passe par l'ouverture", "[Ring]") {
    Ball ball({92.f, 0.f}, {50.f, 0.f}, 10.f);
    REQUIRE_FALSE(makeRing().collide(ball));
    REQUIRE(ball.velocity().x == 50.f);

    const Ball outside({101.f, 0.f}, {50.f, 0.f}, 10.f);
    REQUIRE(makeRing().isCrossedBy(outside));
}

TEST_CASE("La balle cogne une extremite de l'arc", "[Ring]") {
    // Position dans l'ouverture (angle 0,45), mais trop près de l'extrémité située à l'angle 0,5
    const Vect2D direction(std::cos(0.45f), std::sin(0.45f));
    Ball ball(direction * 95.f, direction * 50.f, 10.f);
    REQUIRE(makeRing().collide(ball));
}

TEST_CASE("La rotation deplace l'ouverture", "[Ring]") {
    Ring ring = makeRing(3.14159265f); // un demi-tour par seconde
    ring.update(1.f);                  // l'ouverture est maintenant à gauche

    Ball left({-92.f, 0.f}, {-50.f, 0.f}, 10.f);
    REQUIRE_FALSE(ring.collide(left));

    Ball right({92.f, 0.f}, {50.f, 0.f}, 10.f);
    REQUIRE(ring.collide(right));
}

TEST_CASE("Un anneau retire n'est plus en jeu", "[Ring]") {
    Ring ring = makeRing();
    REQUIRE(ring.isAlive());
    ring.remove();
    REQUIRE_FALSE(ring.isAlive());
}
