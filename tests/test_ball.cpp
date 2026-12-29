/**
 * \file test_ball.cpp
 * \brief Tests unitaires de la classe Ball.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "Ball.hpp"

using Catch::Matchers::WithinAbs;

TEST_CASE("La gravite fait tomber la balle", "[Ball]") {
    Ball ball({0.f, 0.f}, {10.f, 0.f}, 5.f);
    ball.update(0.1f);
    REQUIRE_THAT(ball.position().x, WithinAbs(1.0, 1e-5));
    REQUIRE(ball.position().y > 0.f); // l'axe y est dirigé vers le bas
    REQUIRE(ball.velocity().y > 0.f);
}

TEST_CASE("Un choc de face inverse la vitesse", "[Ball]") {
    Ball ball({0.f, 0.f}, {100.f, 0.f}, 5.f);
    REQUIRE(ball.bounce({1.f, 0.f}));
    REQUIRE_THAT(ball.velocity().x, WithinAbs(-100.0, 1e-3));
    REQUIRE_THAT(ball.velocity().y, WithinAbs(0.0, 1e-3));
}

TEST_CASE("Un choc oblique garde la composante tangentielle", "[Ball]") {
    Ball ball({0.f, 0.f}, {30.f, 40.f}, 5.f);
    REQUIRE(ball.bounce({1.f, 0.f}));
    REQUIRE_THAT(ball.velocity().x, WithinAbs(-30.0, 1e-3));
    REQUIRE_THAT(ball.velocity().y, WithinAbs(40.0, 1e-3));
}

TEST_CASE("Un choc rasant conserve la norme de la vitesse", "[Ball]") {
    Ball ball({0.f, 0.f}, {1.f, 100.f}, 5.f);
    const float speed = ball.velocity().norm();
    REQUIRE(ball.bounce({1.f, 0.f}));
    REQUIRE_THAT(ball.velocity().norm(), WithinAbs(speed, 1e-3));
    REQUIRE(ball.velocity().x < -30.f); // la balle est nettement renvoyée
}

TEST_CASE("Pas de rebond si la balle s'eloigne", "[Ball]") {
    Ball ball({0.f, 0.f}, {-100.f, 0.f}, 5.f);
    REQUIRE_FALSE(ball.bounce({1.f, 0.f}));
    REQUIRE(ball.velocity().x == -100.f);
}
