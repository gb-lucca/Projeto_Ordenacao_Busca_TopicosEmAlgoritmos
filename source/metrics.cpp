#include "../include/metrics.h"
#include <iostream>
#include <iomanip>

void Metricas::resetar() {
    comparacoes  = 0;
    trocas       = 0;
    verificacoes = 0;
    tempoMs      = 0.0;
    encontrado   = false;
    posicao      = -1;
}

void Metricas::imprimir() const {
    std::cout << std::left
              << std::setw(22) << nomeAlgoritmo
              << std::setw(10) << tamanho
              << std::setw(18) << comparacoes
              << std::setw(18) << trocas
              << std::setw(12) << std::fixed << std::setprecision(3) << tempoMs
              << "\n";
}

// ── Cronômetro ────────────────────────────────────────────────────────────────

void Cronometro::iniciar() {
    _inicio = std::chrono::high_resolution_clock::now();
}

double Cronometro::pararMs() {
    auto fim = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(fim - _inicio).count();
}
