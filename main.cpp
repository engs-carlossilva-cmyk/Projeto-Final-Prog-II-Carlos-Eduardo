#include "modelos.hpp"
#include <iostream>

/*
 * Objetivo: Processa o próximo pagamento da fila FIFO e atualiza BST, Pilha e Auditoria.
 * Parâmetros: fila, pilha, raizBST, lista (todas passadas por referência).
 * Retorno: void.
 */
void liquidarProximo(FilaLiquidacao& fila, PilhaEstorno& pilha, NoBST*& raizBST, ListaAuditoria& lista) {
    Transacao tx;
    if (!desenfileirarPagamento(fila, tx)) {
        std::cout << "Fila de liquidação vazia.\n";
        return;
    }
    // Regra de negócio: valores terminados em centavos .99 são recusados
    bool recusado = (static_cast<int>(tx.valor * 100) % 100 == 99);
    tx.status = recusado ? "RECUSADO" : "APROVADO";
    raizBST = inserirBST(raizBST, tx);

    if (!recusado) empilharEstorno(pilha, tx);
    registrarAuditoria(lista, "TX #" + std::to_string(tx.id) + " -> " + tx.status, "LIQUIDADOR");
    std::cout << "Processado ID " << tx.id << ": " << tx.status << "\n";
}

/*
 * Objetivo: Estorna a última transação aprovada usando a pilha LIFO.
 * Parâmetros: pilha, raizBST, lista (passadas por referência).
 * Retorno: void.
 */
void executarChargeback(PilhaEstorno& pilha, NoBST*& raizBST, ListaAuditoria& lista) {
    Transacao ultima;
    if (!desempilharEstorno(pilha, ultima)) {
        std::cout << "Nenhuma transação aprovada disponível para estorno.\n";
        return;
    }
    ultima.status = "ESTORNADO";
    raizBST = inserirBST(raizBST, ultima);
    registrarAuditoria(lista, "Estorno LIFO na TX #" + std::to_string(ultima.id), "CHARGEBACK");
    std::cout << "Estorno realizado com sucesso na TX #" << ultima.id << "\n";
}

/*
 * Objetivo: Demonstra R9 e R10 ordenando vetor dinâmico e comparando operações de busca.
 * Parâmetros: alvo (valor financeiro a ser localizado no lote).
 * Retorno: void.
 */
void demonstrarComparativoBuscas(double alvo) {
    const int N = 6;
    Transacao* lote = new Transacao[N]{
        {105, 450.00, "PIX", "APROVADO"},   {101, 120.50, "CARTAO", "APROVADO"},
        {108, 890.00, "PIX", "APROVADO"},   {103, 55.00,  "PIX", "APROVADO"},
        {102, 310.00, "CARTAO", "APROVADO"},{109, 999.90, "PIX", "APROVADO"}
    };
    int opsSeq = 0, opsBin = 0;
    int idxSeq = buscaSequencialValor(lote, N, alvo, opsSeq);
    insertionSortPorValor(lote, N);
    int idxBin = buscaBinariaValor(lote, N, alvo, opsBin);

    std::cout << "\n--- COMPARATIVO DE BUSCA (Alvo: R$ " << alvo << ") ---\n";
    std::cout << "Sequencial: indice " << idxSeq << " | Operacoes: " << opsSeq << "\n";
    std::cout << "Binaria (pos-InsertionSort): indice " << idxBin << " | Operacoes: " << opsBin << "\n";
    delete[] lote;
    lote = nullptr;
}

/*
 * Objetivo: Ponto de entrada que orquestra o ciclo de vida do Gateway de Pagamentos.
 * Parâmetros: Nenhum.
 * Retorno: 0 em caso de execução bem-sucedida.
 */
int main() {
    ListaAuditoria auditoria;
    PilhaEstorno pilhaEstornos;
    FilaLiquidacao filaCheckout;
    NoBST* indiceTransacoes = nullptr;

    inicializarLista(auditoria);
    inicializarPilha(pilhaEstornos);
    inicializarFila(filaCheckout);

    // 1. Entrada de transações no checkout (Fila FIFO + BST)
    Transacao t1{102, 250.00, "PIX", "PENDENTE"};
    Transacao t2{101, 89.99,  "CARTAO", "PENDENTE"};
    Transacao t3{105, 600.00, "PIX", "PENDENTE"};

    enfileirarPagamento(filaCheckout, t1);
    enfileirarPagamento(filaCheckout, t2);
    enfileirarPagamento(filaCheckout, t3);
    registrarAuditoria(auditoria, "3 pagamentos enfileirados no checkout", "CHECKOUT");

    // 2. Liquidação FIFO
    liquidarProximo(filaCheckout, pilhaEstornos, indiceTransacoes, auditoria);
    liquidarProximo(filaCheckout, pilhaEstornos, indiceTransacoes, auditoria);
    liquidarProximo(filaCheckout, pilhaEstornos, indiceTransacoes, auditoria);

    // 3. Estorno LIFO da última aprovada (TX #105)
    executarChargeback(pilhaEstornos, indiceTransacoes, auditoria);

    // 4. Relatórios via BST In-Ordem e Recursividade
    std::cout << "\n--- EXTRATO ORDENADO POR ID (BST IN-ORDEM) ---\n";
    travessiaInOrdem(indiceTransacoes);
    std::cout << "Volume Liquido Aprovado (Recursivo): R$ "
              << somarAprovadosRecursivo(indiceTransacoes) << "\n";

    // 5. Comparativo Ordenação + Buscas (R9 e R10) e Auditoria (R5)
    demonstrarComparativoBuscas(999.90);
    exibirAuditoria(auditoria);

    // 6. Liberação rigorosa de toda memória dinâmica (Zero memory leaks)
    liberarFila(filaCheckout);
    liberarPilha(pilhaEstornos);
    liberarBST(indiceTransacoes);
    liberarLista(auditoria);

    return 0;
}