/**
 * ============================================================
 * Microssistema de Analise de Algoritmos de Ordenacao e Busca
 * Disciplina: Topicos em Algoritmos
 * ============================================================
 *
 * Uso:
 *   .\ordenacao.exe [arquivo.csv]
 *
 * Se nenhum arquivo for fornecido, o programa usa
 * MICRODADOS_ENEM_2019.csv na raiz do projeto.
 */

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "dataset.h"
#include "metrics.h"
#include "search.h"
#include "sorting.h"

static const std::string DATASET_FIXO = "MICRODADOS_ENEM_2019.csv";
static const std::vector<int> TAMANHOS = {10000, 20000, 30000, 50000, 1000000};
static const int LIMITE_BUBBLE_GERAL = 10000;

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
              << std::setw(28) << "Algoritmo"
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
              << std::setw(28) << m.nomeAlgoritmo
              << std::setw(10) << m.tamanho
              << std::setw(18) << m.verificacoes
              << std::setw(14) << std::fixed << std::setprecision(4) << m.tempoMs
              << std::setw(12) << (m.encontrado ? "Sim" : "Nao")
              << std::setw(10) << m.posicao
              << "\n";
}

static std::string formatarDouble(double valor, int casas = 4) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(casas) << valor;
    return oss.str();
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

static void separarAlgoritmoCaso(const std::string& nomeCompleto,
                                 std::string& algoritmo,
                                 std::string& caso) {
    std::size_t pos = nomeCompleto.find(" - ");
    if (pos == std::string::npos) {
        algoritmo = nomeCompleto;
        caso = "";
        return;
    }

    algoritmo = nomeCompleto.substr(0, pos);
    caso = nomeCompleto.substr(pos + 3);
}

static std::string observacaoBusca(const std::string& algoritmo, const std::string& caso) {
    if (algoritmo.find("Sequencial") != std::string::npos) {
        if (caso == "Melhor") return "Alvo na primeira posicao do bloco nao ordenado";
        if (caso == "Medio") return "Alvo aproximadamente no meio do bloco nao ordenado";
        if (caso == "Pior") return "Alvo na ultima posicao do bloco nao ordenado";
    }

    if (algoritmo.find("Binaria") != std::string::npos) {
        if (caso == "Melhor") return "Alvo na primeira comparacao da busca binaria";
        if (caso == "Medio") return "Alvo encontrado apos reducoes intermediarias";
        if (caso == "Pior") return "Alvo ausente, forca esgotar o intervalo de busca";
    }

    return "";
}

static void imprimirResumoOrdenacao(const std::vector<Metricas>& ordenacao) {
    std::cout << "\n"
              << std::string(96, '=') << "\n"
              << "RESUMO COMPARATIVO - ORDENACAO\n"
              << std::string(96, '-') << "\n"
              << std::left
              << std::setw(12) << "Campo"
              << std::setw(10) << "N"
              << std::setw(18) << "Mais rapido"
              << std::setw(14) << "Tempo(ms)"
              << std::setw(22) << "Menos comparacoes"
              << std::setw(18) << "Menos trocas"
              << "\n"
              << std::string(96, '-') << "\n";

    for (const std::string campo : {"ID", "Nome", "Valor"}) {
        for (int tam : TAMANHOS) {
            const Metricas* melhorTempo = nullptr;
            const Metricas* melhorComp = nullptr;
            const Metricas* melhorTrocas = nullptr;

            for (const auto& m : ordenacao) {
                std::string campoM, algoritmoM;
                separarCampoAlgoritmo(m.nomeAlgoritmo, campoM, algoritmoM);
                if (campoM != campo || m.tamanho != tam || m.tempoMs < 0.0) continue;

                if (!melhorTempo || m.tempoMs < melhorTempo->tempoMs) melhorTempo = &m;
                if (!melhorComp || m.comparacoes < melhorComp->comparacoes) melhorComp = &m;
                if (!melhorTrocas || m.trocas < melhorTrocas->trocas) melhorTrocas = &m;
            }

            if (!melhorTempo) continue;

            std::string campoTmp, algTempo, algComp, algTrocas;
            separarCampoAlgoritmo(melhorTempo->nomeAlgoritmo, campoTmp, algTempo);
            separarCampoAlgoritmo(melhorComp->nomeAlgoritmo, campoTmp, algComp);
            separarCampoAlgoritmo(melhorTrocas->nomeAlgoritmo, campoTmp, algTrocas);

            std::cout << std::left
                      << std::setw(12) << campo
                      << std::setw(10) << tam
                      << std::setw(18) << algTempo
                      << std::setw(14) << formatarDouble(melhorTempo->tempoMs)
                      << std::setw(22) << algComp
                      << std::setw(18) << algTrocas
                      << "\n";
        }
    }
}

