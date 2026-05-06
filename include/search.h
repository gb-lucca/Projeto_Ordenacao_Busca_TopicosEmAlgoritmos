#pragma once
#include <vector>
#include <functional>
#include "dataset.h"
#include "metrics.h"

// Tipo de predicado: retorna true se o registro é o alvo
using Predicado = std::function<bool(const Registro&)>;

// Comparador binário para busca binária:
// retorna -1 (registro < alvo), 0 (igual), 1 (registro > alvo)
using ComparadorBinario = std::function<int(const Registro&)>;

/**
 * Busca Sequencial – percorre o vetor elemento a elemento.
 * Funciona em dados ordenados ou não.
 *
 * @param v         Vetor de registros
 * @param pred      Predicado que retorna true para o elemento buscado
 * @param m         Métricas preenchidas durante a busca
 * @return          Índice do elemento encontrado ou -1
 */
int buscaSequencial(const std::vector<Registro>& v,
                    const Predicado& pred,
                    Metricas& m);

/**
 * Busca Binária – requer vetor ordenado pelo mesmo critério.
 *
 * @param v         Vetor de registros ORDENADO
 * @param cmpBin    Comparador que diz se o registro está abaixo, igual ou acima do alvo
 * @param m         Métricas preenchidas durante a busca
 * @return          Índice do elemento encontrado ou -1
 */
int buscaBinaria(const std::vector<Registro>& v,
                 const ComparadorBinario& cmpBin,
                 Metricas& m);
