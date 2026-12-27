/**
 * \file NotePlayer.cpp
 * \brief Implémentation de la classe NotePlayer.
 * \author Santisouk SISOMSEUN, Manon PRAT
 * \version 1.0
 */
#include "NotePlayer.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>

namespace {
// Début de la « Lettre à Élise » de Beethoven, en numéros MIDI (69 = la 440 Hz).
// Deux notes voisines sont toujours différentes : la note change donc à chaque rebond.
const std::vector<int> MELODY = {
    76, 75, 76, 75, 76, 71, 74, 72, 69,
    60, 64, 69, 71,
    64, 68, 71, 72,
    64, 76, 75, 76, 75, 76, 71, 74, 72, 69,
    60, 64, 69, 71,
    64, 72, 71, 69};

constexpr unsigned int SAMPLE_RATE = 44100;
constexpr float NOTE_DURATION = 0.9f; // en secondes
constexpr std::size_t VOICES = 8;
constexpr float TWO_PI = 6.28318530718f;
}

NotePlayer::NotePlayer() {
    for (const int midi : MELODY)
        if (buffers_.count(midi) == 0)
            buffers_.emplace(midi, makeNote(midi));

    voices_.reserve(VOICES);
    for (std::size_t i = 0; i < VOICES; ++i)
        voices_.emplace_back(buffers_.at(MELODY.front()));
}

sf::SoundBuffer NotePlayer::makeNote(int midi) {
    // Un demi-ton multiplie la fréquence par 2^(1/12)
    const float freq = 440.f * std::pow(2.f, static_cast<float>(midi - 69) / 12.f);

    std::vector<std::int16_t> samples(static_cast<std::size_t>(SAMPLE_RATE * NOTE_DURATION));
    for (std::size_t i = 0; i < samples.size(); ++i) {
        const float t = static_cast<float>(i) / SAMPLE_RATE;
        const float phase = TWO_PI * freq * t;
        // La fondamentale et deux harmoniques
        const float wave = std::sin(phase) + 0.4f * std::sin(2.f * phase) + 0.15f * std::sin(3.f * phase);
        // Attaque très courte, son qui s'éteint, puis retour exact à zéro (pas de « clic »)
        const float attack = std::min(1.f, t / 0.005f);
        const float release = std::min(1.f, (NOTE_DURATION - t) / 0.05f);
        const float envelope = attack * std::exp(-5.f * t) * release;
        samples[i] = static_cast<std::int16_t>(9000.f * wave * envelope);
    }

    sf::SoundBuffer buffer;
    if (!buffer.loadFromSamples(samples.data(), samples.size(), 1, SAMPLE_RATE, {sf::SoundChannel::Mono}))
        std::cerr << "Impossible de creer la note " << midi << std::endl;
    return buffer;
}

void NotePlayer::playNext() {
    sf::Sound& sound = voices_[voice_];
    sound.stop();
    sound.setBuffer(buffers_.at(MELODY[next_]));
    sound.play();

    next_ = (next_ + 1) % MELODY.size(); // la mélodie recommence quand elle est finie
    voice_ = (voice_ + 1) % voices_.size();
}
