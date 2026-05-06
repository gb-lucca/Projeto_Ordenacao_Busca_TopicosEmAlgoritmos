#pragma once
#include <vector>
#include <functional>
#include "dataset.h"
#include "metrics.h"

// Tipo de comparador genérico para permitir ordenar por qualquer campo
using Comparador = std::function<bool(const Registro&, const Registro&)>;

// ── Comparadores prontos ──────────────────────────────────────────────────────
bool compPorId    (const Registro& a, const Registro& b);
bool compPorNome  (const Registro& a, const Registro& b);
bool compPorValor (const Registro& a, const Registro& b);

// ── Algoritmos de ordenação ───────────────────────────────────────────────────
// Cada função recebe o vetor por referência, o comparador e preenche `m`.

void bubbleSort (std::vector<Registro>& v, const Comparador& cmp, Metricas& m);
void mergeSort  (std::vector<Registro>& v, const Comparador& cmp, Metricas& m);
void quickSort  (std::vector<Registro>& v, const Comparador& cmp, Metricas& m);
