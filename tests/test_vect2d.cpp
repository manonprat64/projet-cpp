/**
 * \file test_vect2d.cpp
 * \brief Tests unitaires de la structure Vect2D.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "Vect2D.hpp"

using Catch::Matchers::WithinAbs;

TEST_CASE("Un vecteur est nul par defaut", "[Vect2D]") {
    const Vect2D v;
    REQUIRE(v.x == 0.f);
    REQUIRE(v.y == 0.f);
}

TEST_CASE("Operations sur les vecteurs", "[Vect2D]") {
    const Vect2D a(1.f, 2.f);
    const Vect2D b(3.f, -4.f);

    const Vect2D sum = a + b;
    REQUIRE(sum.x == 4.f);
    REQUIRE(sum.y == -2.f);

    const Vect2D difference = a - b;
    REQUIRE(difference.x == -2.f);
    REQUIRE(difference.y == 6.f);

    const Vect2D product = a * 2.f;
    REQUIRE(product.x == 2.f);
    REQUIRE(product.y == 4.f);

    REQUIRE(a.dot(b) == -5.f);
    REQUIRE(b.norm() == 5.f);
}

TEST_CASE("Normalisation", "[Vect2D]") {
    const Vect2D unit = Vect2D(3.f, -4.f).normalized();
    REQUIRE_THAT(unit.x, WithinAbs(0.6, 1e-6));
    REQUIRE_THAT(unit.y, WithinAbs(-0.8, 1e-6));

    // Le vecteur nul ne doit pas provoquer de division par zéro
    REQUIRE(Vect2D().normalized().norm() == 0.f);
}
