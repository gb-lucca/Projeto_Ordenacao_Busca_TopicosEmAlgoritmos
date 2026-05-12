from collections import defaultdict
from csv import DictReader, DictWriter
from pathlib import Path


ARQUIVO_RESULTADOS = Path("resultados.csv")
PASTA_SAIDA = Path("graficos")
CORES = ["#1f77b4", "#d62728", "#2ca02c", "#9467bd", "#ff7f0e", "#17becf"]


def numero(valor):
    try:
        if valor is None or valor == "":
            return None
        return float(valor)
    except ValueError:
        return None


def carregar_resultados():
    if not ARQUIVO_RESULTADOS.exists():
        raise FileNotFoundError(
            "Arquivo resultados.csv nao encontrado. Rode a opcao 1 da bateria completa primeiro."
        )

    with ARQUIVO_RESULTADOS.open(newline="", encoding="utf-8") as arquivo:
        linhas = list(DictReader(arquivo, delimiter=";"))

    for linha in linhas:
        for campo in ["N", "Comparacoes", "Trocas", "Verificacoes", "Tempo_ms", "Posicao"]:
            linha[campo] = numero(linha.get(campo))

    return linhas


def escala(valor, minimo, maximo, destino_min, destino_max):
    if maximo == minimo:
        return (destino_min + destino_max) / 2
    proporcao = (valor - minimo) / (maximo - minimo)
    return destino_min + proporcao * (destino_max - destino_min)


def salvar_svg_linhas(dados, titulo, eixo_y, arquivo_saida, agrupar_por=None):
    agrupar_por = agrupar_por or ["Algoritmo"]
    largura, altura = 980, 620
    margem_esq, margem_dir, margem_top, margem_bottom = 90, 220, 70, 85
    plot_x1, plot_y1 = margem_esq, margem_top
    plot_x2, plot_y2 = largura - margem_dir, altura - margem_bottom

    series = defaultdict(list)
    for linha in dados:
        chave = " - ".join(str(linha[campo]) for campo in agrupar_por if linha.get(campo) != "")
        if linha[eixo_y] is not None:
            series[chave].append((linha["N"], linha[eixo_y]))

    valores_x = sorted({x for pontos in series.values() for x, _ in pontos})
    valores_y = [y for pontos in series.values() for _, y in pontos]
    if not valores_x or not valores_y:
        return

    min_x, max_x = min(valores_x), max(valores_x)
    min_y, max_y = 0, max(valores_y)

    partes = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{largura}" height="{altura}" viewBox="0 0 {largura} {altura}">',
        '<rect width="100%" height="100%" fill="white"/>',
        f'<text x="{largura / 2}" y="35" text-anchor="middle" font-family="Arial" font-size="22" font-weight="700">{titulo}</text>',
        f'<line x1="{plot_x1}" y1="{plot_y2}" x2="{plot_x2}" y2="{plot_y2}" stroke="#222"/>',
        f'<line x1="{plot_x1}" y1="{plot_y1}" x2="{plot_x1}" y2="{plot_y2}" stroke="#222"/>',
    ]

    for i in range(6):
        y_val = min_y + (max_y - min_y) * i / 5
        y = escala(y_val, min_y, max_y, plot_y2, plot_y1)
        partes.append(f'<line x1="{plot_x1}" y1="{y:.1f}" x2="{plot_x2}" y2="{y:.1f}" stroke="#ddd"/>')
        partes.append(f'<text x="{plot_x1 - 10}" y="{y + 4:.1f}" text-anchor="end" font-family="Arial" font-size="12">{y_val:.2f}</text>')

    for x_val in valores_x:
        x = escala(x_val, min_x, max_x, plot_x1, plot_x2)
        partes.append(f'<line x1="{x:.1f}" y1="{plot_y2}" x2="{x:.1f}" y2="{plot_y2 + 6}" stroke="#222"/>')
        partes.append(f'<text x="{x:.1f}" y="{plot_y2 + 24}" text-anchor="middle" font-family="Arial" font-size="12">{int(x_val)}</text>')

    for indice, (nome, pontos) in enumerate(sorted(series.items())):
        cor = CORES[indice % len(CORES)]
        pontos_ordenados = sorted(pontos)
        coords = []
        for x_val, y_val in pontos_ordenados:
            x = escala(x_val, min_x, max_x, plot_x1, plot_x2)
            y = escala(y_val, min_y, max_y, plot_y2, plot_y1)
            coords.append(f"{x:.1f},{y:.1f}")
            partes.append(f'<circle cx="{x:.1f}" cy="{y:.1f}" r="4" fill="{cor}"/>')

        partes.append(f'<polyline points="{" ".join(coords)}" fill="none" stroke="{cor}" stroke-width="2.5"/>')
        leg_y = margem_top + 26 * indice
        partes.append(f'<rect x="{plot_x2 + 35}" y="{leg_y - 10}" width="14" height="14" fill="{cor}"/>')
        partes.append(f'<text x="{plot_x2 + 58}" y="{leg_y + 2}" font-family="Arial" font-size="14">{nome}</text>')

    partes.append(f'<text x="{(plot_x1 + plot_x2) / 2}" y="{altura - 28}" text-anchor="middle" font-family="Arial" font-size="14">Quantidade de registros</text>')
    partes.append(f'<text x="22" y="{(plot_y1 + plot_y2) / 2}" transform="rotate(-90 22 {(plot_y1 + plot_y2) / 2})" text-anchor="middle" font-family="Arial" font-size="14">{eixo_y}</text>')
    partes.append("</svg>")

    arquivo_saida.write_text("\n".join(partes), encoding="utf-8")


