import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns

# Carregar resultados
df = pd.read_csv('resultados.csv', sep=';')

# Filtrar apenas ordenação
ord_df = df[df['Tipo'] == 'Ordenacao'].copy()
ord_df = ord_df[ord_df['Comparacoes'].notnull()]

# Gráfico: Tempo x N (por algoritmo)
plt.figure(figsize=(10,6))
sns.lineplot(data=ord_df, x='N', y='Tempo_ms', hue='Algoritmo', marker='o')
plt.title('Tempo de Execução por Algoritmo')
plt.ylabel('Tempo (ms)')
plt.xlabel('Quantidade de Registros')
plt.grid(True)
plt.savefig('tempo_algoritmos.png')
plt.show()

# Gráfico: Comparações x N
plt.figure(figsize=(10,6))
sns.lineplot(data=ord_df, x='N', y='Comparacoes', hue='Algoritmo', marker='o')
plt.title('Comparações por Algoritmo')
plt.ylabel('Comparações')
plt.xlabel('Quantidade de Registros')
plt.grid(True)
plt.savefig('comparacoes_algoritmos.png')
plt.show()

# Gráfico: Trocas x N
plt.figure(figsize=(10,6))
sns.lineplot(data=ord_df, x='N', y='Trocas', hue='Algoritmo', marker='o')
plt.title('Trocas por Algoritmo')
plt.ylabel('Trocas')
plt.xlabel('Quantidade de Registros')
plt.grid(True)
plt.savefig('trocas_algoritmos.png')
plt.show()

# Gráfico: Tempo de busca (melhor/médio/pior)
busca_df = df[df['Tipo'] == 'Busca'].copy()
plt.figure(figsize=(10,6))
sns.barplot(data=busca_df, x='Status', y='Tempo_ms', hue='Algoritmo')
plt.title('Tempo de Busca (melhor/médio/pior)')
plt.ylabel('Tempo (ms)')
plt.xlabel('Caso')
plt.grid(True)
plt.savefig('tempo_busca.png')
plt.show()