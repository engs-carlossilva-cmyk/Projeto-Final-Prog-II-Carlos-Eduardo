#include "modelos.hpp"
#include <iostream>

/*
 * Objetivo: Inicializa os ponteiros da lista encadeada de auditoria como nulos.
 * Parâmetros: lista (referência para ListaAuditoria).
 * Retorno: void.
 */
void inicializarLista(ListaAuditoria& lista) {
    lista.inicio = nullptr;
}

/*
 * Objetivo: Insere um novo evento de auditoria no início da lista encadeada.
 * Parâmetros: lista (referência), evento (descrição), origem (parâmetro default).
 * Retorno: void.
 */
void registrarAuditoria(ListaAuditoria& lista, const std::string& evento, const std::string& origem) {
    NoAuditoria* novo = new NoAuditoria;
    novo->evento = "[" + origem + "] " + evento;
    novo->proximo = lista.inicio;
    lista.inicio = novo;
}

/*
 * Objetivo: Percorre e imprime todos os logs armazenados na lista encadeada.
 * Parâmetros: lista (referência constante para ListaAuditoria).
 * Retorno: void.
 */
void exibirAuditoria(const ListaAuditoria& lista) {
    NoAuditoria* atual = lista.inicio;
    std::cout << "\n--- TRILHA DE AUDITORIA (LISTA ENCADEADA) ---\n";
    while (atual != nullptr) {
        std::cout << " -> " << atual->evento << "\n";
        atual = atual->proximo;
    }
}

/*
 * Objetivo: Libera toda a memória alocada dinamicamente na lista de auditoria.
 * Parâmetros: lista (referência para ListaAuditoria).
 * Retorno: void.
 */
void liberarLista(ListaAuditoria& lista) {
    while (lista.inicio != nullptr) {
        NoAuditoria* temp = lista.inicio;
        lista.inicio = lista.inicio->proximo;
        delete temp;
        temp = nullptr;
    }
}