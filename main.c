#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "structs.h"

void limparEcra() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void menu() {
    printf("\nBAR DOS ALUNOS\n");
    printf("1 - Inserir aluno\n");
    printf("2 - Eliminar aluno\n");
    printf("3 - Listar alunos\n");
    printf("4 - Efetuar despesa\n");
    printf("5 - Carregar saldo\n");
    printf("0 - Sair\n");
    printf("Opção: ");
}

int main() {
    Aluno *head = NULL;
    carregarDados(&head, "Dados.txt");
    int opcao;

    do {
        menu();
        scanf("%d", &opcao);

        switch (opcao) {
            case 1: {
                int numero, ano;
                char nome[MAX_NOME], curso[MAX_CURSO];
                float saldo;

                numero = lerInteiro("Número", 1, 999999);

                if (alunoExiste(head, numero)) {
                    printf("Já existe um aluno com esse número.\n");
                    break;
                }

                lerNome("Nome", nome, MAX_NOME);

                Data nasc = lerDataValida("Data de nascimento");

                printf("Curso: ");
                scanf(" %[^\n]", curso);

                ano   = lerInteiro("Ano curricular", 1, 5);
                saldo = lerFloat("Saldo inicial", 0);

                Aluno *novo = criarAluno(numero, nome, nasc, curso, ano, saldo);
                if (novo) {
                    inserirAluno(&head, novo);
                    printf("Aluno inserido com sucesso.\n");
                }
                break;
            }
            case 2: {
                int numero = lerInteiro("Número do aluno a eliminar", 1, 999999);
                if (eliminarAluno(&head, numero))
                    printf("Aluno eliminado.\n");
                else
                    printf("Aluno não encontrado.\n");
                break;
            }
            case 3:
                listarAlunos(head);
                break;

            case 4: {
                int numero = lerInteiro("Número do aluno", 1, 999999);
                efetuarDespesa(head, numero);
                break;
            }
            case 5: {
                int numero = lerInteiro("Número do aluno", 1, 999999);
                carregarSaldo(head, numero);
                break;
            }
            case 0:
                printf("A sair...\n");
                break;

            default:
                printf("Opção inválida.\n");
        }

    } while (opcao != 0);

    guardarDados(head, "Dados.txt");
    libertarAlunos(&head);
    return 0;
}