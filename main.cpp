/**
 * ============================================================
 * Microssistema de Análise de Algoritmos de Ordenação e Busca
 * Disciplina: Tópicos em Algoritmos – Jandrei Sartori Spancerski
 * ============================================================
 *
 * Uso:
 *   ./ordenacao [arquivo.csv]
 *
 * Se nenhum arquivo for fornecido (ou não puder ser aberto),
 * o programa gera dados sintéticos automaticamente.
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>

#include "dataset.h"   // include/dataset.h
#include "sorting.h"   // include/sorting.h
#include "search.h"    // include/search.h
#include "metrics.h"   // include/metrics.h

// ── Constantes ────────────────────────────────────────────────────────────────
static const std::string DATASET_FIXO = "MICRODADOS_ENEM_2019.csv";
static const std::vector<int> TAMANHOS = {10000, 20000, 30000, 50000, 1000000};
static const int LIMITE_BUBBLE_GERAL = 10000;

// ── Utilitários de impressão ──────────────────────────────────────────────────
static void cabecalhoOrdenacao() {
    std::cout << "\n"
              << std::string(80, '=') << "\n"
              << std::left
              << std::setw(22) << "Algoritmo"
              << std::setw(10) << "N"
              << std::setw(18) << "Comparacoes"
              << std::setw(18) << "Trocas"
              << std::setw(12) << "Tempo(ms)"
              << "\n"
              << std::string(80, '-') << "\n";
}

static void cabecalhoBusca() {
    std::cout << "\n"
              << std::string(80, '=') << "\n"
              << std::left
              << std::setw(22) << "Algoritmo"
              << std::setw(10) << "N"
              << std::setw(18) << "Verificacoes"
              << std::setw(14) << "Tempo(ms)"
              << std::setw(12) << "Encontrado"
              << std::setw(10) << "Posicao"
              << "\n"
              << std::string(80, '-') << "\n";
}

static void imprimirBusca(const Metricas& m) {
    std::cout << std::left
              << std::setw(22) << m.nomeAlgoritmo
              << std::setw(10) << m.tamanho
              << std::setw(18) << m.verificacoes
              << std::setw(14) << std::fixed << std::setprecision(4) << m.tempoMs
              << std::setw(12) << (m.encontrado ? "Sim" : "Nao")
              << std::setw(10) << m.posicao
              << "\n";
}

static void validarOrdenacao(const std::vector<Registro>& dados,
                             const Comparador& cmp,
                             const std::string& algoritmo,
                             int tamanho) {
    if (!std::is_sorted(dados.begin(), dados.end(), cmp)) {
        std::cout << "[ERRO] " << algoritmo
                  << " nao ordenou corretamente a amostra N=" << tamanho << ".\n";
    }
}

static std::string escaparCSV(const std::string& valor) {
    bool precisaAspas = valor.find(';') != std::string::npos ||
                        valor.find('"') != std::string::npos ||
                        valor.find('\n') != std::string::npos;

    if (!precisaAspas) return valor;

    std::string saida = "\"";
    for (char c : valor) {
        if (c == '"') saida += "\"\"";
        else saida += c;
    }
    saida += "\"";
    return saida;
}

static void separarCampoAlgoritmo(const std::string& nomeCompleto,
                                  std::string& campo,
                                  std::string& algoritmo) {
    std::size_t pos = nomeCompleto.find(" - ");
    if (pos == std::string::npos) {
        campo = "";
        algoritmo = nomeCompleto;
        return;
    }

    campo = nomeCompleto.substr(0, pos);
    algoritmo = nomeCompleto.substr(pos + 3);
}

// ── Exportação CSV de resultados ──────────────────────────────────────────────
static void exportarResultados(const std::vector<Metricas>& ordenacao,
                               const std::vector<Metricas>& busca) {
    std::ofstream arq("resultados.csv");
    if (!arq.is_open()) { std::cerr << "[AVISO] Nao foi possivel criar resultados.csv\n"; return; }

    arq << "Tipo;Campo;Algoritmo;N;Comparacoes;Trocas;Verificacoes;"
        << "Tempo_ms;Encontrado;Posicao;Status\n";

    for (const auto& m : ordenacao) {
        std::string campo;
        std::string algoritmo;
        separarCampoAlgoritmo(m.nomeAlgoritmo, campo, algoritmo);

        bool pulado = (m.comparacoes < 0 || m.trocas < 0 || m.tempoMs < 0.0);

        arq << "Ordenacao" << ";"
            << escaparCSV(campo) << ";"
            << escaparCSV(algoritmo) << ";"
            << m.tamanho << ";";

        if (pulado) {
            arq << ";;;;;;PULADO\n";
        } else {
            arq << m.comparacoes << ";"
                << m.trocas << ";"
                << ";"
                << std::fixed << std::setprecision(4) << m.tempoMs << ";"
                << ";"
                << ";"
                << "OK\n";
        }
    }

    for (const auto& m : busca) {
        // Extrai tipo de caso da busca do nome do algoritmo
        std::string tipoCaso = "";
        if (m.nomeAlgoritmo.find("Melhor") != std::string::npos) tipoCaso = "Melhor";
        else if (m.nomeAlgoritmo.find("Medio") != std::string::npos) tipoCaso = "Medio";
        else if (m.nomeAlgoritmo.find("Pior") != std::string::npos) tipoCaso = "Pior";

        arq << "Busca" << ";"
            << "ID" << ";"
            << escaparCSV(m.nomeAlgoritmo) << ";"
            << m.tamanho << ";"
            << ";"
            << ";"
            << m.verificacoes << ";"
            << std::fixed << std::setprecision(4) << m.tempoMs << ";"
            << (m.encontrado ? "Sim" : "Nao") << ";"
            << m.posicao << ";"
            << tipoCaso << "\n";
    }

    std::cout << "\n[INFO] Resultados exportados para: resultados.csv\n";
}

// ── Bateria de testes de ordenação ───────────────────────────────────────────
static std::vector<Metricas> bateriaOrdenacao(const std::vector<Registro>& dadosBase,
                                               const Comparador& cmp,
                                               const std::string& campo) {
    std::vector<Metricas> historico;

    std::cout << "\n>>> Ordenando por campo: " << campo << " <<<\n";
    cabecalhoOrdenacao();

    for (int tam : TAMANHOS) {
        if (tam > static_cast<int>(dadosBase.size())) {
            std::cout << "[AVISO] Dataset menor que " << tam << " registros. Pulando.\n";
            continue;
        }

        std::cout << "\n[TESTE] Subconjunto de " << tam << " registros:\n";

        // Bubble Sort
        if (campo == "ID" || tam <= LIMITE_BUBBLE_GERAL) {
            std::vector<Registro> copia(dadosBase.begin(), dadosBase.begin() + tam);
            Metricas m;
            bubbleSort(copia, cmp, m);
            validarOrdenacao(copia, cmp, m.nomeAlgoritmo, tam);
            m.imprimir();
            m.nomeAlgoritmo = campo + " - " + m.nomeAlgoritmo;
            historico.push_back(m);
        } else {
            std::cout << std::left
                      << std::setw(22) << "Bubble Sort"
                      << std::setw(10) << tam
                      << std::setw(18) << "PULADO"
                      << std::setw(18) << "PULADO"
                      << std::setw(12) << "O(n^2)"
                      << "\n";

            Metricas m;
            m.nomeAlgoritmo = campo + " - Bubble Sort";
            m.tamanho = tam;
            m.comparacoes = -1;
            m.trocas = -1;
            m.tempoMs = -1.0;
            historico.push_back(m);
        }

        // Merge Sort
        {
            std::vector<Registro> copia(dadosBase.begin(), dadosBase.begin() + tam);
            Metricas m;
            mergeSort(copia, cmp, m);
            validarOrdenacao(copia, cmp, m.nomeAlgoritmo, tam);
            m.imprimir();
            m.nomeAlgoritmo = campo + " - " + m.nomeAlgoritmo;
            historico.push_back(m);
        }

        // Quick Sort
        {
            std::vector<Registro> copia(dadosBase.begin(), dadosBase.begin() + tam);
            Metricas m;
            quickSort(copia, cmp, m);
            validarOrdenacao(copia, cmp, m.nomeAlgoritmo, tam);
            m.imprimir();
            m.nomeAlgoritmo = campo + " - " + m.nomeAlgoritmo;
            historico.push_back(m);
        }

        std::cout << std::string(80, '-') << "\n";
    }

    return historico;
}

// ── Bateria de testes de busca ────────────────────────────────────────────────
static std::vector<Metricas> bateriaBusca(const std::vector<Registro>& dadosBase,
                                           const Comparador& cmp) {
    std::vector<Metricas> historico;

    // Usamos o maior bloco disponível
    int tam = std::min(static_cast<int>(TAMANHOS.back()),
                       static_cast<int>(dadosBase.size()));

    std::vector<Registro> bloco(dadosBase.begin(), dadosBase.begin() + tam);

    // Determina alvos: melhor caso (posição 0), médio (meio), pior (fim)
    long long idMelhor = bloco.front().id;
    long long idMedio  = bloco[bloco.size() / 2].id;
    long long idPior   = bloco.back().id;

    // Ordena uma cópia para a busca binária
    std::vector<Registro> ordenado = bloco;
    Metricas mOrd;
    quickSort(ordenado, cmp, mOrd);

    struct Caso { std::string desc; long long id; std::string tipo; };
    std::vector<Caso> casos = {
        {"Melhor caso (primeiro elemento)", idMelhor, "Melhor"},
        {"Caso medio  (elemento do meio)", idMedio, "Medio"},
        {"Pior caso   (ultimo elemento)", idPior, "Pior"}
    };

    for (const auto& c : casos) {
        std::cout << "\n--- " << c.tipo << " caso de busca: " << c.desc << " ---\n";
        cabecalhoBusca();

        // Busca Sequencial (dados NAO ordenados)
        {
            Metricas m;
            m.tamanho = tam;
            long long alvo = c.id;
            buscaSequencial(bloco,
                            [alvo](const Registro& r){ return r.id == alvo; },
                            m);
            m.nomeAlgoritmo = "Seq (nao ord.) - " + c.tipo;
            imprimirBusca(m);
            historico.push_back(m);
        }

        // Busca Binária (dados ordenados por id)
        {
            Metricas m;
            m.tamanho = tam;
            long long alvo = c.id;
            buscaBinaria(ordenado,
                         [alvo](const Registro& r) -> int {
                             if (r.id < alvo) return -1;
                             if (r.id > alvo) return  1;
                             return 0;
                         },
                         m);
            m.nomeAlgoritmo = "Binaria (ord.) - " + c.tipo;
            imprimirBusca(m);
            historico.push_back(m);
        }
    }

    return historico;
}

// ── Menu interativo ───────────────────────────────────────────────────────────
static void menu(const std::vector<Registro>& dados) {
    int opcao = -1;
    while (opcao != 0) {
        std::cout << "\n"
                  << std::string(50, '=') << "\n"
                  << "  MENU PRINCIPAL\n"
                  << std::string(50, '-') << "\n"
                  << "  [1] Bateria completa de testes (todos os subconjuntos e métricas exportadas)\n"
                  << "  [2] Ordenar por ID\n"
                  << "  [3] Ordenar por Nome\n"
                  << "  [4] Ordenar por Valor\n"
                  << "  [5] Testes de Busca (melhor/médio/pior caso)\n"
                  << "  [6] Ver amostra do dataset\n"
                  << "  [0] Sair\n"
                  << std::string(50, '=') << "\n"
                  << "  Opcao: ";
        std::cin >> opcao;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (opcao) {
            case 1: {
                std::cout << "\n[INFO] Rodando bateria completa de testes em todos os subconjuntos...\n";
                auto mOrd  = bateriaOrdenacao(dados, compPorId, "ID");
                auto mNome = bateriaOrdenacao(dados, compPorNome, "Nome");
                auto mValor = bateriaOrdenacao(dados, compPorValor, "Valor");

                mOrd.insert(mOrd.end(), mNome.begin(), mNome.end());
                mOrd.insert(mOrd.end(), mValor.begin(), mValor.end());

                auto mBusc = bateriaBusca(dados, compPorId);
                exportarResultados(mOrd, mBusc);
                std::cout << "\n[INFO] Bateria completa finalizada. Resultados prontos para análise e gráficos.\n";
                break;
            }
            case 2: bateriaOrdenacao(dados, compPorId,    "ID");    break;
            case 3: bateriaOrdenacao(dados, compPorNome,  "Nome");  break;
            case 4: bateriaOrdenacao(dados, compPorValor, "Valor"); break;
            case 5: {
                std::cout << "\n[INFO] Testando buscas nos casos melhor, médio e pior...\n";
                auto mBusc = bateriaBusca(dados, compPorId);
                std::vector<Metricas> vazio;
                exportarResultados(vazio, mBusc);
                std::cout << "\n[INFO] Resultados de busca exportados para análise detalhada.\n";
                break;
            }
            case 6: imprimirAmostra(dados, 10); break;
            case 0: std::cout << "  Encerrando.\n"; break;
            default: std::cout << "  Opcao invalida.\n";
        }
    }
}

// ── main ──────────────────────────────────────────────────────────────────────
int main() {
    std::cout << std::string(60, '=') << "\n"
              << "  Analise de Algoritmos de Ordenacao e Busca\n"
              << "  Jandrei Sartori Spancerski\n"
              << std::string(60, '=') << "\n\n";

    const int limiteLeitura = TAMANHOS.back();

    std::cout << "[INFO] Dataset fixo: " << DATASET_FIXO << "\n"
              << "[INFO] Limite de leitura: " << limiteLeitura << " registros\n";

    std::vector<Registro> dados = carregarCSV(DATASET_FIXO, limiteLeitura);

    if (dados.empty()) {
        std::cerr << "[ERRO] Nenhum dado foi carregado de " << DATASET_FIXO << ".\n"
                  << "       Confirme se o arquivo esta na raiz do projeto.\n";
        return 1;
    }

    std::cout << "[INFO] Total de registros disponiveis: " << dados.size() << "\n";

    // 2. Exibe amostra e abre o menu
    imprimirAmostra(dados, 5);
    menu(dados);

    return 0;
}
