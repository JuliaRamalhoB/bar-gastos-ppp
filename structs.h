#ifndef STRUCTS_H
#define STRUCTS_H

#define MAX_NOME 100
#define MAX_DESC 100
#define MAX_CURSO 50

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct Despesa {
    float valor;
    char descricao[MAX_DESC];
    Data data;
    struct Despesa *prox;
} Despesa;

typedef struct Aluno {
    int numero;
    char nome[MAX_NOME];
    Data nascimento;
    char curso[MAX_CURSO];
    int ano;
    float saldo;
    Despesa *despesas;
    struct Aluno *prox;
} Aluno;

Aluno *criarAluno(int numero, char *nome, Data nasc, char *curso, int ano, float saldo);
void   inserirAluno(Aluno **head, Aluno *novo);
int    eliminarAluno(Aluno **head, int numero);
Aluno *procurarAluno(Aluno *head, int numero);
void   listarAlunos(Aluno *head);
void   libertarAlunos(Aluno **head);

Despesa *criarDespesa(float valor, char *descricao, Data data);
void     inserirDespesa(Aluno *aluno, Despesa *nova);
void     efetuarDespesa(Aluno *head, int numero);
void     carregarSaldo(Aluno *head, int numero);

Data lerData(const char *msg);
void imprimirData(Data d);


void guardarDados(Aluno *head, char *nomeFicheiro);
void carregarDados(Aluno **head, char *nomeFicheiro);

int  lerInteiro(const char *msg, int min, int max);
float lerFloat(const char *msg, float min);
Data lerDataValida(const char *msg);
int  alunoExiste(Aluno *head, int numero);

void lerNome(const char *msg, char *dest, int max);

#endif