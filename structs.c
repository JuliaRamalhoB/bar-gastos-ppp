#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "structs.h"

void imprimirData(Data d) {
    printf("%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

Data lerData(const char *msg) {
    Data d;
    printf("%s (dd mm aaaa): ", msg);
    scanf("%d %d %d", &d.dia, &d.mes, &d.ano);
    return d;
}

/* Converte a primeira letra de cada palavra para maiúscula */
void capitalizarNome(char *nome) {
    int novo_inicio = 1;
    for (int i = 0; nome[i] != '\0'; i++) {
        if (nome[i] == ' ') {
            novo_inicio = 1;
        } else if (novo_inicio) {
            nome[i] = toupper((unsigned char)nome[i]);
            novo_inicio = 0;
        } else {
            nome[i] = tolower((unsigned char)nome[i]);
        }
    }
}

/* Lê nome: só letras e espaços, capitaliza automaticamente */
void lerNome(const char *msg, char *dest, int max) {
    char tmp[MAX_NOME];
    while (1) {
        printf("%s: ", msg);
        scanf(" %[^\n]", tmp);

        /* verifica se tem apenas letras e espaços */
        int valido = 1;
        for (int i = 0; tmp[i] != '\0'; i++) {
            if (!isalpha((unsigned char)tmp[i]) && tmp[i] != ' ') {
                valido = 0;
                break;
            }
        }

        if (!valido) {
            printf("Nome inválido. Usa apenas letras.\n");
            continue;
        }

        /* copia e capitaliza */
        strncpy(dest, tmp, max - 1);
        dest[max - 1] = '\0';
        capitalizarNome(dest);
        return;
    }
}

/* strcmp ignorando maiúsculas/minúsculas */
int strcmpCI(const char *a, const char *b) {
    while (*a && *b) {
        int diff = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diff != 0) return diff;
        a++; b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

Aluno *criarAluno(int numero, char *nome, Data nasc, char *curso, int ano, float saldo) {
    Aluno *novo = (Aluno *)malloc(sizeof(Aluno));
    if (novo == NULL) {
        printf("Erro: sem memória.\n");
        return NULL;
    }
    novo->numero     = numero;
    strcpy(novo->nome, nome);
    novo->nascimento = nasc;
    strcpy(novo->curso, curso);
    novo->ano        = ano;
    novo->saldo      = saldo;
    novo->despesas   = NULL;
    novo->prox       = NULL;
    return novo;
}

void inserirAluno(Aluno **head, Aluno *novo) {
    novo->prox = *head;
    *head = novo;
}

int eliminarAluno(Aluno **head, int numero) {
    Aluno *atual    = *head;
    Aluno *anterior = NULL;

    while (atual != NULL && atual->numero != numero) {
        anterior = atual;
        atual    = atual->prox;
    }

    if (atual == NULL) return 0;

    if (anterior == NULL)
        *head = atual->prox;
    else
        anterior->prox = atual->prox;

    Despesa *d = atual->despesas;
    while (d != NULL) {
        Despesa *tmp = d->prox;
        free(d);
        d = tmp;
    }

    free(atual);
    return 1;
}

Aluno *procurarAluno(Aluno *head, int numero) {
    Aluno *atual = head;
    while (atual != NULL) {
        if (atual->numero == numero)
            return atual;
        atual = atual->prox;
    }
    return NULL;
}

void listarAlunos(Aluno *head) {
    if (head == NULL) {
        printf("Sem alunos cadastrados.\n");
        return;
    }

    int n = 0;
    Aluno *tmp = head;
    while (tmp != NULL) { n++; tmp = tmp->prox; }

    Aluno **arr = (Aluno **)malloc(n * sizeof(Aluno *));
    if (arr == NULL) { printf("Erro de memória.\n"); return; }

    tmp = head;
    for (int i = 0; i < n; i++) { arr[i] = tmp; tmp = tmp->prox; }

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (strcmpCI(arr[j]->nome, arr[j+1]->nome) > 0) {
                Aluno *swap = arr[j];
                arr[j]      = arr[j+1];
                arr[j+1]    = swap;
            }

    printf("\n%-6s %-25s %-15s %-5s %-10s  Despesas\n",
           "Nº", "Nome", "Curso", "Ano", "Saldo");
    printf("──────────────────────────────────────────────────────────────────\n");

    for (int i = 0; i < n; i++) {
        printf("%-6d %-25s %-15s %-5d %8.2f€   ",
               arr[i]->numero, arr[i]->nome,
               arr[i]->curso, arr[i]->ano, arr[i]->saldo);

        if (arr[i]->despesas == NULL) {
            printf("nenhuma\n");
        } else {
            Despesa *d = arr[i]->despesas;
            int primeiro = 1;
            while (d != NULL) {
                if (!primeiro)
                    printf("%-6s %-25s %-15s %-5s %-10s   ",
                           "", "", "", "", "");
                printf("%-20s %6.2f€  ", d->descricao, d->valor);
                imprimirData(d->data);
                printf("\n");
                primeiro = 0;
                d = d->prox;
            }
        }
    }

    free(arr);
}

void libertarAlunos(Aluno **head) {
    while (*head != NULL) {
        Aluno *tmp = (*head)->prox;
        eliminarAluno(head, (*head)->numero);
        *head = tmp;
    }
}

Despesa *criarDespesa(float valor, char *descricao, Data data) {
    Despesa *nova = (Despesa *)malloc(sizeof(Despesa));
    if (nova == NULL) { printf("Erro: sem memória.\n"); return NULL; }
    nova->valor = valor;
    strcpy(nova->descricao, descricao);
    nova->data  = data;
    nova->prox  = NULL;
    return nova;
}

void inserirDespesa(Aluno *aluno, Despesa *nova) {
    nova->prox      = aluno->despesas;
    aluno->despesas = nova;
}

void efetuarDespesa(Aluno *head, int numero) {
    Aluno *a = procurarAluno(head, numero);
    if (a == NULL) { printf("Aluno não encontrado.\n"); return; }

    float valor;
    char desc[MAX_DESC];
    printf("Valor da despesa (usar 0.00): ");
    scanf("%f", &valor);
    if (valor <= 0)       { printf("Valor inválido.\n"); return; }
    if (valor > a->saldo) { printf("Saldo insuficiente.\n"); return; }

    printf("Descrição: ");
    scanf(" %[^\n]", desc);
    Data d = lerDataValida("Data");

    Despesa *nova = criarDespesa(valor, desc, d);
    if (nova == NULL) return;

    inserirDespesa(a, nova);
    a->saldo -= valor;
    printf("Despesa registada. Saldo atual: %.2f€\n", a->saldo);
}

void carregarSaldo(Aluno *head, int numero) {
    Aluno *a = procurarAluno(head, numero);
    if (a == NULL) { printf("Aluno não encontrado.\n"); return; }

    float valor;
    printf("Valor a carregar: ");
    scanf("%f", &valor);
    if (valor <= 0) { printf("Valor inválido.\n"); return; }

    a->saldo += valor;
    printf("Saldo atualizado: %.2f€\n", a->saldo);
}

void guardarDados(Aluno *head, char *nomeFicheiro) {
    FILE *f = fopen(nomeFicheiro, "w");
    if (f == NULL) {
        printf("Erro ao abrir ficheiro para guardar.\n");
        return;
    }

    Aluno *a = head;
    while (a != NULL) {
        fprintf(f, "ALUNO\n");
        fprintf(f, "%d;%s;%d;%d;%d;%s;%d;%.2f\n",
                a->numero, a->nome,
                a->nascimento.dia, a->nascimento.mes, a->nascimento.ano,
                a->curso, a->ano, a->saldo);

        Despesa *d = a->despesas;
        while (d != NULL) {
            fprintf(f, "DESPESA\n");
            fprintf(f, "%.2f;%s;%d;%d;%d\n",
                    d->valor, d->descricao,
                    d->data.dia, d->data.mes, d->data.ano);
            d = d->prox;
        }
        a = a->prox;
    }

    fclose(f);
    printf("Dados guardados com sucesso.\n");
}

void carregarDados(Aluno **head, char *nomeFicheiro) {
    FILE *f = fopen(nomeFicheiro, "r");
    if (f == NULL) return;

    char linha[256];
    Aluno *atual = NULL;

    while (fgets(linha, sizeof(linha), f)) {
        linha[strcspn(linha, "\n")] = 0;

        if (strcmp(linha, "ALUNO") == 0) {
            if (!fgets(linha, sizeof(linha), f)) break;
            linha[strcspn(linha, "\n")] = 0;

            int numero, dia, mes, ano_nasc, ano;
            float saldo;
            char nome[MAX_NOME], curso[MAX_CURSO];

            sscanf(linha, "%d;%99[^;];%d;%d;%d;%49[^;];%d;%f",
                   &numero, nome, &dia, &mes, &ano_nasc, curso, &ano, &saldo);

            Data nasc = {dia, mes, ano_nasc};
            Aluno *novo = criarAluno(numero, nome, nasc, curso, ano, saldo);
            if (novo) {
                inserirAluno(head, novo);
                atual = novo;
            }

        } else if (strcmp(linha, "DESPESA") == 0 && atual != NULL) {
            if (!fgets(linha, sizeof(linha), f)) break;
            linha[strcspn(linha, "\n")] = 0;

            float valor;
            char desc[MAX_DESC];
            int dia, mes, ano;

            sscanf(linha, "%f;%99[^;];%d;%d;%d",
                   &valor, desc, &dia, &mes, &ano);

            Data data = {dia, mes, ano};
            Despesa *nova = criarDespesa(valor, desc, data);
            if (nova) inserirDespesa(atual, nova);
        }
    }

    fclose(f);
}

int lerInteiro(const char *msg, int min, int max) {
    int valor;
    char lixo[100];
    while (1) {
        printf("%s (%d-%d): ", msg, min, max);
        if (scanf("%d", &valor) == 1) {
            int c = getchar();
            if (c == '\n' || c == EOF) {
                if (valor >= min && valor <= max)
                    return valor;
            } else {
                scanf("%99[^\n]", lixo);
            }
        } else {
            scanf("%99[^\n]", lixo);
        }
        printf("Valor inválido. Tenta de novo.\n");
    }
}

float lerFloat(const char *msg, float min) {
    float valor;
    char lixo[100];
    while (1) {
        printf("%s (minimo %.2f): ", msg, min);
        if (scanf("%f", &valor) == 1 && valor >= min) {
            return valor;
        }
        scanf("%99s", lixo);
        printf("Valor inválido. Tenta de novo.\n");
    }
}

Data lerDataValida(const char *msg) {
    Data d;
    int valida = 0;
    int dias_mes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    while (!valida) {
        printf("%s (dd mm aaaa): ", msg);
        if (scanf("%d %d %d", &d.dia, &d.mes, &d.ano) != 3) {
            char lixo[100];
            scanf("%99s", lixo);
            printf("Formato inválido. Usa espaços: dd mm aaaa\n");
            continue;
        }

        if (d.ano % 4 == 0 && (d.ano % 100 != 0 || d.ano % 400 == 0))
            dias_mes[2] = 29;
        else
            dias_mes[2] = 28;

        if (d.mes < 1 || d.mes > 12)
            printf("Mês inválido.\n");
        else if (d.dia < 1 || d.dia > dias_mes[d.mes])
            printf("Dia inválido.\n");
        else if (d.ano < 1900 || d.ano > 2100)
            printf("Ano inválido.\n");
        else
            valida = 1;
    }
    return d;
}

int alunoExiste(Aluno *head, int numero) {
    return procurarAluno(head, numero) != NULL;
}