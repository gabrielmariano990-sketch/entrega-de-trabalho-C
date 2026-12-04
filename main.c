    /*
 * BANQUINHA SHINY - Sistema de gerenciamento de cartas Pokemon
 * Projeto A1 - Opcao A
 *
 * Compilacao:
 *   gcc main.c -o projeto
 *
 * O programa utiliza:
 * - struct e vetor de structs;
 * - menu com switch dentro de um laco;
 * - cadastro, listagem, busca, edicao e remocao;
 * - Bubble Sort por nome e Quick Sort recursivo por preco;
 * - matriz categoria x faixa de preco com totais;
 * - ponteiros e passagem por referencia;
 * - persistencia em arquivo texto (cartas.txt).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Capacidade do estoque e nome do arquivo de dados */
#define MAX_CARTAS 100
#define ARQUIVO "cartas.txt"

/* Tamanho dos textos da struct */
#define TAM_CODIGO 20
#define TAM_NOME 50
#define TAM_COLECAO 50
#define TAM_CONDICAO 20

/* Categorias (linhas da matriz) */
#define NUM_CATEGORIAS 5

/* Faixas de preco (colunas da matriz) */
#define NUM_FAIXAS 3
#define LIMITE_BARATA 10.0
#define LIMITE_MEDIA 50.0

/* Cada carta possui dados de tipos diferentes */
typedef struct {
    char codigo[TAM_CODIGO];
    char nome[TAM_NOME];
    char colecao[TAM_COLECAO];
    int categoria;          /* 0 a 4 */
    int quantidade;
    float preco;
    char condicao[TAM_CONDICAO];
} Carta;

/* Vetor global de cartas e quantidade de cartas cadastradas */
Carta estoque[MAX_CARTAS];
int quantidadeCartas = 0;

/* Nome de cada categoria, na mesma ordem dos codigos 0 a 4 */
const char *nomesCategorias[NUM_CATEGORIAS] = {
    "Pokemon", "Energia", "Item", "Apoiador", "Estadio"
};

/* Prototipos das funcoes */
void limparBuffer(void);
void lerTexto(const char mensagem[], char destino[], int tamanho);
int lerInteiro(const char mensagem[], int minimo, int maximo);
float lerPreco(const char mensagem[]);
int buscarPosicao(const char codigo[]);
Carta *buscarCarta(const char termo[]);
void lerDadosCarta(Carta *carta);
void imprimirCabecalho(void);
void imprimirCarta(Carta *carta);
void cadastrarCarta(void);
void listarCartas(void);
void buscarEExibirCarta(void);
void editarCarta(void);
void removerCarta(void);
void trocarCartas(Carta *a, Carta *b);
void bubbleSortNome(Carta vetor[], int tamanho);
int particionar(Carta vetor[], int inicio, int fim);
void quickSortPreco(Carta vetor[], int inicio, int fim);
void ordenarCartas(void);
int faixaDePreco(float preco);
float calcularValorEstoque(void);
void relatorioEstatistico(void);
void salvarDados(void);
void carregarDados(void);
void exibirMenu(void);

/* Descarta o que sobrou no teclado ate o fim da linha */
void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* apenas descarta */
    }
}

/* Le uma linha de texto que nao pode ficar vazia nem conter ';' */
void lerTexto(const char mensagem[], char destino[], int tamanho) {
    while (1) {
        printf("%s", mensagem);
        if (fgets(destino, tamanho, stdin) == NULL) {
            exit(1); /* fim da entrada */
        }

        /* Se o texto nao coube, descarta o resto da linha */
        if (strchr(destino, '\n') == NULL) {
            limparBuffer();
        }
        destino[strcspn(destino, "\n")] = '\0'; /* tira o Enter do final */

        if (strlen(destino) == 0) {
            printf("Erro: o campo nao pode ficar vazio.\n");
            continue;
        }
        if (strchr(destino, ';') != NULL) {
            printf("Erro: nao use o caractere ';'.\n");
            continue;
        }
        return;
    }
}

/* Le um numero inteiro entre minimo e maximo, repetindo ate ser valido */
int lerInteiro(const char mensagem[], int minimo, int maximo) {
    int valor;
    int lidos;

    while (1) {
        printf("%s", mensagem);
        lidos = scanf("%d", &valor);
        if (lidos == EOF) {
            exit(1); /* fim da entrada */
        }
        limparBuffer();

        if (lidos != 1) {
            printf("Erro: digite apenas numeros inteiros.\n");
        } else if (valor < minimo || valor > maximo) {
            printf("Erro: o valor deve estar entre %d e %d.\n", minimo, maximo);
        } else {
            return valor;
        }
    }
}

