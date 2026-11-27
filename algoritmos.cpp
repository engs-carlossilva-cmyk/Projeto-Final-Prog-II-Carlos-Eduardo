#include "modelos.hpp"
#include <iostream>

/*
 * Objetivo: Percorre a BST em-ordem (esquerda, raiz, direita) exibindo IDs ordenados.
 * Parâmetros: raiz (ponteiro para o nó atual da árvore).
 * Retorno: void.
 */
void travessiaInOrdem(NoBST* raiz) {
    if (raiz == nullptr) return;
    travessiaInOrdem(raiz->esquerda);
    std::cout << "ID: " << raiz->dado.id << " | R$ " << raiz->dado.valor
              << " | " << raiz->dado.metodo << " | Status: " << raiz->dado.status << "\n";
    travessiaInOrdem(raiz->direita);
}

/*
 * Objetivo: Soma recursivamente o valor financeiro de todas as transações aprovadas.
 * Parâmetros: raiz (ponteiro para o nó atual da BST).
 * Retorno: Soma total (double) das transações com status APROVADO.
 */
double somarAprovadosRecursivo(NoBST* raiz) {
    if (raiz == nullptr) return 0.0;
    double atual = (raiz->dado.status == "APROVADO") ? raiz->dado.valor : 0.0;
    return atual + somarAprovadosRecursivo(raiz->esquerda) + somarAprovadosRecursivo(raiz->direita);
}

/*
 * Objetivo: Ordena um vetor dinâmico de transações por valor usando Insertion Sort.
 * Complexidade: Melhor caso O(n), Caso médio e pior caso O(n²). Espaço auxiliar O(1).
 * Parâmetros: vetor (ponteiro para array), tamanho (quantidade de elementos).
 * Retorno: void.
 */
void insertionSortPorValor(Transacao* vetor, int tamanho) {
    for (int i = 1; i < tamanho; i++) {
        Transacao chave = vetor[i];
        int j = i - 1;
        // Desloca elementos maiores que a chave uma posição à frente
        while (j >= 0 && vetor[j].valor > chave.valor) {
            vetor[j + 1] = vetor[j];
            j--;
        }
        vetor[j + 1] = chave;
    }
}

/*
 * Objetivo: Realiza busca sequencial por valor contando o número de comparações.
 * Parâmetros: vetor (ponteiro), tamanho (int), alvo (valor), operacoes (referência).
 * Retorno: Índice encontrado ou -1 se não existir.
 */
int buscaSequencialValor(const Transacao* vetor, int tamanho, double alvo, int& operacoes) {
    operacoes = 0;
    for (int i = 0; i < tamanho; i++) {
        operacoes++;
        if (vetor[i].valor == alvo) return i;
    }
    return -1;
}

/*
 * Objetivo: Realiza busca binária por valor em vetor previamente ordenado.
 * Parâmetros: vetor (ponteiro ordenado), tamanho (int), alvo (valor), operacoes (ref).
 * Retorno: Índice encontrado ou -1 se não existir.
 */
int buscaBinariaValor(const Transacao* vetor, int tamanho, double alvo, int& operacoes) {
    operacoes = 0;
    int inicio = 0, fim = tamanho - 1;
    while (inicio <= fim) {
        operacoes++;
        int meio = inicio + (fim - inicio) / 2;
        if (vetor[meio].valor == alvo) return meio;
        if (vetor[meio].valor < alvo) inicio = meio + 1;
        else fim = meio - 1;
    }
    return -1;
}