def salvar_svg_barras(dados, titulo, eixo_y, arquivo_saida):
    largura, altura = 980, 620
    margem_esq, margem_dir, margem_top, margem_bottom = 90, 180, 70, 100
    plot_x1, plot_y1 = margem_esq, margem_top
    plot_x2, plot_y2 = largura - margem_dir, altura - margem_bottom

    grupos = defaultdict(dict)
    algoritmos = sorted({linha["Algoritmo"] for linha in dados})
    casos = ["Melhor", "Medio", "Pior"]

    for linha in dados:
        if linha[eixo_y] is not None:
            grupos[linha["Caso"]][linha["Algoritmo"]] = linha[eixo_y]

    max_y = max((linha[eixo_y] or 0 for linha in dados), default=0)
    if max_y == 0:
        return

    partes = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{largura}" height="{altura}" viewBox="0 0 {largura} {altura}">',
        '<rect width="100%" height="100%" fill="white"/>',
        f'<text x="{largura / 2}" y="35" text-anchor="middle" font-family="Arial" font-size="22" font-weight="700">{titulo}</text>',
        f'<line x1="{plot_x1}" y1="{plot_y2}" x2="{plot_x2}" y2="{plot_y2}" stroke="#222"/>',
        f'<line x1="{plot_x1}" y1="{plot_y1}" x2="{plot_x1}" y2="{plot_y2}" stroke="#222"/>',
    ]

    for i in range(6):
        y_val = max_y * i / 5
        y = escala(y_val, 0, max_y, plot_y2, plot_y1)
        partes.append(f'<line x1="{plot_x1}" y1="{y:.1f}" x2="{plot_x2}" y2="{y:.1f}" stroke="#ddd"/>')
        partes.append(f'<text x="{plot_x1 - 10}" y="{y + 4:.1f}" text-anchor="end" font-family="Arial" font-size="12">{y_val:.2f}</text>')

    grupo_largura = (plot_x2 - plot_x1) / len(casos)
    barra_largura = grupo_largura / (len(algoritmos) + 1)

    for i, caso in enumerate(casos):
        base_x = plot_x1 + i * grupo_largura
        partes.append(f'<text x="{base_x + grupo_largura / 2:.1f}" y="{plot_y2 + 28}" text-anchor="middle" font-family="Arial" font-size="13">{caso}</text>')
        for j, algoritmo in enumerate(algoritmos):
            valor = grupos.get(caso, {}).get(algoritmo, 0)
            x = base_x + (j + 0.5) * barra_largura
            y = escala(valor, 0, max_y, plot_y2, plot_y1)
            h = plot_y2 - y
            cor = CORES[j % len(CORES)]
            partes.append(f'<rect x="{x:.1f}" y="{y:.1f}" width="{barra_largura * 0.75:.1f}" height="{h:.1f}" fill="{cor}"/>')

    for indice, nome in enumerate(algoritmos):
        cor = CORES[indice % len(CORES)]
        leg_y = margem_top + 26 * indice
        partes.append(f'<rect x="{plot_x2 + 35}" y="{leg_y - 10}" width="14" height="14" fill="{cor}"/>')
        partes.append(f'<text x="{plot_x2 + 58}" y="{leg_y + 2}" font-family="Arial" font-size="14">{nome}</text>')

    partes.append(f'<text x="22" y="{(plot_y1 + plot_y2) / 2}" transform="rotate(-90 22 {(plot_y1 + plot_y2) / 2})" text-anchor="middle" font-family="Arial" font-size="14">{eixo_y}</text>')
    partes.append("</svg>")

    arquivo_saida.write_text("\n".join(partes), encoding="utf-8")


