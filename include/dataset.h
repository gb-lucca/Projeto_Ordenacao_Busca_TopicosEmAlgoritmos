#pragma once
#include <string>
#include <vector>

// ── Registro principal ────────────────────────────────────────────────────────
// Adapte os campos conforme o CSV que você escolher.
// Exemplo usado aqui: dataset de produtos (id, nome, preco).
struct Registro {
    long long   id;       // campo numérico grande (ex: código do produto)
    std::string nome;     // campo string           (ex: nome do produto)
    double      valor;    // campo numérico menor   (ex: preço / nota / idade)
};

// ── Funções de I/O ────────────────────────────────────────────────────────────

/**
 * Carrega até `limite` registros de um arquivo CSV.
 * Espera cabeçalho na 1ª linha (pulado automaticamente).
 * Separador padrão: vírgula.
 *
 * @param caminho  Caminho do arquivo .csv ou .txt
 * @param limite   Quantidade máxima de registros (0 = todos)
 * @return         Vetor de Registro preenchido
 */
std::vector<Registro> carregarCSV(const std::string& caminho, int limite = 0);

/**
 * Gera registros sintéticos aleatórios quando não há dataset disponível.
 *
 * @param quantidade  Número de registros a gerar
 * @return            Vetor de Registro preenchido
 */
std::vector<Registro> gerarDadosAleatorios(int quantidade);

/**
 * Imprime os primeiros `n` registros do vetor (para inspeção rápida).
 */
void imprimirAmostra(const std::vector<Registro>& dados, int n = 5);