static void imprimirResumoBusca(const std::vector<Metricas>& busca) {
    std::cout << "\n"
              << std::string(96, '=') << "\n"
              << "RESUMO COMPARATIVO - BUSCA\n"
              << std::string(96, '-') << "\n"
              << std::left
              << std::setw(10) << "N"
              << std::setw(10) << "Caso"
              << std::setw(20) << "Mais rapido"
              << std::setw(14) << "Tempo(ms)"
              << std::setw(22) << "Menos verificacoes"
              << std::setw(16) << "Verificacoes"
              << "\n"
              << std::string(96, '-') << "\n";

    for (int tam : TAMANHOS) {
        for (const std::string caso : {"Melhor", "Medio", "Pior"}) {
            const Metricas* melhorTempo = nullptr;
            const Metricas* melhorVerif = nullptr;

            for (const auto& m : busca) {
                std::string algoritmoM, casoM;
                separarAlgoritmoCaso(m.nomeAlgoritmo, algoritmoM, casoM);
                if (m.tamanho != tam || casoM != caso) continue;

                if (!melhorTempo || m.tempoMs < melhorTempo->tempoMs) melhorTempo = &m;
                if (!melhorVerif || m.verificacoes < melhorVerif->verificacoes) melhorVerif = &m;
            }

            if (!melhorTempo) continue;

            std::string algTempo, casoTmp, algVerif;
            separarAlgoritmoCaso(melhorTempo->nomeAlgoritmo, algTempo, casoTmp);
            separarAlgoritmoCaso(melhorVerif->nomeAlgoritmo, algVerif, casoTmp);

            std::cout << std::left
                      << std::setw(10) << tam
                      << std::setw(10) << caso
                      << std::setw(20) << algTempo
                      << std::setw(14) << formatarDouble(melhorTempo->tempoMs)
                      << std::setw(22) << algVerif
                      << std::setw(16) << melhorVerif->verificacoes
                      << "\n";
        }
    }
}

static void exportarResultados(const std::vector<Metricas>& ordenacao,
                               const std::vector<Metricas>& busca) {
    std::ofstream arq("resultados.csv");
    if (!arq.is_open()) {
        std::cerr << "[AVISO] Nao foi possivel criar resultados.csv\n";
        return;
    }

    arq << "Tipo;Campo;Algoritmo;Caso;N;Comparacoes;Trocas;Verificacoes;"
        << "Tempo_ms;Encontrado;Posicao;Status;Observacao\n";

    for (const auto& m : ordenacao) {
        std::string campo;
        std::string algoritmo;
        separarCampoAlgoritmo(m.nomeAlgoritmo, campo, algoritmo);

        bool pulado = (m.comparacoes < 0 || m.trocas < 0 || m.tempoMs < 0.0);

        arq << "Ordenacao" << ";"
            << escaparCSV(campo) << ";"
            << escaparCSV(algoritmo) << ";"
            << ";"
            << m.tamanho << ";";

        if (pulado) {
            arq << ";;;;;;PULADO;"
                << "Algoritmo O(n^2) pulado para evitar tempo excessivo neste campo/tamanho\n";
        } else {
            arq << m.comparacoes << ";"
                << m.trocas << ";"
                << ";"
                << std::fixed << std::setprecision(4) << m.tempoMs << ";"
                << ";"
                << ";"
                << "OK;"
                << "Ordenacao validada com std::is_sorted\n";
        }
    }

    for (const auto& m : busca) {
        std::string algoritmo;
        std::string tipoCaso;
        separarAlgoritmoCaso(m.nomeAlgoritmo, algoritmo, tipoCaso);

        arq << "Busca" << ";"
            << "ID" << ";"
            << escaparCSV(algoritmo) << ";"
            << escaparCSV(tipoCaso) << ";"
            << m.tamanho << ";"
            << ";"
            << ";"
            << m.verificacoes << ";"
            << std::fixed << std::setprecision(4) << m.tempoMs << ";"
            << (m.encontrado ? "Sim" : "Nao") << ";"
            << m.posicao << ";"
            << "OK" << ";"
            << escaparCSV(observacaoBusca(algoritmo, tipoCaso)) << "\n";
    }

    std::cout << "\n[INFO] Resultados exportados para: resultados.csv\n";
}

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

        {
            std::vector<Registro> copia(dadosBase.begin(), dadosBase.begin() + tam);
            Metricas m;
            mergeSort(copia, cmp, m);
            validarOrdenacao(copia, cmp, m.nomeAlgoritmo, tam);
            m.imprimir();
            m.nomeAlgoritmo = campo + " - " + m.nomeAlgoritmo;
            historico.push_back(m);
        }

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

