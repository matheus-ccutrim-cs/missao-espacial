/*
 * Missao de Exploracao Espacial Autonoma (2026)
 * Global Solution - Data Structures and Algorithms
 * Sistema em C para gerenciamento de Rovers autonomos.
 *
 * Conceitos implementados:
 * - Structs
 * - Lista ligada dinamica
 * - Ponteiros e passagem por referencia
 * - Numeros pseudoaleatorios com rand() e time()
 * - Persistencia em arquivo com fopen/fprintf
 * - Fila FIFO para telemetria
 * - qsort + busca binaria
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_MSG 120
#define MAX_STATUS 30

typedef struct Rover {
    int id;
    float distanciaKm;
    int bateria;
    int desgaste;
    char status[MAX_STATUS];
    struct Rover *prox;
} Rover;

typedef struct Mensagem {
    int idRover;
    char texto[MAX_MSG];
    struct Mensagem *prox;
} Mensagem;

typedef struct Fila {
    Mensagem *inicio;
    Mensagem *fim;
} Fila;

Rover *criarRover(int id, float distanciaKm, int bateria, const char *status) {
    Rover *novo = (Rover *) malloc(sizeof(Rover));

    if (novo == NULL) {
        printf("Erro ao alocar memoria para rover.\n");
        exit(1);
    }

    novo->id = id;
    novo->distanciaKm = distanciaKm;
    novo->bateria = bateria;
    novo->desgaste = rand() % 101;
    strcpy(novo->status, status);
    novo->prox = NULL;

    return novo;
}

void inserirRover(Rover **lista, int id, float distanciaKm, int bateria, const char *status) {
    Rover *novo = criarRover(id, distanciaKm, bateria, status);
    novo->prox = *lista;
    *lista = novo;
    printf("Rover %d cadastrado com sucesso.\n", id);
}

int removerRover(Rover **lista, int id) {
    Rover *atual = *lista;
    Rover *anterior = NULL;

    while (atual != NULL && atual->id != id) {
        anterior = atual;
        atual = atual->prox;
    }

    if (atual == NULL) {
        return 0;
    }

    if (anterior == NULL) {
        *lista = atual->prox;
    } else {
        anterior->prox = atual->prox;
    }

    free(atual);
    return 1;
}

void atualizarDesgaste(Rover *rover) {
    if (rover == NULL) return;

    int variacao = rand() % 21;
    rover->desgaste += variacao;

    if (rover->desgaste > 100) {
        rover->desgaste = 100;
    }

    if (rover->desgaste >= 80) {
        strcpy(rover->status, "CRITICO");
    } else if (rover->desgaste >= 50) {
        strcpy(rover->status, "ATENCAO");
    } else {
        strcpy(rover->status, "OPERACIONAL");
    }
}

void atualizarFrota(Rover *lista) {
    Rover *atual = lista;

    while (atual != NULL) {
        atualizarDesgaste(atual);
        atual = atual->prox;
    }
}

void listarRovers(Rover *lista) {
    Rover *atual = lista;

    printf("\n=== FROTA ATIVA ===\n");
    if (atual == NULL) {
        printf("Nenhum rover ativo.\n");
        return;
    }

    while (atual != NULL) {
        printf("ID: %d | Distancia: %.2f km | Bateria: %d%% | Desgaste: %d%% | Status: %s\n",
               atual->id, atual->distanciaKm, atual->bateria, atual->desgaste, atual->status);
        atual = atual->prox;
    }
}

void gerarRelatorio(Rover *lista, const char *nomeArquivo) {
    FILE *arquivo = fopen(nomeArquivo, "w");

    if (arquivo == NULL) {
        printf("Erro ao criar arquivo de telemetria.\n");
        return;
    }

    fprintf(arquivo, "RELATORIO DE TELEMETRIA - MISSAO DE EXPLORACAO ESPACIAL AUTONOMA 2026\n");
    fprintf(arquivo, "====================================================================\n\n");

    Rover *atual = lista;
    while (atual != NULL) {
        fprintf(arquivo, "Rover ID: %d\n", atual->id);
        fprintf(arquivo, "Distancia percorrida: %.2f km\n", atual->distanciaKm);
        fprintf(arquivo, "Bateria: %d%%\n", atual->bateria);
        fprintf(arquivo, "Desgaste: %d%%\n", atual->desgaste);
        fprintf(arquivo, "Status: %s\n", atual->status);
        fprintf(arquivo, "--------------------------------------------------------------------\n");
        atual = atual->prox;
    }

    fclose(arquivo);
    printf("Relatorio salvo em '%s'.\n", nomeArquivo);
}

void inicializarFila(Fila *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
}

void enfileirar(Fila *fila, int idRover, const char *texto) {
    Mensagem *nova = (Mensagem *) malloc(sizeof(Mensagem));

    if (nova == NULL) {
        printf("Erro ao alocar memoria para mensagem.\n");
        exit(1);
    }

    nova->idRover = idRover;
    strcpy(nova->texto, texto);
    nova->prox = NULL;

    if (fila->fim == NULL) {
        fila->inicio = nova;
        fila->fim = nova;
    } else {
        fila->fim->prox = nova;
        fila->fim = nova;
    }

    printf("Mensagem do Rover %d adicionada a fila.\n", idRover);
}

void transmitirMensagens(Fila *fila) {
    printf("\n=== TRANSMISSAO FIFO PARA A BASE ===\n");

    while (fila->inicio != NULL) {
        Mensagem *temp = fila->inicio;
        printf("Transmitindo Rover %d: %s\n", temp->idRover, temp->texto);

        fila->inicio = fila->inicio->prox;
        if (fila->inicio == NULL) {
            fila->fim = NULL;
        }

        free(temp);
    }
}

int contarRovers(Rover *lista) {
    int total = 0;
    Rover *atual = lista;

    while (atual != NULL) {
        total++;
        atual = atual->prox;
    }

    return total;
}

int compararPorId(const void *a, const void *b) {
    const Rover *r1 = (const Rover *) a;
    const Rover *r2 = (const Rover *) b;
    return r1->id - r2->id;
}

Rover *listaParaVetorOrdenado(Rover *lista, int *tamanho) {
    *tamanho = contarRovers(lista);

    if (*tamanho == 0) {
        return NULL;
    }

    Rover *vetor = (Rover *) malloc((*tamanho) * sizeof(Rover));

    if (vetor == NULL) {
        printf("Erro ao alocar memoria para vetor.\n");
        exit(1);
    }

    Rover *atual = lista;
    for (int i = 0; i < *tamanho; i++) {
        vetor[i] = *atual;
        vetor[i].prox = NULL;
        atual = atual->prox;
    }

    qsort(vetor, *tamanho, sizeof(Rover), compararPorId);
    return vetor;
}

int buscaBinaria(Rover vetor[], int tamanho, int idBuscado) {
    int inicio = 0;
    int fim = tamanho - 1;

    while (inicio <= fim) {
        int meio = inicio + (fim - inicio) / 2;

        if (vetor[meio].id == idBuscado) {
            return meio;
        }

        if (vetor[meio].id < idBuscado) {
            inicio = meio + 1;
        } else {
            fim = meio - 1;
        }
    }

    return -1;
}

void demonstrarOrdenacaoBusca(Rover *lista, int idEmergencia) {
    int tamanho;
    Rover *vetor = listaParaVetorOrdenado(lista, &tamanho);

    if (vetor == NULL) {
        printf("Nao ha rovers para buscar.\n");
        return;
    }

    printf("\n=== VETOR ORDENADO POR ID COM QSORT ===\n");
    for (int i = 0; i < tamanho; i++) {
        printf("Posicao %d -> ID %d | Status: %s\n", i, vetor[i].id, vetor[i].status);
    }

    int posicao = buscaBinaria(vetor, tamanho, idEmergencia);

    printf("\n=== BUSCA BINARIA DE EMERGENCIA ===\n");
    if (posicao != -1) {
        printf("Rover de emergencia localizado! ID: %d | Posicao no vetor: %d | Status: %s\n",
               vetor[posicao].id, posicao, vetor[posicao].status);
    } else {
        printf("Rover ID %d nao encontrado.\n", idEmergencia);
    }

    free(vetor);
}

void liberarLista(Rover **lista) {
    Rover *atual = *lista;

    while (atual != NULL) {
        Rover *temp = atual;
        atual = atual->prox;
        free(temp);
    }

    *lista = NULL;
}

int main() {
    srand((unsigned int) time(NULL));

    Rover *frota = NULL;
    Fila filaTelemetria;
    inicializarFila(&filaTelemetria);

    printf("MISSAO DE EXPLORACAO ESPACIAL AUTONOMA - 2026\n");
    printf("Sistema de gerenciamento de rovers iniciado.\n\n");

    inserirRover(&frota, 104, 12.7, 91, "OPERACIONAL");
    inserirRover(&frota, 87, 8.4, 76, "OPERACIONAL");
    inserirRover(&frota, 230, 20.5, 64, "OPERACIONAL");
    inserirRover(&frota, 15, 2.9, 88, "OPERACIONAL");

    listarRovers(frota);

    printf("\nAtualizando desgaste por ponteiros e valores pseudoaleatorios...\n");
    atualizarFrota(frota);
    listarRovers(frota);

    printf("\nRemovendo Rover 87 por perda de sinal...\n");
    if (removerRover(&frota, 87)) {
        printf("Rover 87 removido da lista dinamica.\n");
    } else {
        printf("Rover 87 nao encontrado.\n");
    }
    listarRovers(frota);

    gerarRelatorio(frota, "telemetria_rovers.txt");

    demonstrarOrdenacaoBusca(frota, 230);

    printf("\n=== REGISTRO DE MENSAGENS ===\n");
    enfileirar(&filaTelemetria, 104, "Coleta de amostras iniciada.");
    enfileirar(&filaTelemetria, 230, "Risco termico detectado no modulo de perfuracao.");
    enfileirar(&filaTelemetria, 15, "Rota ajustada para evitar cratera.");

    transmitirMensagens(&filaTelemetria);

    liberarLista(&frota);
    printf("\nSistema encerrado com memoria liberada.\n");

    return 0;
}