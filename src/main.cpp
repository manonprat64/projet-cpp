/**
 * \file main.cpp
 * \brief Point d'entrée : la fenêtre, le clavier et la boucle principale.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include <SFML/Graphics.hpp> // on importe les classes de fenêtre de la bibliothèque SFML, namespace = sf
#include <algorithm>
#include <exception>
#include <iostream>
#include <optional>
#include <random>
#include "Animation.hpp"

/**
 * \brief Ouvre la fenêtre et fait tourner l'animation jusqu'à sa fermeture.
 * \return 0 si tout s'est bien passé, 1 en cas d'erreur
 */
int main() {
    try {
        sf::RenderWindow window(sf::VideoMode({Animation::WIDTH, Animation::HEIGHT}), "Ball Escape",
                                sf::Style::Titlebar | sf::Style::Close); // On crée la fenêtre
        window.setFramerateLimit(60); // 60 fps

        // Sur un petit écran, on réduit la fenêtre : SFML met le dessin à la bonne échelle
        const sf::Vector2u screen = sf::VideoMode::getDesktopMode().size;
        if (screen.y < Animation::HEIGHT + 120) {
            const unsigned int height = std::max(480u, screen.y - std::min(screen.y, 120u));
            const unsigned int width = height * Animation::WIDTH / Animation::HEIGHT;
            window.setSize({width, height});
            window.setPosition({(static_cast<int>(screen.x) - static_cast<int>(width)) / 2, 40}); // on la recentre
        }

        Animation animation(std::random_device{}()); // une partie différente à chaque lancement
        bool paused = false;
        sf::Clock clock; // mesure le temps écoulé entre deux images

        while (window.isOpen()) {
            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>())
                    window.close();
                else if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                    if (key->code == sf::Keyboard::Key::Escape)
                        window.close();
                    else if (key->code == sf::Keyboard::Key::Space)
                        paused = !paused;
                    else if (key->code == sf::Keyboard::Key::R) {
                        animation.restart();
                        paused = false;
                    }
                }
            }

            // Si la fenêtre a été bloquée un moment, on évite un grand saut dans le temps
            const float dt = std::min(clock.restart().asSeconds(), 0.05f);
            if (!paused)
                animation.update(dt);

            window.clear(sf::Color(15, 15, 25)); // efface l'image précédente avec un fond noir
            animation.draw(window); // dessine l'animation en mémoire vidéo
            window.display(); // affiche la nouvelle image à l'écran
        }
    } catch (const std::exception& e) { // par exemple si la police est introuvable
        std::cerr << "Erreur : " << e.what() << std::endl;
        return 1;
    }
    return 0;
}
