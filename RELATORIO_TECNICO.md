# Relatório Técnico — Gateway de Pagamentos em C++

## 1. Visão Geral do Projeto

O sistema desenvolvido simula o núcleo operacional (*core*) de um **Gateway de Pagamentos**, abrangendo desde o recebimento da intenção de pagamento no *checkout* até a liquidação financeira, emissão de relatórios ordenados, estornos (*chargebacks*) e trilha de auditoria.

A arquitetura foi projetada em **C++ puro** sem o uso de contêineres prontos da biblioteca padrão (`std::vector`, `std::list`, `std::stack` ou `std::queue`), garantindo controle explícito sobre ponteiros, alocação dinâmica na memória *Heap* e complexidade assintótica de cada operação.

---

## 2. Justificativa das Estruturas de Dados Escolhidas

Cada estrutura de dados foi selecionada para resolver um requisito específico do domínio financeiro:

* **Fila (`FilaLiquidacao` — Semântica FIFO):**
  * **Aplicação:** Gerenciamento dos pagamentos pendentes que chegam do *checkout* aguardando processamento pela adquirente.
  * **Justificativa:** Em sistemas financeiros, transações devem ser liquidadas na ordem cronológica exata em que foram submetidas (*First-In, First-Out*). O uso de ponteiros `frente` e `tras` garante inserção (*enqueue*) e remoção (*dequeue*) em tempo constante $O(1)$.

* **Pilha (`PilhaEstorno` — Semântica LIFO):**
  * **Aplicação:** Controle de estornos imediatos (*Chargebacks* / operação estilo *Undo*) sobre transações aprovadas.
  * **Justificativa:** Operações de reversão rápida atuam prioritariamente sobre a transação aprovada mais recentemente (*Last-In, First-Out*). A manipulação exclusiva pelo ponteiro `topo` permite empilhar (`push`) e desempilhar (`pop`) em $O(1)$.

* **Lista Encadeada Simples (`ListaAuditoria`):**
  * **Aplicação:** Registro contínuo da trilha de auditoria (*Audit Trail*) de todos os eventos do sistema (criação, aprovação, recusa e estorno).
  * **Justificativa:** O volume de eventos de log cresce de forma imprevisível durante a execução. A lista encadeada evita o desperdício de memória de vetores estáticos pré-alocados e elimina o custo de realocação de blocos contíguos, inserindo novos registros no início em $O(1)$.

* **Árvore Binária de Busca (`NoBST`):**
  * **Aplicação:** Indexação central das transações processadas pelo seu identificador numérico único (`id`).
  * **Justificativa:** Diferente da fila e da pilha (que são destrutivas na leitura), a BST mantém o histórico indexado. A estrutura permite buscas rápidas por ID e possibilita a geração imediata de um extrato financeiro ordenado através da **travessia recursiva in-ordem** (subárvore esquerda $\rightarrow$ raiz $\rightarrow$ subárvore direita), além de suportar o cálculo recursivo do volume líquido aprovado.

---

## 3. Algoritmos de Ordenação, Busca e Análise de Complexidade

Para o módulo de conciliação e auditoria de lotes financeiros, foram implementados algoritmos de ordenação e busca comparativa sobre vetores alocados dinamicamente:

### 3.1. Algoritmo de Ordenação: *Insertion Sort*
O **Insertion Sort** foi escolhido para ordenar as transações pelo campo `valor` antes da execução da busca binária. A escolha justifica-se por ser um algoritmo **estável** (preserva a ordem relativa de transações de mesmo valor), *in-place* (não exige memória extra proporcional à entrada) e altamente eficiente para lotes pequenos ou parcialmente ordenados.

| Cenário | Complexidade de Tempo | Explicação |
| :--- | :---: | :--- |
| **Melhor Caso** | $O(n)$ | O vetor já está ordenado por valor; o laço interno realiza apenas 1 comparação por elemento sem deslocamentos. |
| **Caso Médio** | $O(n^2)$ | Em média, cada elemento precisa ser comparado e deslocado por metade da sublista já ordenada. |
| **Pior Caso** | $O(n^2)$ | O vetor está em ordem estritamente decrescente, exigindo o número máximo de deslocamentos: $\frac{n(n-1)}{2}$. |
| **Espaço Auxiliar** | $O(1)$ | Utiliza apenas variáveis locais temporárias (`chave`, `i`, `j`) durante as trocas. |

### 3.2. Comparativo de Buscas (Sequencial vs. Binária)
O sistema demonstra empiricamente a diferença de desempenho ao localizar um valor específico em um lote de transações:
* **Busca Sequencial ($O(n)$):** Percorre o vetor não ordenado elemento por elemento. No pior caso (elemento no final ou inexistente), executa $n$ comparações.
* **Busca Binária ($O(\log_2 n)$):** Aplicada após o *Insertion Sort*, descarta metade do espaço de busca a cada iteração. Para um lote de $n$ elementos, realiza no máximo $\lfloor \log_2 n \rfloor + 1$ comparações, reduzindo drasticamente o custo operacional em consultas recorrentes.

---

## 4. Gerenciamento de Memória Dinâmica

Como o C++ não possui coletor de lixo automático (*Garbage Collector*), todo o ciclo de vida da memória *Heap* foi gerenciado manualmente para garantir **ausência total de vazamentos (*memory leaks*)** e evitar ponteiros pendentes (*dangling pointers*):

1. **Alocação Sob Demanda (`new`):** Cada nó inserido na lista de auditoria (`new NoAuditoria`), na pilha (`new NoPilha`), na fila (`new NoFila`), na árvore (`new NoBST`) e no vetor de testes (`new Transacao[N]`) é alocado dinamicamente apenas no momento exato da operação.
2. **Desalocação Individual e em Lote (`delete` / `delete[]`):**
   * Nas operações de consumo (`desenfileirarPagamento` e `desempilharEstorno`), o nó removido tem sua memória imediatamente liberada com `delete` após a cópia dos dados.
   * Ao encerrar o programa (`main`), são invocadas as rotinas destrutoras `liberarFila`, `liberarPilha`, `liberarLista` e `liberarBST`.
   * A destruição da Árvore Binária de Busca utiliza **travessia recursiva em pós-ordem** (libera esquerda, libera direita e, por último, libera a raiz), garantindo que nenhum endereço de subárvore seja perdido antes da desalocação.
3. **Saneamento de Ponteiros (`nullptr`):** Imediatamente após cada instrução `delete` ou `delete[]`, o ponteiro correspondente recebe `nullptr` (utilizando passagem por referência de ponteiro, como em `NoBST*& raiz`), prevenindo acessos inválidos ou dupla liberação (*double free*).