/* Le um preco maior que zero, repetindo ate ser valido */
float lerPreco(const char mensagem[]) {
    float valor;
    int lidos;

    while (1) {
        printf("%s", mensagem);
        lidos = scanf("%f", &valor);
        if (lidos == EOF) {
            exit(1); /* fim da entrada */
        }
        limparBuffer();

        if (lidos != 1) {
            printf("Erro: digite um numero (use ponto, ex.: 12.50).\n");
        } else if (valor <= 0) {
            printf("Erro: o preco deve ser maior que zero.\n");
        } else {
            return valor;
        }
    }
}

/* Retorna a posicao da carta com o codigo informado, ou -1 se nao existir */
int buscarPosicao(const char codigo[]) {
    int i;
    for (i = 0; i < quantidadeCartas; i++) {
        if (strcmp(estoque[i].codigo, codigo) == 0) {
            return i;
        }
    }
    return -1;
}

/* Retorna um ponteiro para a carta com o codigo ou nome informado, ou NULL */
Carta *buscarCarta(const char termo[]) {
    int i;
    for (i = 0; i < quantidadeCartas; i++) {
        if (strcmp(estoque[i].codigo, termo) == 0 || strcmp(estoque[i].nome, termo) == 0) {
            return &estoque[i];
        }
    }
    return NULL;
}

/* Le todos os campos da carta (menos o codigo) e grava no endereco recebido */
void lerDadosCarta(Carta *carta) {
    int i;

    lerTexto("Nome: ", carta->nome, TAM_NOME);
    lerTexto("Colecao: ", carta->colecao, TAM_COLECAO);

    printf("Categorias: ");
    for (i = 0; i < NUM_CATEGORIAS; i++) {
        printf("%d-%s  ", i, nomesCategorias[i]);
    }
    printf("\n");
    carta->categoria = lerInteiro("Categoria: ", 0, NUM_CATEGORIAS - 1);

    carta->quantidade = lerInteiro("Quantidade: ", 0, 9999);
    carta->preco = lerPreco("Preco (R$): ");
    lerTexto("Condicao (ex.: Mint, Usada): ", carta->condicao, TAM_CONDICAO);
}

/* Imprime o cabecalho da tabela de cartas */
void imprimirCabecalho(void) {
    printf("%-8s %-22s %-16s %-9s %5s %10s %-10s\n",
           "Codigo", "Nome", "Colecao", "Categoria", "Qtd", "Preco(R$)", "Condicao");
    printf("------------------------------------------------------------------------------------\n");
}

/* Imprime uma carta em uma linha, com as colunas alinhadas */
void imprimirCarta(Carta *carta) {
    printf("%-8.8s %-22.22s %-16.16s %-9s %5d %10.2f %-10s\n",
           carta->codigo, carta->nome, carta->colecao,
           nomesCategorias[carta->categoria], carta->quantidade,
           carta->preco, carta->condicao);
}

/* Cadastra uma nova carta, sem permitir codigo repetido */
void cadastrarCarta(void) {
    Carta nova;

    if (quantidadeCartas == MAX_CARTAS) {
        printf("Erro: estoque cheio.\n");
        return;
    }

    printf("\n=== CADASTRAR CARTA ===\n");
    lerTexto("Codigo: ", nova.codigo, TAM_CODIGO);
    if (buscarPosicao(nova.codigo) != -1) {
        printf("Erro: ja existe uma carta com o codigo %s.\n", nova.codigo);
        return;
    }
    lerDadosCarta(&nova);

    estoque[quantidadeCartas] = nova;
    quantidadeCartas++;
    printf("Carta cadastrada com sucesso!\n");
}

/* Lista todas as cartas cadastradas */
void listarCartas(void) {
    int i;

    printf("\n=== LISTA DE CARTAS ===\n");
    if (quantidadeCartas == 0) {
        printf("Nenhuma carta cadastrada.\n");
        return;
    }
    imprimirCabecalho();
    for (i = 0; i < quantidadeCartas; i++) {
        imprimirCarta(&estoque[i]);
    }
    printf("Total de cartas: %d\n", quantidadeCartas);
}

/* Pede um codigo ou nome e mostra a carta encontrada */
void buscarEExibirCarta(void) {
    char termo[TAM_NOME];
    Carta *carta;

    printf("\n=== BUSCAR CARTA ===\n");
    lerTexto("Codigo ou nome: ", termo, TAM_NOME);
    carta = buscarCarta(termo);

    if (carta == NULL) {
        printf("Carta nao encontrada.\n");
    } else {
        imprimirCabecalho();
        imprimirCarta(carta);
    }
}

