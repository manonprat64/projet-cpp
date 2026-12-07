#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Ball Escape"); //ca crée une fenetre de 800x800 pixels 
    window.setFramerateLimit(60); // on limite à 60 image par seconde pcq sinon  ca bug

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        } // boucle du jeu : tant quon ferme pas avec la croix en haut on rest dans le jeu 
        window.clear(sf::Color::Black);
        window.display();
    }
}
