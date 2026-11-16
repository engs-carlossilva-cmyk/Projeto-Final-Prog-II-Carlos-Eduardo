#ifndef MODELOS_HPP
#define MODELOS_HPP

#include <string>

struct Transacao {
    int id;
    double valor;
    std::string metodo;
    std::string status;
};

// R5: Nó da Lista Encadeada (Trilha de Auditoria)
struct NoAuditoria {
    std::string evento;
    NoAuditoria* proximo;
};

struct ListaAuditoria {
    NoAuditoria* inicio;
};

// R6: Nó e estrutura da Pilha LIFO (Estornos / Chargebacks)
struct NoPilha {
    Transacao dado;
    NoPilha* abaixo;
};

struct PilhaEstorno {
    NoPilha* topo;
};

// R7: Nó e estrutura da Fila FIFO (Processamento de Checkout)
struct NoFila {
    Transacao dado;
    NoFila* proximo;
};

struct FilaLiquidacao {
    NoFila* frente;
    NoFila* tras;
};

// R8: Nó da Árvore Binária de Busca (Índice por ID)
struct NoBST {
    Transacao dado;
    NoBST* esquerda;
    NoBST* direita;
};

// Protótipos - Estruturas (estruturas.cpp)
void inicializarLista(ListaAuditoria& lista);
void registrarAuditoria(ListaAuditoria& lista, const std::string& evento, const std::string& origem = "SISTEMA");
void exibirAuditoria(const ListaAuditoria& lista);
void liberarLista(ListaAuditoria& lista);

void inicializarPilha(PilhaEstorno& pilha);
void empilharEstorno(PilhaEstorno& pilha, Transacao tx);
bool desempilharEstorno(PilhaEstorno& pilha, Transacao& removida);
void liberarPilha(PilhaEstorno& pilha);

void inicializarFila(FilaLiquidacao& fila);
void enfileirarPagamento(FilaLiquidacao& fila, Transacao tx);
bool desenfileirarPagamento(FilaLiquidacao& fila, Transacao& atendida);
void liberarFila(FilaLiquidacao& fila);

NoBST* inserirBST(NoBST* raiz, Transacao tx);
NoBST* buscarBST(NoBST* raiz, int id);
void liberarBST(NoBST*& raiz);

// Protótipos - Algoritmos (algoritmos.cpp)
void travessiaInOrdem(NoBST* raiz);
double somarAprovadosRecursivo(NoBST* raiz);
void insertionSortPorValor(Transacao* vetor, int tamanho);
int buscaSequencialValor(const Transacao* vetor, int tamanho, double alvo, int& operacoes);
int buscaBinariaValor(const Transacao* vetor, int tamanho, double alvo, int& operacoes);

#endif