/* Localiza uma carta e le novamente os seus dados */
void editarCarta(void) {
    char termo[TAM_NOME];
    Carta *carta;

    printf("\n=== EDITAR CARTA ===\n");
    lerTexto("Codigo ou nome: ", termo, TAM_NOME);
    carta = buscarCarta(termo);

    if (carta == NULL) {
        printf("Carta nao encontrada.\n");
        return;
    }
    imprimirCabecalho();
    imprimirCarta(carta);
    printf("Digite os novos dados:\n");
    lerDadosCarta(carta); /* altera a carta original pelo ponteiro */
    printf("Carta alterada com sucesso!\n");
}

/* Remove uma carta e puxa as seguintes uma posicao para tras */
void removerCarta(void) {
    char codigo[TAM_CODIGO];
    int posicao;
    int i;

    printf("\n=== REMOVER CARTA ===\n");
    lerTexto("Codigo: ", codigo, TAM_CODIGO);
    posicao = buscarPosicao(codigo);

    if (posicao == -1) {
        printf("Carta nao encontrada.\n");
        return;
    }
    for (i = posicao; i < quantidadeCartas - 1; i++) {
        estoque[i] = estoque[i + 1];
    }
    quantidadeCartas--;
    printf("Carta removida com sucesso!\n");
}

/* Troca duas cartas de lugar (passagem por referencia) */
void trocarCartas(Carta *a, Carta *b) {
    Carta aux = *a;
    *a = *b;
    *b = aux;
}

/* Bubble Sort: ordena as cartas por nome (ordem alfabetica) */
void bubbleSortNome(Carta vetor[], int tamanho) {
    int i, j;
    for (i = 0; i < tamanho - 1; i++) {
        for (j = 0; j < tamanho - 1 - i; j++) {
            if (strcmp(vetor[j].nome, vetor[j + 1].nome) > 0) {
                trocarCartas(&vetor[j], &vetor[j + 1]);
            }
        }
    }
}

/* Coloca o pivo (ultimo elemento) no lugar certo e retorna sua posicao */
int particionar(Carta vetor[], int inicio, int fim) {
    float pivo = vetor[fim].preco;
    int i = inicio - 1;
    int j;

    for (j = inicio; j < fim; j++) {
        if (vetor[j].preco <= pivo) {
            i++;
            trocarCartas(&vetor[i], &vetor[j]);
        }
    }
    trocarCartas(&vetor[i + 1], &vetor[fim]);
    return i + 1;
}

/* Quick Sort recursivo: ordena as cartas por preco (menor para maior) */
void quickSortPreco(Carta vetor[], int inicio, int fim) {
    int p;
    if (inicio < fim) {
        p = particionar(vetor, inicio, fim);
        quickSortPreco(vetor, inicio, p - 1);
        quickSortPreco(vetor, p + 1, fim);
    }
}

/* Ordena uma copia do estoque por nome ou por preco e mostra o resultado */
void ordenarCartas(void) {
    Carta copia[MAX_CARTAS];
    int opcao;
    int i;

    printf("\n=== ORDENAR ===\n");
    if (quantidadeCartas == 0) {
        printf("Nenhuma carta cadastrada.\n");
        return;
    }
    opcao = lerInteiro("1 - Por nome (Bubble Sort)\n2 - Por preco (Quick Sort)\nOpcao: ", 1, 2);

    /* Copia para nao mudar a ordem original do estoque */
    for (i = 0; i < quantidadeCartas; i++) {
        copia[i] = estoque[i];
    }

    if (opcao == 1) {
        bubbleSortNome(copia, quantidadeCartas);
    } else {
        quickSortPreco(copia, 0, quantidadeCartas - 1);
    }

    imprimirCabecalho();
    for (i = 0; i < quantidadeCartas; i++) {
        imprimirCarta(&copia[i]);
    }
}

/* Retorna a faixa do preco: 0 = barata, 1 = media, 2 = cara */
int faixaDePreco(float preco) {
    if (preco <= LIMITE_BARATA) {
        return 0;
    } else if (preco <= LIMITE_MEDIA) {
        return 1;
    } else {
        return 2;
    }
}

/* Retorna o valor total do estoque (preco x quantidade de cada carta) */
float calcularValorEstoque(void) {
    float total = 0;
    int i;
    for (i = 0; i < quantidadeCartas; i++) {
        total += estoque[i].preco * estoque[i].quantidade;
    }
    return total;
}

