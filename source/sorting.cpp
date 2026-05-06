#include "../include/sorting.h"
#include <algorithm>

// ── Comparadores ──────────────────────────────────────────────────────────────
bool compPorId   (const Registro& a, const Registro& b) { return a.id    < b.id;    }
bool compPorNome (const Registro& a, const Registro& b) { return a.nome  < b.nome;  }
bool compPorValor(const Registro& a, const Registro& b) { return a.valor < b.valor; }

// ═════════════════════════════════════════════════════════════════════════════
// BUBBLE SORT
// Complexidade: O(n²) médio e pior caso | O(n) melhor caso (com flag)
// Estratégia: compare pares adjacentes e "borbulhe" o maior para o final.
// ═════════════════════════════════════════════════════════════════════════════
void bubbleSort(std::vector<Registro>& v, const Comparador& cmp, Metricas& m) {
    m.resetar();
    m.nomeAlgoritmo = "Bubble Sort";
    m.tamanho       = static_cast<int>(v.size());

    Cronometro cr;
    cr.iniciar();

    int n = static_cast<int>(v.size());
    for (int i = 0; i < n - 1; ++i) {
        bool houveTroca = false;
        for (int j = 0; j < n - i - 1; ++j) {
            ++m.comparacoes;
            if (cmp(v[j + 1], v[j])) {
                std::swap(v[j], v[j + 1]);
                ++m.trocas;
                houveTroca = true;
            }
        }
        // Otimização: vetor já ordenado → para cedo
        if (!houveTroca) break;
    }

    m.tempoMs = cr.pararMs();
}

// ═════════════════════════════════════════════════════════════════════════════
// MERGE SORT (recursivo)
// Complexidade: O(n log n) em todos os casos
// Estratégia: divide o vetor ao meio, ordena cada metade e mescla.
// ═════════════════════════════════════════════════════════════════════════════
static void mesclar(std::vector<Registro>& v,
                    int esq, int meio, int dir,
                    const Comparador& cmp,
                    Metricas& m) {
    // Copia as duas metades para vetores temporários
    std::vector<Registro> esqV(v.begin() + esq,  v.begin() + meio + 1);
    std::vector<Registro> dirV(v.begin() + meio + 1, v.begin() + dir  + 1);

    int i = 0, j = 0, k = esq;

    while (i < static_cast<int>(esqV.size()) &&
           j < static_cast<int>(dirV.size())) {
        ++m.comparacoes;
        if (!cmp(dirV[j], esqV[i])) {
            v[k++] = esqV[i++];
        } else {
            v[k++] = dirV[j++];
        }
        ++m.trocas;   // cada atribuição de volta ao vetor original
    }

    while (i < static_cast<int>(esqV.size())) { v[k++] = esqV[i++]; ++m.trocas; }
    while (j < static_cast<int>(dirV.size())) { v[k++] = dirV[j++]; ++m.trocas; }
}

static void mergeSortRec(std::vector<Registro>& v,
                         int esq, int dir,
                         const Comparador& cmp,
                         Metricas& m) {
    if (esq >= dir) return;
    int meio = esq + (dir - esq) / 2;
    mergeSortRec(v, esq,    meio, cmp, m);
    mergeSortRec(v, meio+1, dir,  cmp, m);
    mesclar(v, esq, meio, dir, cmp, m);
}

void mergeSort(std::vector<Registro>& v, const Comparador& cmp, Metricas& m) {
    m.resetar();
    m.nomeAlgoritmo = "Merge Sort";
    m.tamanho       = static_cast<int>(v.size());

    Cronometro cr;
    cr.iniciar();

    if (!v.empty())
        mergeSortRec(v, 0, static_cast<int>(v.size()) - 1, cmp, m);

    m.tempoMs = cr.pararMs();
}

// ═════════════════════════════════════════════════════════════════════════════
// QUICK SORT (in-place, pivô = mediana de três)
// Complexidade: O(n log n) médio | O(n²) pior caso (mitigado pela mediana)
// Estratégia: escolhe pivô, particiona o vetor e ordena recursivamente.
// ═════════════════════════════════════════════════════════════════════════════
static int medianaDeTres(std::vector<Registro>& v,
                         int esq, int dir,
                         const Comparador& cmp,
                         Metricas& m) {
    int meio = esq + (dir - esq) / 2;

    // Ordena esq, meio, dir para que v[meio] seja a mediana
    m.comparacoes += 3;
    if (cmp(v[meio], v[esq])) { std::swap(v[esq],  v[meio]);  ++m.trocas; }
    if (cmp(v[dir],  v[esq])) { std::swap(v[esq],  v[dir]);   ++m.trocas; }
    if (cmp(v[dir],  v[meio])) { std::swap(v[meio], v[dir]);  ++m.trocas; }

    return meio;
}

static void quickSortRec(std::vector<Registro>& v,
                         int esq, int dir,
                         const Comparador& cmp,
                         Metricas& m) {
    // Para subvetores pequenos, Insertion Sort é mais eficiente
    if (dir - esq < 10) {
        for (int i = esq + 1; i <= dir; ++i) {
            Registro chave = v[i];
            int j = i - 1;
            while (j >= esq) {
                ++m.comparacoes;
                if (cmp(chave, v[j])) {
                    v[j + 1] = v[j];
                    ++m.trocas;
                    --j;
                } else break;
            }
            v[j + 1] = chave;
            ++m.trocas;
        }
        return;
    }

    Registro pivot = v[medianaDeTres(v, esq, dir, cmp, m)];

    int i = esq;
    int j = dir;

    while (i <= j) {
        while (true) {
            ++m.comparacoes;
            if (!cmp(v[i], pivot)) break;
            ++i;
        }

        while (true) {
            ++m.comparacoes;
            if (!cmp(pivot, v[j])) break;
            --j;
        }

        if (i <= j) {
            if (i != j) {
                std::swap(v[i], v[j]);
                ++m.trocas;
            }
            ++i;
            --j;
        }
    }

    if (esq < j) quickSortRec(v, esq, j, cmp, m);
    if (i < dir) quickSortRec(v, i, dir, cmp, m);
}

void quickSort(std::vector<Registro>& v, const Comparador& cmp, Metricas& m) {
    m.resetar();
    m.nomeAlgoritmo = "Quick Sort";
    m.tamanho       = static_cast<int>(v.size());

    Cronometro cr;
    cr.iniciar();

    if (static_cast<int>(v.size()) > 2)
        quickSortRec(v, 0, static_cast<int>(v.size()) - 1, cmp, m);
    else if (static_cast<int>(v.size()) == 2) {
        ++m.comparacoes;
        if (cmp(v[1], v[0])) { std::swap(v[0], v[1]); ++m.trocas; }
    }

    m.tempoMs = cr.pararMs();
}
