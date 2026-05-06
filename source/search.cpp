#include "../include/search.h"

// ═════════════════════════════════════════════════════════════════════════════
// BUSCA SEQUENCIAL
// Complexidade: O(n)
// Percorre cada elemento até encontrar o alvo ou esgotar o vetor.
// ═════════════════════════════════════════════════════════════════════════════
int buscaSequencial(const std::vector<Registro>& v,
                    const Predicado& pred,
                    Metricas& m) {
    m.resetar();
    m.nomeAlgoritmo = "Busca Sequencial";
    m.tamanho       = static_cast<int>(v.size());

    Cronometro cr;
    cr.iniciar();

    for (int i = 0; i < static_cast<int>(v.size()); ++i) {
        ++m.verificacoes;
        if (pred(v[i])) {
            m.encontrado = true;
            m.posicao    = i;
            m.tempoMs    = cr.pararMs();
            return i;
        }
    }

    m.tempoMs = cr.pararMs();
    return -1;
}

// ═════════════════════════════════════════════════════════════════════════════
// BUSCA BINÁRIA
// Complexidade: O(log n) — exige vetor ordenado
// Divide o espaço de busca ao meio a cada iteração.
// ═════════════════════════════════════════════════════════════════════════════
int buscaBinaria(const std::vector<Registro>& v,
                 const ComparadorBinario& cmpBin,
                 Metricas& m) {
    m.resetar();
    m.nomeAlgoritmo = "Busca Binaria";
    m.tamanho       = static_cast<int>(v.size());

    Cronometro cr;
    cr.iniciar();

    int esq = 0;
    int dir = static_cast<int>(v.size()) - 1;

    while (esq <= dir) {
        int meio = esq + (dir - esq) / 2;
        ++m.verificacoes;

        int resultado = cmpBin(v[meio]);

        if (resultado == 0) {
            m.encontrado = true;
            m.posicao    = meio;
            m.tempoMs    = cr.pararMs();
            return meio;
        } else if (resultado < 0) {
            esq = meio + 1;   // alvo está à direita
        } else {
            dir = meio - 1;   // alvo está à esquerda
        }
    }

    m.tempoMs = cr.pararMs();
    return -1;
}
