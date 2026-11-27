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

/*
 * Objetivo: Inicializa o ponteiro de topo da pilha de estornos como nullptr.
 * Parâmetros: pilha (referência para PilhaEstorno).
 * Retorno: void.
 */
void inicializarPilha(PilhaEstorno& pilha) {
    pilha.topo = nullptr;
}

/*
 * Objetivo: Empilha (push) uma transação aprovada para permitir estorno LIFO.
 * Parâmetros: pilha (referência), tx (cópia da transação).
 * Retorno: void.
 */
void empilharEstorno(PilhaEstorno& pilha, Transacao tx) {
    NoPilha* novo = new NoPilha;
    novo->dado = tx;
    novo->abaixo = pilha.topo;
    pilha.topo = novo;
}

/*
 * Objetivo: Desempilha (pop) a transação mais recente para realizar estorno.
 * Parâmetros: pilha (referência), removida (referência para receber os dados).
 * Retorno: true se havia item para estornar, false caso a pilha esteja vazia.
 */
bool desempilharEstorno(PilhaEstorno& pilha, Transacao& removida) {
    if (pilha.topo == nullptr) return false;
    NoPilha* temp = pilha.topo;
    removida = temp->dado;
    pilha.topo = temp->abaixo;
    delete temp;
    temp = nullptr;
    return true;
}

/*
 * Objetivo: Esvazia a pilha liberando todos os nós alocados com new.
 * Parâmetros: pilha (referência para PilhaEstorno).
 * Retorno: void.
 */
void liberarPilha(PilhaEstorno& pilha) {
    Transacao descarte;
    while (desempilharEstorno(pilha, descarte)) {}
}