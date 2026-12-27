/**
 * \file Vect2D.hpp
 * \brief Définition du vecteur du plan utilisé pour les positions et les vitesses.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#ifndef VECT2D_HPP
#define VECT2D_HPP
#include <cmath>

/**
 * \struct Vect2D
 * \brief Vecteur du plan, utilisé pour les positions et les vitesses.
 */
struct Vect2D {
    float x = 0.f; ///< Abscisse
    float y = 0.f; ///< Ordonnée (dirigée vers le bas, comme dans SFML)

    /// \brief Construit le vecteur nul.
    Vect2D() = default;

    /**
     * \brief Construit un vecteur à partir de ses coordonnées.
     * \param x Abscisse
     * \param y Ordonnée
     */
    Vect2D(float x, float y) : x(x), y(y) {}

    /// \brief Somme de deux vecteurs. \param v Vecteur ajouté \return La somme
    Vect2D operator+(const Vect2D& v) const { return {x + v.x, y + v.y}; }
    /// \brief Différence de deux vecteurs. \param v Vecteur soustrait \return La différence
    Vect2D operator-(const Vect2D& v) const { return {x - v.x, y - v.y}; }
    /// \brief Produit par un réel. \param k Facteur \return Le vecteur multiplié par k
    Vect2D operator*(float k) const { return {x * k, y * k}; }
    /// \brief Ajoute un vecteur à celui-ci. \param v Vecteur ajouté \return Le vecteur modifié
    Vect2D& operator+=(const Vect2D& v) { x += v.x; y += v.y; return *this; }

    /// \brief Produit scalaire. \param v Second vecteur \return La valeur du produit scalaire
    float dot(const Vect2D& v) const { return x * v.x + y * v.y; }
    /// \brief Norme euclidienne. \return La longueur du vecteur
    float norm() const { return std::sqrt(x * x + y * y); }

    /**
     * \brief Vecteur de même direction et de norme 1.
     * \return Le vecteur normalisé (le vecteur nul reste nul)
     */
    Vect2D normalized() const {
        const float n = norm();
        return n > 0.f ? Vect2D(x / n, y / n) : Vect2D();
    }
};


#endif
