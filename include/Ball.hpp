/**
 * \file Ball.hpp
 * \brief Déclaration de la classe Ball.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#ifndef BALL_HPP
#define BALL_HPP
#include <SFML/Graphics.hpp>
#include <deque>
#include "Vect2D.hpp"

/**
 * \class Ball
 * \brief La balle : elle tombe, rebondit et laisse une traînée derrière elle.
 */
class Ball {
public:
    /**
     * \brief Construit une balle.
     * \param pos Position initiale du centre, en pixels
     * \param vel Vitesse initiale, en pixels/s
     * \param radius Rayon, en pixels
     */
    Ball(Vect2D pos, Vect2D vel, float radius);

    /**
     * \brief Applique la gravité et déplace la balle (schéma d'Euler semi-implicite).
     * \param dt Durée du pas de temps, en secondes
     */
    void update(float dt);

    /**
     * \brief Fait rebondir la balle sur un obstacle.
     *
     * La vitesse devient v - 2 (v.n) n. Si le choc est trop rasant, la composante
     * normale est augmentée sans changer la norme de la vitesse, pour que la balle
     * ne glisse pas le long de l'anneau.
     * \param n Vecteur unitaire allant de la balle vers l'obstacle
     * \return true s'il y a rebond, false si la balle s'éloigne déjà de l'obstacle
     */
    bool bounce(Vect2D n);

    /// \brief Mémorise la position actuelle pour la traînée.
    void recordTrail();

    /**
     * \brief Dessine la traînée puis la balle.
     * \param target Surface de dessin, par exemple la fenêtre
     */
    void draw(sf::RenderTarget& target) const;

    /// \brief Position du centre. \return La position, en pixels
    Vect2D position() const { return pos_; }
    /// \brief Vitesse de la balle. \return La vitesse, en pixels/s
    Vect2D velocity() const { return vel_; }
    /// \brief Rayon de la balle. \return Le rayon, en pixels
    float radius() const { return radius_; }

private:
    Vect2D pos_;                ///< Position du centre
    Vect2D vel_;                ///< Vitesse
    float radius_;              ///< Rayon
    std::deque<Vect2D> trail_;  ///< Dernières positions, de la plus ancienne à la plus récente

    static constexpr float gravity_ = 250.f;          ///< Gravité, en pixels/s²
    static constexpr float minNormalRatio_ = 0.35f;   ///< Part minimale de la vitesse normale après un rebond
    static constexpr std::size_t trailLength_ = 22;   ///< Nombre de positions gardées pour la traînée
};

#endif
