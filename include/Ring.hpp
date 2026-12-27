/**
 * \file Ring.hpp
 * \brief Déclaration de la classe Ring.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#ifndef RING_HPP
#define RING_HPP
#include <SFML/Graphics.hpp>
#include "Ball.hpp"
#include "Vect2D.hpp"

/**
 * \class Ring
 * \brief Un anneau coloré qui tourne sur lui-même, avec une ouverture.
 *
 * Tous les angles sont en radians.
 */
class Ring {
public:
    /**
     * \brief Construit un anneau.
     * \param center Centre de l'anneau
     * \param radius Rayon, en pixels
     * \param gapStart Angle où commence l'ouverture
     * \param gapSize Taille angulaire de l'ouverture
     * \param omega Vitesse de rotation, en radians/s
     * \param color Couleur de l'anneau
     */
    Ring(Vect2D center, float radius, float gapStart, float gapSize, float omega, sf::Color color);

    /**
     * \brief Fait tourner l'anneau, et l'efface peu à peu s'il a été franchi.
     * \param dt Durée du pas de temps, en secondes
     */
    void update(float dt);

    /**
     * \brief Fait rebondir la balle si elle touche l'arc ou l'une de ses extrémités.
     * \param ball La balle, dont la vitesse est modifiée en cas de rebond
     * \return true s'il y a eu un rebond
     */
    bool collide(Ball& ball) const;

    /**
     * \brief Indique si le centre de la balle est à l'extérieur de l'anneau.
     * \param ball La balle
     * \return true si l'anneau est franchi
     */
    bool isCrossedBy(const Ball& ball) const;

    /**
     * \brief Dessine l'anneau avec un effet néon.
     * \param target Surface de dessin
     */
    void draw(sf::RenderTarget& target) const;

    /// \brief Retire l'anneau du jeu : il n'arrête plus la balle et commence à s'effacer.
    void remove() { alive_ = false; }
    /// \brief Indique si l'anneau est encore en jeu. \return true s'il peut arrêter la balle
    bool isAlive() const { return alive_; }

private:
    /// \brief Indique si un angle tombe dans l'ouverture. \param angle Angle testé \return true si oui
    bool isInGap(float angle) const;

    /**
     * \brief Point repéré par ses coordonnées polaires autour du centre.
     * \param angle Angle du point
     * \param radius Distance au centre
     * \return Le point en coordonnées de l'écran
     */
    Vect2D pointAt(float angle, float radius) const;

    /**
     * \brief Dessine un arc sous forme de bande de triangles.
     * \param target Surface de dessin
     * \param thickness Épaisseur de l'arc, en pixels
     * \param alpha Opacité de l'arc, entre 0 et 1
     */
    void drawArc(sf::RenderTarget& target, float thickness, float alpha) const;

    Vect2D center_;         ///< Centre
    float radius_;          ///< Rayon
    float gapStart_;        ///< Angle où commence l'ouverture
    float gapSize_;         ///< Taille angulaire de l'ouverture
    float omega_;           ///< Vitesse de rotation, en radians/s
    sf::Color color_;       ///< Couleur
    bool alive_ = true;     ///< L'anneau est-il encore en jeu ?
    float opacity_ = 1.f;   ///< Opacité, de 1 (visible) à 0 (effacé)

    static constexpr float thickness_ = 5.f;     ///< Épaisseur de l'arc, en pixels
    static constexpr float fadeDuration_ = 0.5f; ///< Durée de la disparition, en secondes
};

#endif
