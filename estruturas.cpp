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

/*
 * Objetivo: Inicializa os ponteiros frente e trás da fila FIFO como nullptr.
 * Parâmetros: fila (referência para FilaLiquidacao).
 * Retorno: void.
 */
void inicializarFila(FilaLiquidacao& fila) {
    fila.frente = nullptr;
    fila.tras = nullptr;
}

/*
 * Objetivo: Enfileira (enqueue) um pagamento pendente no fim da fila FIFO.
 * Parâmetros: fila (referência), tx (transação a ser aguardada).
 * Retorno: void.
 */
void enfileirarPagamento(FilaLiquidacao& fila, Transacao tx) {
    NoFila* novo = new NoFila{tx, nullptr};
    if (fila.tras == nullptr) {
        fila.frente = novo;
        fila.tras = novo;
        return;
    }
    fila.tras->proximo = novo;
    fila.tras = novo;
}

/*
 * Objetivo: Remove (dequeue) o pagamento mais antigo da frente da fila.
 * Parâmetros: fila (referência), atendida (referência de saída).
 * Retorno: true se desenfileirou com sucesso, false se a fila estava vazia.
 */
bool desenfileirarPagamento(FilaLiquidacao& fila, Transacao& atendida) {
    if (fila.frente == nullptr) return false;
    NoFila* temp = fila.frente;
    atendida = temp->dado;
    fila.frente = fila.frente->proximo;
    if (fila.frente == nullptr) fila.tras = nullptr;
    delete temp;
    temp = nullptr;
    return true;
}

/*
 * Objetivo: Libera todos os nós restantes na fila de liquidação.
 * Parâmetros: fila (referência para FilaLiquidacao).
 * Retorno: void.
 */
void liberarFila(FilaLiquidacao& fila) {
    Transacao descarte;
    while (desenfileirarPagamento(fila, descarte)) {}
}

/*
 * Objetivo: Insere recursivamente uma transação na Árvore Binária de Busca pelo ID.
 * Parâmetros: raiz (ponteiro para o nó atual), tx (transação a inserir).
 * Retorno: Ponteiro atualizado para a raiz da subárvore.
 */
NoBST* inserirBST(NoBST* raiz, Transacao tx) {
    if (raiz == nullptr) {
        return new NoBST{tx, nullptr, nullptr};
    }
    if (tx.id < raiz->dado.id) {
        raiz->esquerda = inserirBST(raiz->esquerda, tx);
    } else if (tx.id > raiz->dado.id) {
        raiz->direita = inserirBST(raiz->direita, tx);
    } else {
        raiz->dado = tx; // Atualiza status caso ID já exista
    }
    return raiz;
}

/*
 * Objetivo: Busca recursivamente uma transação na BST através do seu ID.
 * Parâmetros: raiz (ponteiro para o nó atual), id (identificador buscado).
 * Retorno: Ponteiro para o nó encontrado ou nullptr se inexistente.
 */
NoBST* buscarBST(NoBST* raiz, int id) {
    if (raiz == nullptr || raiz->dado.id == id) return raiz;
    if (id < raiz->dado.id) return buscarBST(raiz->esquerda, id);
    return buscarBST(raiz->direita, id);
}

/*
 * Objetivo: Libera recursivamente todos os nós da BST em pós-ordem.
 * Parâmetros: raiz (referência para ponteiro NoBST).
 * Retorno: void.
 */
void liberarBST(NoBST*& raiz) {
    if (raiz == nullptr) return;
    liberarBST(raiz->esquerda);
    liberarBST(raiz->direita);
    delete raiz;
    raiz = nullptr;
}