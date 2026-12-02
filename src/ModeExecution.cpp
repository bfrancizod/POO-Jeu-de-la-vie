#include "ModeExecution.h"
#include <chrono>
#include <stdexcept>
#include <thread>

ModeExecution::ModeExecution(int delaiMs)
    : delaiMs(0)
{
    // Passer par definirDelaiMs évite de recopier la vérification.
    definirDelaiMs(delaiMs);
}

int ModeExecution::getDelaiMs() const
{
    return delaiMs;
}

void ModeExecution::definirDelaiMs(int nouveauDelaiMs)
{
    if (nouveauDelaiMs < 0) {
        throw std::invalid_argument("Le delai ne peut pas etre negatif.");
    }
    delaiMs = nouveauDelaiMs;
}

void ModeExecution::attendre() const
{
    if (delaiMs > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(delaiMs));
    }
}
