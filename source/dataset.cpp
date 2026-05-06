#include "../include/dataset.h"

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

static std::vector<std::string> splitCSV(const std::string& linha, char sep) {
    std::vector<std::string> campos;
    std::stringstream ss(linha);
    std::string campo;

    while (std::getline(ss, campo, sep)) {
        if (!campo.empty() && campo.front() == '"') campo.erase(0, 1);
        if (!campo.empty() && campo.back() == '"') campo.pop_back();
        if (!campo.empty() && campo.back() == '\r') campo.pop_back();
        campos.push_back(campo);
    }

    return campos;
}

static char detectarSeparador(const std::string& cabecalho) {
    int pontoVirgula = static_cast<int>(std::count(cabecalho.begin(), cabecalho.end(), ';'));
    int virgula = static_cast<int>(std::count(cabecalho.begin(), cabecalho.end(), ','));
    return (pontoVirgula >= virgula) ? ';' : ',';
}

static int indiceColuna(const std::vector<std::string>& cabecalho,
                        const std::string& nome,
                        int fallback) {
    for (int i = 0; i < static_cast<int>(cabecalho.size()); ++i) {
        if (cabecalho[i] == nome) return i;
    }
    return fallback;
}

std::vector<Registro> carregarCSV(const std::string& caminho, int limite) {
    std::vector<Registro> dados;
    std::ifstream arquivo(caminho);

    if (!arquivo.is_open()) {
        std::cerr << "[AVISO] Nao foi possivel abrir: " << caminho << "\n";
        return dados;
    }

    std::string cabecalhoLinha;
    if (!std::getline(arquivo, cabecalhoLinha)) {
        std::cerr << "[AVISO] Arquivo vazio: " << caminho << "\n";
        return dados;
    }

    if (cabecalhoLinha.size() >= 3 &&
        static_cast<unsigned char>(cabecalhoLinha[0]) == 0xEF &&
        static_cast<unsigned char>(cabecalhoLinha[1]) == 0xBB &&
        static_cast<unsigned char>(cabecalhoLinha[2]) == 0xBF) {
        cabecalhoLinha.erase(0, 3);
    }

    char sep = detectarSeparador(cabecalhoLinha);
    auto cabecalho = splitCSV(cabecalhoLinha, sep);

    int idxId = indiceColuna(cabecalho, "NU_INSCRICAO", 0);
    int idxNome = indiceColuna(cabecalho, "NO_MUNICIPIO_RESIDENCIA", 1);
    int idxValor = indiceColuna(cabecalho, "NU_NOTA_MT", 2);
    int maxIdx = std::max({idxId, idxNome, idxValor});

    std::cout << "[INFO] Separador detectado: '" << sep << "'\n"
              << "[INFO] Colunas usadas: id=" << idxId
              << ", nome=" << idxNome
              << ", valor=" << idxValor << "\n";

    if (limite > 0) dados.reserve(limite);

    std::string linha;
    int lidos = 0;
    int pulados = 0;

    while (std::getline(arquivo, linha)) {
        if (linha.empty() || linha == "\r") continue;

        auto campos = splitCSV(linha, sep);
        if (static_cast<int>(campos.size()) <= maxIdx) {
            ++pulados;
            continue;
        }

        Registro r;
        try {
            r.id = std::stoll(campos[idxId]);
            r.nome = campos[idxNome];

            std::string valor = campos[idxValor];
            std::replace(valor.begin(), valor.end(), ',', '.');
            r.valor = valor.empty() ? 0.0 : std::stod(valor);
        } catch (...) {
            ++pulados;
            continue;
        }

        dados.push_back(r);
        ++lidos;

        if (limite > 0 && lidos >= limite) break;
    }

    if (pulados > 0) {
        std::cout << "[INFO] " << pulados << " linhas ignoradas.\n";
    }
    std::cout << "[INFO] " << lidos << " registros carregados de: " << caminho << "\n";

    return dados;
}

std::vector<Registro> gerarDadosAleatorios(int quantidade) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    const char* nomes[] = {
        "Produto", "Item", "Artigo", "Mercadoria",
        "Bem", "Objeto", "Material", "Recurso"
    };

    std::vector<Registro> dados;
    dados.reserve(quantidade);

    for (int i = 0; i < quantidade; ++i) {
        Registro r;
        r.id = 100000 + (std::rand() % 900000);
        r.nome = std::string(nomes[std::rand() % 8]) + "_" + std::to_string(i);
        r.valor = (std::rand() % 100000) / 100.0;
        dados.push_back(r);
    }

    std::cout << "[INFO] " << quantidade << " registros sinteticos gerados.\n";
    return dados;
}

void imprimirAmostra(const std::vector<Registro>& dados, int n) {
    int exibir = std::min(n, static_cast<int>(dados.size()));
    std::cout << "\n--- Amostra de dados (" << exibir << " primeiros registros) ---\n";
    std::cout << std::left
              << std::setw(14) << "ID"
              << std::setw(30) << "Nome"
              << std::setw(12) << "Valor"
              << "\n"
              << std::string(56, '-') << "\n";

    for (int i = 0; i < exibir; ++i) {
        std::cout << std::setw(14) << dados[i].id
                  << std::setw(30) << dados[i].nome
                  << std::setw(12) << std::fixed << std::setprecision(2)
                  << dados[i].valor << "\n";
    }

    std::cout << "\n";
}