static std::vector<Metricas> bateriaBusca(const std::vector<Registro>& dadosBase,
                                           const Comparador& cmp) {
    std::vector<Metricas> historico;

    for (int tam : TAMANHOS) {
        if (tam > static_cast<int>(dadosBase.size())) {
            std::cout << "[AVISO] Dataset menor que " << tam << " registros. Pulando buscas.\n";
            continue;
        }

        std::vector<Registro> bloco(dadosBase.begin(), dadosBase.begin() + tam);
        std::vector<Registro> ordenado = bloco;
        Metricas mOrd;
        quickSort(ordenado, cmp, mOrd);

        struct Caso {
            std::string tipo;
            std::string descSequencial;
            long long alvoSequencial;
            std::string descBinaria;
            long long alvoBinaria;
        };

        long long alvoAusente = ordenado.back().id + 1;
        std::vector<Caso> casos = {
            {
                "Melhor",
                "sequencial encontra no primeiro elemento; binaria encontra no meio",
                bloco.front().id,
                "primeira comparacao da busca binaria",
                ordenado[(ordenado.size() - 1) / 2].id
            },
            {
                "Medio",
                "sequencial encontra no meio; binaria encontra apos algumas divisoes",
                bloco[bloco.size() / 2].id,
                "elemento intermediario do vetor ordenado",
                ordenado[ordenado.size() / 4].id
            },
            {
                "Pior",
                "sequencial encontra no ultimo elemento; binaria procura alvo ausente",
                bloco.back().id,
                "alvo ausente para esgotar o intervalo",
                alvoAusente
            }
        };

        std::cout << "\n[TESTE] Buscas no subconjunto de " << tam << " registros\n";

        for (const auto& c : casos) {
            std::cout << "\n--- " << c.tipo << " caso de busca ---\n"
                      << "Seq: " << c.descSequencial << "\n"
                      << "Bin: " << c.descBinaria << "\n";
            cabecalhoBusca();

            {
                Metricas m;
                m.tamanho = tam;
                long long alvo = c.alvoSequencial;
                buscaSequencial(bloco,
                                [alvo](const Registro& r){ return r.id == alvo; },
                                m);
                m.nomeAlgoritmo = "Busca Sequencial - " + c.tipo;
                imprimirBusca(m);
                historico.push_back(m);
            }

            {
                Metricas m;
                m.tamanho = tam;
                long long alvo = c.alvoBinaria;
                buscaBinaria(ordenado,
                             [alvo](const Registro& r) -> int {
                                 if (r.id < alvo) return -1;
                                 if (r.id > alvo) return  1;
                                 return 0;
                             },
                             m);
                m.nomeAlgoritmo = "Busca Binaria - " + c.tipo;
                imprimirBusca(m);
                historico.push_back(m);
            }
        }
    }

    return historico;
}

