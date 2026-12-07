#include <SFML/Graphics.hpp> // on importe les classes de fenêtre de la bibliothèque SFML, namespace = sf
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Ball Escape - Test"); // On crée la fenêtre de taille 800x800
    window.setFramerateLimit(60); // 60 fps

    sf::CircleShape ball(15.f); // disque de rayon 15
    ball.setFillColor(sf::Color::Cyan); // couleur de la bille
    ball.setOrigin({15.f, 15.f}); // place le point d'ancrage au centre du disque et non en haut à gauche
    ball.setPosition({400.f, 400.f}); // on la met au milieu

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        window.clear(sf::Color(15, 15, 25)); // efface l'image précédente avec un fond noir
        window.draw(ball); // dessine le cercle en mémoire vidéo
        window.display(); // afficher la nouvelle image à l'écran
    }
    return 0;
}