def gerar_graficos_ordenacao(linhas):
    ordenacao = [l for l in linhas if l["Tipo"] == "Ordenacao" and l["Status"] == "OK"]
    for campo in sorted({l["Campo"] for l in ordenacao}):
        dados_campo = [l for l in ordenacao if l["Campo"] == campo]
        nome = campo.lower()
        salvar_svg_linhas(dados_campo, f"Tempo de ordenacao - {campo}", "Tempo_ms", PASTA_SAIDA / f"ordenacao_{nome}_tempo.svg")
        salvar_svg_linhas(dados_campo, f"Comparacoes de ordenacao - {campo}", "Comparacoes", PASTA_SAIDA / f"ordenacao_{nome}_comparacoes.svg")
        salvar_svg_linhas(dados_campo, f"Trocas/atribuicoes de ordenacao - {campo}", "Trocas", PASTA_SAIDA / f"ordenacao_{nome}_trocas.svg")

    melhores = {}
    for linha in ordenacao:
        chave = (linha["Campo"], int(linha["N"]))
        atual = melhores.get(chave)
        if atual is None or linha["Tempo_ms"] < atual["Tempo_ms"]:
            melhores[chave] = linha

    salvar_resumo(PASTA_SAIDA / "resumo_melhor_ordenacao.csv", melhores.values(),
                  ["Campo", "N", "Algoritmo", "Tempo_ms", "Comparacoes", "Trocas"])


def gerar_graficos_busca(linhas):
    busca = [l for l in linhas if l["Tipo"] == "Busca" and l["Status"] == "OK"]
    salvar_svg_linhas(busca, "Verificacoes por tamanho nas buscas", "Verificacoes", PASTA_SAIDA / "busca_verificacoes_por_n.svg", ["Algoritmo", "Caso"])
    salvar_svg_linhas(busca, "Tempo por tamanho nas buscas", "Tempo_ms", PASTA_SAIDA / "busca_tempo_por_n.svg", ["Algoritmo", "Caso"])

    for n in sorted({int(l["N"]) for l in busca}):
        dados_n = [l for l in busca if int(l["N"]) == n]
        salvar_svg_barras(dados_n, f"Verificacoes por caso de busca - N={n}", "Verificacoes", PASTA_SAIDA / f"busca_verificacoes_casos_{n}.svg")

    melhores = {}
    for linha in busca:
        chave = (int(linha["N"]), linha["Caso"])
        atual = melhores.get(chave)
        if atual is None or linha["Verificacoes"] < atual["Verificacoes"]:
            melhores[chave] = linha

    salvar_resumo(PASTA_SAIDA / "resumo_melhor_busca.csv", melhores.values(),
                  ["N", "Caso", "Algoritmo", "Verificacoes", "Tempo_ms", "Encontrado"])


def salvar_resumo(caminho, linhas, campos):
    with caminho.open("w", newline="", encoding="utf-8") as arquivo:
        writer = DictWriter(arquivo, fieldnames=campos, delimiter=";")
        writer.writeheader()
        for linha in sorted(linhas, key=lambda item: tuple(str(item.get(c, "")) for c in campos[:2])):
            writer.writerow({campo: linha.get(campo, "") for campo in campos})


def main():
    PASTA_SAIDA.mkdir(exist_ok=True)
    linhas = carregar_resultados()
    gerar_graficos_ordenacao(linhas)
    gerar_graficos_busca(linhas)
    print(f"[INFO] Graficos SVG e resumos salvos em: {PASTA_SAIDA.resolve()}")


if __name__ == "__main__":
    main()