/* Monta e mostra a matriz categoria x faixa de preco, com totais */
void relatorioEstatistico(void) {
    int matriz[NUM_CATEGORIAS][NUM_FAIXAS] = {{0}};
    int totalColuna[NUM_FAIXAS] = {0};
    int totalLinha;
    int totalGeral = 0;
    int i, j;

    printf("\n=== RELATORIO ESTATISTICO ===\n");

    /* Conta quantas cartas existem em cada categoria e faixa */
    for (i = 0; i < quantidadeCartas; i++) {
        matriz[estoque[i].categoria][faixaDePreco(estoque[i].preco)]++;
    }

    printf("Faixas de preco: ate R$10 | R$10 a R$50 | acima de R$50\n");
    printf("%-10s %10s %10s %10s %7s\n", "Categoria", "Ate 10", "10 a 50", "Acima 50", "Total");
    for (i = 0; i < NUM_CATEGORIAS; i++) {
        totalLinha = 0;
        printf("%-10s", nomesCategorias[i]);
        for (j = 0; j < NUM_FAIXAS; j++) {
            printf(" %10d", matriz[i][j]);
            totalLinha += matriz[i][j];
            totalColuna[j] += matriz[i][j];
        }
        printf(" %7d\n", totalLinha);
        totalGeral += totalLinha;
    }

    printf("%-10s", "Total");
    for (j = 0; j < NUM_FAIXAS; j++) {
        printf(" %10d", totalColuna[j]);
    }
    printf(" %7d\n", totalGeral);

    printf("\nValor total do estoque: R$ %.2f\n", calcularValorEstoque());
}

/* Grava todas as cartas no arquivo, uma por linha, separadas por ';' */
void salvarDados(void) {
    FILE *arquivo;
    int i;

    arquivo = fopen(ARQUIVO, "w");
    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo para salvar.\n");
        return;
    }
    for (i = 0; i < quantidadeCartas; i++) {
        fprintf(arquivo, "%s;%s;%s;%d;%d;%.2f;%s\n",
                estoque[i].codigo, estoque[i].nome, estoque[i].colecao,
                estoque[i].categoria, estoque[i].quantidade,
                estoque[i].preco, estoque[i].condicao);
    }
    fclose(arquivo);
    printf("Dados salvos (%d cartas).\n", quantidadeCartas);
}

/* Le as cartas do arquivo; se ele nao existir, comeca com o estoque vazio */
void carregarDados(void) {
    FILE *arquivo;
    Carta *c;

    arquivo = fopen(ARQUIVO, "r");
    if (arquivo == NULL) {
        printf("Arquivo nao encontrado. Iniciando com estoque vazio.\n");
        return;
    }

    /* %49[^;] le ate 49 caracteres, parando no ';' */
    while (quantidadeCartas < MAX_CARTAS) {
        c = &estoque[quantidadeCartas];
        if (fscanf(arquivo, " %19[^;];%49[^;];%49[^;];%d;%d;%f;%19[^\n]",
                   c->codigo, c->nome, c->colecao, &c->categoria,
                   &c->quantidade, &c->preco, c->condicao) != 7) {
            break; /* fim do arquivo (ou linha invalida) */
        }
        if (c->categoria < 0 || c->categoria >= NUM_CATEGORIAS) {
            continue; /* categoria invalida: ignora a linha */
        }
        quantidadeCartas++;
    }
    fclose(arquivo);
    printf("%d cartas carregadas.\n", quantidadeCartas);
}

/* Mostra as opcoes do menu principal */
void exibirMenu(void) {
    printf("\n===== BANQUINHA SHINY =====\n");
    printf("1 - Cadastrar carta\n");
    printf("2 - Listar cartas\n");
    printf("3 - Buscar carta\n");
    printf("4 - Editar carta\n");
    printf("5 - Remover carta\n");
    printf("6 - Ordenar e listar\n");
    printf("7 - Relatorio estatistico\n");
    printf("8 - Salvar dados\n");
    printf("0 - Sair\n");
}

/* Funcao principal: carrega os dados, mostra o menu e salva ao sair */
int main(void) {
    int opcao;

    carregarDados();

    do {
        exibirMenu();
        opcao = lerInteiro("Opcao: ", 0, 8);

        switch (opcao) {
            case 1: cadastrarCarta(); break;
            case 2: listarCartas(); break;
            case 3: buscarEExibirCarta(); break;
            case 4: editarCarta(); break;
            case 5: removerCarta(); break;
            case 6: ordenarCartas(); break;
            case 7: relatorioEstatistico(); break;
            case 8: salvarDados(); break;
            case 0:
                salvarDados();
                printf("Ate logo!\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
