/**
 * \file Animation.hpp
 * \brief Déclaration de la classe Animation.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#ifndef ANIMATION_HPP
#define ANIMATION_HPP
#include <SFML/Graphics.hpp>
#include <random>
#include <string>
#include <vector>
#include "Ball.hpp"
#include "NotePlayer.hpp"
#include "Ring.hpp"
#include "Vect2D.hpp"

/**
 * \class Animation
 * \brief Réunit la balle, les anneaux, la musique et les textes.
 */
class Animation {
public:
    static constexpr unsigned int WIDTH = 720;  ///< Largeur du dessin, en pixels
    static constexpr unsigned int HEIGHT = 960; ///< Hauteur du dessin, en pixels

    /**
     * \brief Charge la police et prépare la première partie.
     * \param seed Graine du hasard : une même graine redonne la même suite de parties
     * \throws sf::Exception si la police est introuvable
     */
    explicit Animation(unsigned int seed);

    /// \brief Commence une nouvelle partie, avec des anneaux et un lancer aléatoires.
    void restart();

    /**
     * \brief Fait avancer l'animation, en découpant la durée en petits pas.
     * \param dt Temps écoulé depuis l'image précédente, en secondes
     */
    void update(float dt);

    /**
     * \brief Dessine les anneaux, la balle et les textes.
     * \param target Surface de dessin
     */
    void draw(sf::RenderTarget& target) const;

    /// \brief Compte les anneaux encore en jeu. \return Le nombre d'anneaux restants
    int ringsLeft() const;
    /// \brief Compte les rebonds de la partie. \return Le nombre de rebonds
    int bounces() const { return bounces_; }
    /// \brief Indique si la balle est libre. \return true s'il ne reste aucun anneau
    bool isFinished() const { return ringsLeft() == 0; }

private:
    /// \brief Effectue un petit pas de temps de la physique. \param dt Durée du pas, en secondes
    void step(float dt);

    /**
     * \brief Tire un réel au hasard selon une loi uniforme.
     * \param min Borne inférieure
     * \param max Borne supérieure
     * \return Le réel tiré
     */
    float random(float min, float max);

    /**
     * \brief Dessine un texte centré horizontalement.
     * \param target Surface de dessin
     * \param text Texte à afficher
     * \param size Taille des caractères, en pixels
     * \param y Position verticale, en pixels
     * \param color Couleur du texte
     */
    void drawText(sf::RenderTarget& target, const std::string& text, unsigned int size,
                  float y, sf::Color color) const;

    std::mt19937 rng_;          ///< Générateur de nombres aléatoires
    sf::Font font_;             ///< Police des textes
    NotePlayer notes_;          ///< Musique
    Ball ball_;                 ///< Balle
    std::vector<Ring> rings_;   ///< Anneaux, du plus petit au plus grand
    int bounces_ = 0;           ///< Nombre de rebonds de la partie
};

#endif
