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