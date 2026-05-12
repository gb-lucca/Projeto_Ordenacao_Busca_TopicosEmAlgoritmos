# Makefile - Projeto de Ordenacao e Busca
# Uso:
#   make          compila o projeto
#   make run      executa com dados aleatorios/default
#   make csv      executa usando MICRODADOS_ENEM_2019.csv
#   make graficos gera os SVGs a partir de resultados.csv
#   make clean    remove arquivos gerados
#   make rebuild  limpa e compila novamente

CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pedantic -Iinclude
TARGET   := ordenacao.exe

SRC := main.cpp \
       source/dataset.cpp \
       source/metrics.cpp \
       source/search.cpp \
       source/sorting.cpp

OBJ := $(SRC:.cpp=.o)

.PHONY: all run csv graficos clean rebuild

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: $(TARGET)
	.\$(TARGET)

csv: $(TARGET)
	.\$(TARGET) MICRODADOS_ENEM_2019.csv

graficos:
	python graficos.py

clean:
	-del /Q $(subst /,\,$(OBJ)) $(TARGET) resultados.csv 2>nul

rebuild: clean all
