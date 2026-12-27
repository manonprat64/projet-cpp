/**
 * \file NotePlayer.hpp
 * \brief Déclaration de la classe NotePlayer.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#ifndef NOTEPLAYER_HPP
#define NOTEPLAYER_HPP
#include <SFML/Audio.hpp>
#include <cstddef>
#include <map>
#include <vector>

/**
 * \class NotePlayer
 * \brief Joue une mélodie note par note.
 *
 * Les sons sont calculés par le programme : il n'y a aucun fichier audio à fournir.
 */
class NotePlayer {
public:
    /// \brief Fabrique toutes les notes de la mélodie.
    NotePlayer();

    /// \brief Joue la note suivante ; la mélodie recommence quand elle est finie.
    void playNext();
    /// \brief Revient à la première note de la mélodie.
    void restart() { next_ = 0; }

private:
    /**
     * \brief Calcule le son d'une note : une sinusoïde et deux harmoniques amorties.
     * \param midi Numéro MIDI de la note (69 = la 440 Hz)
     * \return Le son prêt à être joué
     */
    static sf::SoundBuffer makeNote(int midi);

    std::map<int, sf::SoundBuffer> buffers_;   ///< Un son par hauteur de note
    std::vector<sf::Sound> voices_;            ///< Plusieurs voix, pour que les notes se superposent
    std::size_t next_ = 0;                     ///< Indice de la prochaine note
    std::size_t voice_ = 0;                    ///< Indice de la prochaine voix
};

#endif