static void menu(const std::vector<Registro>& dados) {
    int opcao = -1;
    while (opcao != 0) {
        std::cout << "\n"
                  << std::string(50, '=') << "\n"
                  << "  MENU PRINCIPAL\n"
                  << std::string(50, '-') << "\n"
                  << "  [1] Bateria completa de testes (10k, 20k, 30k, 50k, 1M + CSV)\n"
                  << "  [2] Ordenar por ID\n"
                  << "  [3] Ordenar por Nome\n"
                  << "  [4] Ordenar por Valor\n"
                  << "  [5] Testes de Busca (melhor/medio/pior em todos os tamanhos)\n"
                  << "  [6] Ver amostra do dataset\n"
                  << "  [0] Sair\n"
                  << std::string(50, '=') << "\n"
                  << "  Opcao: ";
        std::cin >> opcao;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (opcao) {
            case 1: {
                std::cout << "\n[INFO] Rodando bateria completa em 10k, 20k, 30k, 50k e 1M...\n";
                auto mOrd = bateriaOrdenacao(dados, compPorId, "ID");
                auto mNome = bateriaOrdenacao(dados, compPorNome, "Nome");
                auto mValor = bateriaOrdenacao(dados, compPorValor, "Valor");

                mOrd.insert(mOrd.end(), mNome.begin(), mNome.end());
                mOrd.insert(mOrd.end(), mValor.begin(), mValor.end());

                auto mBusc = bateriaBusca(dados, compPorId);
                exportarResultados(mOrd, mBusc);
                imprimirResumoOrdenacao(mOrd);
                imprimirResumoBusca(mBusc);
                std::cout << "\n[INFO] Bateria completa finalizada. CSV pronto para graficos/artigo.\n";
                break;
            }
            case 2: {
                auto m = bateriaOrdenacao(dados, compPorId, "ID");
                imprimirResumoOrdenacao(m);
                break;
            }
            case 3: {
                auto m = bateriaOrdenacao(dados, compPorNome, "Nome");
                imprimirResumoOrdenacao(m);
                break;
            }
            case 4: {
                auto m = bateriaOrdenacao(dados, compPorValor, "Valor");
                imprimirResumoOrdenacao(m);
                break;
            }
            case 5: {
                std::cout << "\n[INFO] Testando buscas nos casos melhor, medio e pior...\n";
                auto mBusc = bateriaBusca(dados, compPorId);
                std::vector<Metricas> vazio;
                exportarResultados(vazio, mBusc);
                imprimirResumoBusca(mBusc);
                std::cout << "\n[INFO] Resultados de busca exportados para analise detalhada.\n";
                break;
            }
            case 6:
                imprimirAmostra(dados, 10);
                break;
            case 0:
                std::cout << "  Encerrando.\n";
                break;
            default:
                std::cout << "  Opcao invalida.\n";
        }
    }
}

int main(int argc, char* argv[]) {
    std::cout << std::string(60, '=') << "\n"
              << "  Analise de Algoritmos de Ordenacao e Busca\n"
              << std::string(60, '=') << "\n\n";

    const std::string arquivoEntrada = (argc > 1) ? argv[1] : DATASET_FIXO;
    const int limiteLeitura = TAMANHOS.back();

    std::cout << "[INFO] Dataset: " << arquivoEntrada << "\n"
              << "[INFO] Subconjuntos da bateria: 10000, 20000, 30000, 50000, 1000000\n"
              << "[INFO] Limite de leitura: " << limiteLeitura << " registros\n";

    std::vector<Registro> dados = carregarCSV(arquivoEntrada, limiteLeitura);

    if (dados.empty()) {
        std::cerr << "[ERRO] Nenhum dado foi carregado de " << arquivoEntrada << ".\n"
                  << "       Confirme se o arquivo esta na raiz do projeto.\n";
        return 1;
    }

    std::cout << "[INFO] Total de registros disponiveis: " << dados.size() << "\n";

    imprimirAmostra(dados, 5);
    menu(dados);

    return 0;
}
