#pragma once
#include <chrono>
#include <string>

// Estrutura que armazena todas as métricas de um algoritmo
struct Metricas {
    std::string nomeAlgoritmo;
    long long comparacoes = 0;
    long long trocas      = 0;
    long long verificacoes = 0;   // usado na busca
    double tempoMs        = 0.0;
    int    tamanho        = 0;
    bool   encontrado     = false;
    int    posicao        = -1;

    void resetar();
    void imprimir() const;
};

// Cronômetro simples baseado em std::chrono
class Cronometro {
public:
    void iniciar();
    double pararMs();   // retorna millisegundos
private:
    std::chrono::high_resolution_clock::time_point _inicio;
};
