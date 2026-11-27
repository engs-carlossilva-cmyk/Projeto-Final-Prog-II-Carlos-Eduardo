# Gateway de Pagamentos — Core Engine em C++

Sistema de processamento financeiro via linha de comando (CLI) desenvolvido em **C++ puro** com gerenciamento manual de memória e implementação própria de estruturas de dados clássicas.

---

## 1. Tema Escolhido e Descrição do Sistema

* **Tema:** Gateway de Pagamentos e Processamento de Checkout.
* **Descrição:** O sistema simula o núcleo operacional de um gateway financeiro, desde o recebimento de intenções de pagamento (PIX e Cartão de Crédito) até a liquidação em fila, emissão de extratos ordenados, estornos (*chargebacks*), conciliação de lotes com comparação de desempenho de buscas e registro contínuo de auditoria.

Todo o projeto foi construído sem o uso de contêineres prontos da biblioteca padrão (`std::vector`, `std::list`, `std::stack`, `std::queue`), aplicando alocação dinâmica (`new`/`delete`) e manipulação explícita de ponteiros (`*` e `&`).

---

## 2. Diagrama das Estruturas de Dados Utilizadas

O fluxo abaixo ilustra como cada estrutura de dados atua no ciclo de vida de uma transação dentro do sistema:

```mermaid
flowchart TD
    Checkout([Entrada no Checkout]) --> Fila["<b>Fila FIFO (FilaLiquidacao)</b><br/>Liquidação por ordem de chegada<br/><i>Ponteiros: frente e tras</i>"]
    
    Fila -->|Processamento| Decisao{Aprovado?}
    
    Decisao -->|Sim| Pilha["<b>Pilha LIFO (PilhaEstorno)</b><br/>Histórico para Estorno / Chargeback<br/><i>Ponteiro: topo</i>"]
    Decisao -->|Sim ou Não| BST["<b>Árvore Binária de Busca (NoBST)</b><br/>Indexação por ID e Extrato In-Ordem<br/><i>Ponteiros: esquerda e direita</i>"]
    Decisao -->|Log de Evento| Lista["<b>Lista Encadeada (ListaAuditoria)</b><br/>Trilha contínua de auditoria<br/><i>Ponteiro: proximo</i>"]
    
    Pilha -->|Estorno LIFO| BST
    BST --> Lote["<b>Vetor Dinâmico (Transacao*)</b><br/>Ordenação Insertion Sort +<br/>Busca Sequencial vs. Binária"]
```

### Resumo Técnico dos Requisitos Implementados

| Requisito | Estrutura / Técnica | Arquivo |
| :--- | :--- | :--- |
| **R1 — Funções** | Modularização (< 30 linhas), passagem por valor, referência (`&`) e parâmetro *default* | Todos |
| **R2 & R4 — Ponteiros e Heap** | Alocação com `new`, desalocação com `delete`/`delete[]` e saneamento com `nullptr` | `estruturas.cpp` / `main.cpp` |
| **R3 — Recursividade** | Travessia in-ordem, soma financeira aprovada e liberação pós-ordem da BST | `algoritmos.cpp` / `estruturas.cpp` |
| **R5 — Lista Encadeada** | Trilha de auditoria dinâmica (`NoAuditoria`) | `estruturas.cpp` |
| **R6 — Pilha (LIFO)** | Estorno da transação aprovada mais recente (`PilhaEstorno`) | `estruturas.cpp` |
| **R7 — Fila (FIFO)** | Fila de liquidação de pagamentos pendentes (`FilaLiquidacao`) | `estruturas.cpp` |
| **R8 — Árvore Binária de Busca** | Índice de transações ordenado por ID (`NoBST`) | `estruturas.cpp` |
| **R9 — Ordenação** | *Insertion Sort* implementado do zero com análise assintótica comentada | `algoritmos.cpp` |
| **R10 — Buscas Comparativas** | Busca Sequencial vs. Busca Binária com contagem de operações | `algoritmos.cpp` / `main.cpp` |

---

## 3. Como Compilar e Executar

### Pré-requisitos
* Compilador **G++** com suporte ao padrão **C++17** ou superior.

### Compilação
```bash
g++ -std=c++17 -Wall -Wextra main.cpp estruturas.cpp algoritmos.cpp -o gateway
```

### Execução
```bash
./gateway
```

---

## 4. Documentação Complementar

A justificativa detalhada das escolhas arquiteturais, análise de complexidade do *Insertion Sort* e a estratégia de gerenciamento de memória estão documentadas no arquivo:
* 📄 [`RELATORIO_TECNICO.md`](./RELATORIO_TECNICO.md)

---

## 5. Integrante e Divisão de Responsabilidades

Projeto desenvolvido de forma individual (**squad de 1 integrante**):

* **Carlos Eduardo Gomes da Silva** — Responsável integral por todas as etapas do projeto:
  * Modelagem das estruturas de dados e contratos (`modelos.hpp`);
  * Implementação manual da Lista Encadeada, Pilha, Fila, BST e rotinas de liberação de memória (`estruturas.cpp`);
  * Desenvolvimento dos algoritmos recursivos, *Insertion Sort* e comparativo de buscas (`algoritmos.cpp`);
  * Integração do fluxo principal em CLI (`main.cpp`) e redação da documentação técnica (`README.md` e `RELATORIO_TECNICO.md`).