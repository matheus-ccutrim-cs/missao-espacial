# Missão de Exploração Espacial Autônoma — 2026

Sistema desenvolvido em **linguagem C** para simular o gerenciamento de uma frota de **rovers autônomos** durante uma missão de exploração espacial.

O projeto foi desenvolvido como parte da disciplina de **Data Structures and Algorithms**, aplicando conceitos fundamentais de estruturas de dados, algoritmos, gerenciamento de memória e persistência de informações.

---

## Sobre o projeto

Rovers utilizados em missões espaciais precisam operar em ambientes extremos, coletar informações, monitorar suas condições e manter comunicação com uma base de controle.

Este projeto simula parte desse cenário por meio de um sistema capaz de:

* cadastrar rovers dinamicamente;
* armazenar informações sobre cada rover;
* atualizar o desgaste dos equipamentos;
* alterar automaticamente o status operacional;
* remover rovers da frota;
* gerar relatórios de telemetria;
* organizar mensagens utilizando uma fila FIFO;
* ordenar rovers por ID;
* localizar rapidamente um rover por meio de busca binária;
* liberar corretamente a memória utilizada pelo programa.

---

## Tecnologias utilizadas

* **C**
* Structs
* Ponteiros
* Alocação dinâmica de memória (`malloc` e `free`)
* Listas ligadas
* Filas FIFO
* Vetores
* `qsort`
* Busca binária
* Manipulação de arquivos (`fopen`, `fprintf` e `fclose`)
* Geração de números pseudoaleatórios (`rand` e `time`)

---

## Estruturas de dados

### Rover

Cada rover é representado por uma `struct` contendo:

```c
typedef struct Rover {
    int id;
    float distanciaKm;
    int bateria;
    int desgaste;
    char status[MAX_STATUS];
    struct Rover *prox;
} Rover;
```

Cada veículo possui:

* ID;
* distância percorrida;
* nível de bateria;
* percentual de desgaste;
* status operacional;
* ponteiro para o próximo rover.

Os rovers são armazenados utilizando uma **lista ligada dinâmica**, permitindo inserir e remover elementos durante a execução do programa.

### 📡 Mensagens de telemetria

As comunicações dos rovers são representadas por outra estrutura:

```c
typedef struct Mensagem {
    int idRover;
    char texto[MAX_MSG];
    struct Mensagem *prox;
} Mensagem;
```

As mensagens são armazenadas em uma **fila FIFO (First In, First Out)**.

Isso significa que a primeira mensagem registrada será também a primeira mensagem transmitida para a base.

---

## Funcionalidades

### Gerenciamento da frota

O sistema permite inserir novos rovers em uma lista ligada dinâmica e remover veículos utilizando seu ID.

A utilização de alocação dinâmica permite que a quantidade de rovers seja gerenciada durante a execução sem depender de um vetor de tamanho fixo.

### Simulação de desgaste

Cada rover recebe um percentual de desgaste gerado pseudoaleatoriamente.

Durante a atualização da frota, esse desgaste pode aumentar e o status operacional é atualizado automaticamente:

| Desgaste      | Status        |
| ------------- | ------------- |
| Menor que 50% | `OPERACIONAL` |
| 50% – 79%     | `ATENCAO`     |
| 80% – 100%    | `CRITICO`     |

### Fila de telemetria

As mensagens enviadas pelos rovers são armazenadas utilizando uma **fila FIFO**.

Exemplo:

```text
Rover 104 → Coleta de amostras iniciada.
Rover 230 → Risco térmico detectado no módulo de perfuração.
Rover 15 → Rota ajustada para evitar cratera.
```

A transmissão mantém exatamente a ordem em que as mensagens foram adicionadas.

### Ordenação e busca

Para realizar uma busca eficiente, os rovers da lista ligada são temporariamente transferidos para um vetor.

O vetor é então ordenado pelo ID utilizando:

```c
qsort()
```

Depois da ordenação, o programa utiliza uma **busca binária** para localizar um rover específico.

Na simulação principal, o sistema realiza uma busca de emergência pelo:

```text
Rover ID 230
```

### Persistência de dados

O programa gera automaticamente o arquivo:

```text
telemetria_rovers.txt
```

O relatório registra informações dos rovers ativos, incluindo:

```text
Rover ID
Distância percorrida
Bateria
Desgaste
Status
```

Dessa forma, os dados permanecem disponíveis mesmo depois que o programa é encerrado.

---

## Fluxo de execução

Durante a execução principal, o sistema:

1. Inicializa a geração de números pseudoaleatórios.
2. Cria a frota e a fila de telemetria.
3. Cadastra quatro rovers.
4. Exibe a frota ativa.
5. Atualiza o desgaste dos equipamentos.
6. Atualiza os status operacionais.
7. Remove o Rover `87` por perda de sinal.
8. Gera o relatório `telemetria_rovers.txt`.
9. Converte a lista em um vetor.
10. Ordena os rovers utilizando `qsort`.
11. Realiza uma busca binária pelo Rover `230`.
12. Registra mensagens na fila de telemetria.
13. Transmite as mensagens seguindo FIFO.
14. Libera a memória alocada dinamicamente.

---

## Como executar

### Pré-requisitos

É necessário possuir um compilador C, como o **GCC**.

Clone o repositório:

```bash
git clone <URL-DO-REPOSITORIO>
```

Entre na pasta:

```bash
cd <NOME-DO-REPOSITORIO>
```

Compile o programa:

```bash
gcc main.c -o rovers
```

Execute:

**Linux/macOS**

```bash
./rovers
```

**Windows**

```bash
rovers.exe
```

Também é possível executar o código utilizando compiladores C online, como o OnlineGDB.

---

## Estrutura do projeto

```text
 projeto
 ├── 📄 main.c
 ├── 📄 telemetria_rovers.txt
 ├── 📄 GS_dataStructures.pdf
 └── 📄 README.md
```

### `main.c`

Contém a implementação do sistema e todas as estruturas de dados e algoritmos utilizados.

### `telemetria_rovers.txt`

Arquivo de relatório gerado automaticamente durante a execução do programa.

### `GS_dataStructures.pdf`

Documentação acadêmica do projeto, contendo explicações sobre o funcionamento do código, estruturas de dados utilizadas e resultados obtidos.

---

## Conceitos aplicados

O projeto demonstra na prática conceitos importantes de **Estruturas de Dados e Algoritmos**, principalmente:

* gerenciamento dinâmico de memória;
* manipulação de ponteiros;
* listas ligadas;
* filas;
* algoritmos de ordenação;
* busca binária;
* persistência de dados;
* modularização por funções;
* manipulação de arquivos;
* gerenciamento de estruturas complexas.

---

## Contexto acadêmico

Projeto desenvolvido para a disciplina:

**Data Structures and Algorithms**

**Global Solution — 2º Semestre**
**Missão de Exploração Espacial Autônoma (2026)**

**Professor:** Daniel Gatti

---

## Autor

**Matheus Costa Cutrim**

RM: `568087`

---

## Objetivo acadêmico

O objetivo deste projeto é integrar teoria e prática por meio da implementação de estruturas de dados e algoritmos em C dentro de um cenário inspirado em missões espaciais.

A aplicação demonstra como diferentes estruturas podem ser combinadas para organizar dados, gerenciar memória, processar comunicações e realizar buscas de forma eficiente.
