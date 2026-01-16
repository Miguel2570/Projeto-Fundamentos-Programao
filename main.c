#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ESTUDANTES 100
#define MAX_FICHAS 10
#define MAX_EXERCICIOS 10
#define MAX_SUBMISSOES 10000

typedef struct
{
    int id_estudante;
    int numero_estudante;
    char nome_estudante[80];
    char email[100];
} t_estudante;

typedef struct
{
    t_estudante estudantes[MAX_ESTUDANTES];
    int total;
} t_total_estudantes;

typedef struct
{   
    char data[11];
} t_data;

typedef struct
{
    int id_ficha_exercicios;
    int quantidade_exercicios;
    char nome_ficha[50];
    t_data data_publicacao;
} t_ficha_exercicios;

typedef struct
{
    t_ficha_exercicios fichas[MAX_FICHAS];
    int total;
} t_total_fichas;

typedef struct
{
    int id_exercicio;
    int id_ficha_exercicios;
    char nome_exercicio[50];
    char dificuldade[30];
    char tipo_solucao[30];
} t_exercicio;

typedef struct
{
    t_exercicio exercicios[MAX_EXERCICIOS];
    int total;
} t_total_exercicios;

typedef struct
{
    int id_submissao;
    int id_estudante;
    int id_ficha_exercicios;
    int id_exercicio;
    int linhas_solucao;
    int classificacao;
    t_data data_submissao;
} t_submissao;

typedef struct
{
    t_submissao submissoes[MAX_SUBMISSOES];
    int total;
} t_total_submissao;

int menu_dados_estudantes(t_total_estudantes *total_estudantes);
int menu_dados_fichas(t_total_fichas *total_fichas);
int menu_dados_exercicios(t_total_exercicios *total_exercicios, t_total_fichas *total_fichas);
int menu_dados_submissoes(t_total_submissao *total_submissoes, t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios);
void menu_estatisticas(t_total_submissao *total_submissoes, t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios);
void registar_estudante(t_total_estudantes *total_estudantes);
void registar_ficha(t_total_fichas *total_fichas);
void registar_exercicio(t_total_exercicios *total_exercicios, t_total_fichas *total_fichas);
void registar_submissao(t_total_submissao *total_submissoes, t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios);
void consultar_estudantes(t_total_estudantes *total_estudantes);
void consultar_ficha(t_total_fichas *total_fichas);
void consultar_exercicio(t_total_exercicios *total_exercicios);
void consultar_submissoes(t_total_submissao *total_submissoes);
void gravar_ficheiro(t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios, t_total_submissao *total_submissoes, char *nome_ficheiro);
void ler_ficheiro(t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios, t_total_submissao *total_submissoes, char *nome_ficheiro);
int total_submissoes_estudante(t_total_estudantes *total_estudantes, t_total_submissao *total_submissoes);
float media_classificacoes_estudante(t_total_estudantes *total_estudantes, t_total_submissao *total_submissoes);
float percentagem_exercicios_estudante(t_total_estudantes *total_estudantes, t_total_submissao *total_submissoes, t_total_fichas *total_fichas);
int encontrar_ficha(int id_ficha, t_total_fichas *total_fichas);
int encontrar_estudante(int id_estudante, t_total_estudantes *total_estudantes);
int encontrar_exercicio(int id_exercicio, int id_ficha, t_total_exercicios *total_exercicios);
int inserir_id_estudante(char texto[], t_total_estudantes *total_estudantes);
int inserir_id_ficha(char texto[], t_total_fichas *total_fichas);
int inserir_id_exercicio(char texto[], int ficha_id, t_total_exercicios *total_exercicios);
int validar_valor();

int main(void)
{
    t_total_estudantes total_estudantes = {.total = 0};
    t_total_fichas total_fichas = {.total = 0};
    t_total_exercicios total_exercicios = {.total = 0};
    t_total_submissao total_submissoes = {.total = 0};
    ler_ficheiro(&total_estudantes, &total_fichas, &total_exercicios, &total_submissoes, "dados.dat");
    int opcao;
    do
    {
        printf("Menu principal: \n");
        printf("1 - Dados estudantes\n2 - Dados das fichas de exercicios\n3 - Dados dos exercicios\n4 - Dados das submissoes\n5 - Estatisticas\n6 - Gravar dados no ficheiro\n7 - Carregar dados do ficheiro\n0 - Sair\nInsira a opcao desejada: ");
        opcao = validar_valor();
        system("cls");
        switch (opcao)
        {
        case 1:
            menu_dados_estudantes(&total_estudantes);
            break;
        case 2:
            menu_dados_fichas(&total_fichas);
            break;
        case 3:
            menu_dados_exercicios(&total_exercicios, &total_fichas);
            break;
        case 4:
            menu_dados_submissoes(&total_submissoes, &total_estudantes, &total_fichas, &total_exercicios);
            break;
        case 5:
            menu_estatisticas(&total_submissoes, &total_estudantes, &total_fichas, &total_exercicios);
            break;
        case 6:
            gravar_ficheiro(&total_estudantes, &total_fichas, &total_exercicios, &total_submissoes, "dados.dat");
            break;
        case 7:
            ler_ficheiro(&total_estudantes, &total_fichas, &total_exercicios, &total_submissoes, "dados.dat");
            break;
        case 0:
            gravar_ficheiro(&total_estudantes, &total_fichas, &total_exercicios, &total_submissoes,"dados.dat");
            printf("A sair...");
            sleep(1);
            break;
        default:
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
    
    return 0;
}

//-------- Início Funções de Menu --------
int menu_dados_estudantes(t_total_estudantes *total_estudantes)
{
    int opcao;
    do{
        printf("Menu dados estudantes: \n");
        printf("1 - Registar estudante\n");
        printf("2 - Consultar estudantes\n");
        printf("0 - Voltar\n");
        printf("Insira a opcao desejada: ");
        opcao = validar_valor();
        switch (opcao)
        {
        case 1:
            registar_estudante(total_estudantes);
            break;
        case 2:
            consultar_estudantes(total_estudantes);
            break;
        case 0:
            printf("A voltar...\n");
            sleep(1);
            system("cls");
            break;
        default:
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
    return opcao;
}

int menu_dados_fichas(t_total_fichas *total_fichas)
{
    int opcao;
    do{
        printf("Menu dados fichas de exercicios: \n");
        printf("1 - Registar ficha\n");
        printf("2 - Consultar fichas\n");
        printf("0 - Voltar\n");
        printf("Insira a opcao desejada: ");
        opcao = validar_valor();
        switch (opcao)
        {
        case 1:
            registar_ficha(total_fichas);
            break;
        case 2:
            consultar_ficha(total_fichas);
            break;
        case 0:
            printf("A voltar...\n");
            break;
        default:
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
    return opcao;
}

int menu_dados_exercicios(t_total_exercicios *total_exercicios, t_total_fichas *total_fichas){
    int opcao;
    do{
        printf("Menu dados exercicios: \n");
        printf("1 - Registar exercicio\n");
        printf("2 - Consultar exercicio\n");
        printf("0 - Voltar\n");
        printf("Insira a opcao desejada: ");
        opcao = validar_valor();
        switch (opcao)
        {
        case 1:
            registar_exercicio(total_exercicios, total_fichas);
            break;
        case 2:
            consultar_exercicio(total_exercicios);
            break;
        case 0:
            printf("A voltar...\n");
            break;
        default:
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
    return opcao;
}

int menu_dados_submissoes(t_total_submissao *total_submissoes, t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios){
    int opcao;
    do{
        printf("Menu dados submissoes: \n");
        printf("1 - Registar submissao\n");
        printf("2 - Consultar submissao\n");
        printf("0 - Voltar\n");
        printf("Insira a opcao desejada: ");
        opcao = validar_valor();
        switch (opcao)
        {
        case 1:
            registar_submissao(total_submissoes, total_estudantes, total_fichas, total_exercicios);
            break;
        case 2:
            consultar_submissoes(total_submissoes);
            break;
        case 0:
            printf("A voltar...\n");
            break;
        default:
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
    return opcao;
}

void menu_estatisticas(t_total_submissao *total_submissoes, t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios) {
    int opcao;
    do{
        printf("Menu Estatisticas: \n");
        printf("1 - Total de submissoes realizadas por um estudante\n");
        printf("2 - Media das classificacoes nas submissoes realizadas por um estudante\n");
        printf("3 - Percentagem de exercicios resolvidos em cada ficha por estudante\n");
        printf("0 - Voltar\n");
        printf("Insira a opcao desejada: ");
        opcao = validar_valor();
        switch (opcao)
        {
        case 1:
            total_submissoes_estudante(total_estudantes, total_submissoes);
            break;
        case 2:
            media_classificacoes_estudante(total_estudantes, total_submissoes);
            break;
        case 3:
            percentagem_exercicios_estudante(total_estudantes, total_submissoes, total_fichas);
            break;
        case 0:
            printf("A voltar...\n");
            break;
        default:
            printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}
//-------- Fim Funções de Menu --------

//-------- Início Funções de Registo --------
void registar_estudante(t_total_estudantes *total_estudantes)
{
    if (total_estudantes->total >= MAX_ESTUDANTES)
    {
        printf("Numero maximo de estudantes alcancado.\n");
        return;
    }
    t_estudante novo_estudante;
    novo_estudante.id_estudante = total_estudantes->total + 1;

    printf("Insira o numero do estudante: ");
    scanf("%d", &novo_estudante.numero_estudante);
    getchar();

    printf("Insira o nome do estudante: ");
    scanf(" %[^\n]", novo_estudante.nome_estudante);

    printf("Insira o email do estudante: ");
    scanf("%s", &novo_estudante.email);

    total_estudantes->estudantes[total_estudantes->total] = novo_estudante;
    total_estudantes->total++;
}

void registar_ficha(t_total_fichas *total_fichas)
{
    if (total_fichas->total >= MAX_FICHAS)
    {
        printf("Numero maximo de fichas alcancado.\n");
        return;
    }
    t_data data_publicacao;
    t_ficha_exercicios nova_ficha;
    nova_ficha.id_ficha_exercicios = total_fichas->total + 1;

    printf("Insira o nome da ficha de exercicios: ");
    scanf(" %[^\n]", nova_ficha.nome_ficha);

    printf("Insira a data de publicacao da ficha (DD/MM/AAAA): ");
    scanf("%s", nova_ficha.data_publicacao.data);

    total_fichas->fichas[total_fichas->total] = nova_ficha;
    total_fichas->total++;
}

void registar_exercicio(t_total_exercicios *total_exercicios, t_total_fichas *total_fichas){
    t_exercicio novo_exercicio;
    novo_exercicio.id_exercicio = total_exercicios->total + 1;
    do{
        printf("Insira o identificador da ficha: ");
        scanf("%d", &novo_exercicio.id_ficha_exercicios);
        getchar();
    }while(encontrar_ficha(novo_exercicio.id_ficha_exercicios, total_fichas) != 1);
    int index_ficha = novo_exercicio.id_ficha_exercicios - 1;
    if (total_fichas->fichas[index_ficha].quantidade_exercicios >= MAX_EXERCICIOS) {
        printf("\nErro: Limite de exercicios atingido para esta ficha.\n");
        return;
    }
    printf("Insira o nome do exercicio: ");
    scanf(" %[^\n]", novo_exercicio.nome_exercicio);
    printf("Insira o grau de dificuldade do exercicio (baixo, medio, elevado): ");
    scanf("%s", &novo_exercicio.dificuldade);   
    printf("Insira o tipo de solucao do exercicio (algoritmo, codigo): ");
    scanf("%s", &novo_exercicio.tipo_solucao);
    total_fichas->fichas[index_ficha].quantidade_exercicios++;
    total_exercicios->exercicios[total_exercicios->total] = novo_exercicio;
    total_exercicios->total++;
}

void registar_submissao(t_total_submissao *total_submissoes, t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios){
    t_submissao nova_submissao;
    nova_submissao.id_submissao = total_submissoes->total + 1;
    nova_submissao.id_estudante = inserir_id_estudante("Insira o identificador do estudante: ", total_estudantes);
    nova_submissao.id_ficha_exercicios = inserir_id_ficha("Insira o identificador da ficha: ", total_fichas);
    nova_submissao.id_exercicio = inserir_id_exercicio("Insira o identificador do exercicio: ", nova_submissao.id_ficha_exercicios, total_exercicios);
    printf("Insira a data de submissao (DD/MM/AAAA): ");
    scanf("%s", nova_submissao.data_submissao.data);
    printf("Insira o numero de linhas da solucao: ");
    scanf("%d", &nova_submissao.linhas_solucao);
    getchar();
    do{
        printf("Insira a classificacao obtida [0-100]: ");
        scanf("%d", &nova_submissao.classificacao);
        getchar();
    }while(nova_submissao.classificacao < 0 || nova_submissao.classificacao > 100);
    total_submissoes->submissoes[total_submissoes->total] = nova_submissao;
    total_submissoes->total++;
}
//-------- Fim Funções de Registo --------

//-------- Início Funções de Consulta --------
void consultar_estudantes(t_total_estudantes *total_estudantes)
{
    if (total_estudantes->total == 0)
    {
        printf("Nenhum estudante foi encontrado.\n");
        return;
    }

    for (int i = 0; i < total_estudantes->total; i++)
    {
        t_estudante e = total_estudantes->estudantes[i];
        printf("Id: %d\nNumero: %d\nNome: %s\nEmail: %s\n----------------\n", e.id_estudante, e.numero_estudante, e.nome_estudante, e.email);
    }
}

void consultar_ficha(t_total_fichas *total_fichas)
{
    if (total_fichas->total == 0)
    {
        printf("Nenhuma ficha foi encontrada.\n");
        return;
    }

    for (int i = 0; i < total_fichas->total; i++)
    {
        t_ficha_exercicios f = total_fichas->fichas[i];
        printf("Id: %d\nNome da ficha: %s\nQuantidade de exercicios: %d\nData de publicacao: %s\n----------------\n", f.id_ficha_exercicios, f.nome_ficha, f.quantidade_exercicios, f.data_publicacao);
    }
}

void consultar_exercicio(t_total_exercicios *total_exercicios){
    if (total_exercicios->total == 0)
    {
        printf("Nenhum exercicio foi encontrado.\n");
        return;
    }

    for (int i = 0; i < total_exercicios->total; i++)
    {
        t_exercicio ex = total_exercicios->exercicios[i];
        printf("Id: %d\nId da ficha: %d\nNome: %s\nGrau de dificuldade: %s\nTipo de solucao: %s\n----------------\n", ex.id_exercicio, ex.id_ficha_exercicios, ex.nome_exercicio, ex.dificuldade, ex.tipo_solucao);
    }
}

void consultar_submissoes(t_total_submissao *total_submissoes){
    if (total_submissoes->total == 0)
    {
        printf("Nenhuma submissao foi encontrada.\n");
        return;
    }

    for (int i = 0; i < total_submissoes->total; i++)
    {
        t_submissao s = total_submissoes->submissoes[i];
        printf("Id: %d\nId do estudante: %d\nId da ficha: %d\nId do exercicio: %d\nData da submissao: %s\nNumero de linhas da solucao: %d\nClassificacao obtida: %d\n----------------\n", s.id_submissao, s.id_estudante, s.id_ficha_exercicios, s.id_exercicio, s.data_submissao, s.linhas_solucao, s.classificacao);
    }
}
//-------- Fim Funções de Consulta --------

//-------- Funções para gravar/ler ficheiros --------
void gravar_ficheiro(t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios, t_total_submissao *total_submissoes, char *nome_ficheiro)
{
    FILE *file = fopen(nome_ficheiro, "wb");
    if (!file)
    {
        printf("Erro ao abrir o ficheiro.\n");
        return;
    }
    fwrite(total_estudantes, sizeof(t_total_estudantes), 1, file);
    fwrite(total_fichas, sizeof(t_total_fichas), 1, file);
    fwrite(total_exercicios, sizeof(t_total_exercicios), 1, file);
    fwrite(total_submissoes, sizeof(t_total_submissao), 1, file);
    fclose(file);
    printf("Dados gravados com sucesso.\n");
}

void ler_ficheiro(t_total_estudantes *total_estudantes, t_total_fichas *total_fichas, t_total_exercicios *total_exercicios, t_total_submissao *total_submissoes, char *nome_ficheiro)
{
    FILE *file = fopen(nome_ficheiro, "rb");
    if (!file)
    {
        printf("Erro ao abrir o ficheiro.\n");
        return;
    }
    fread(total_estudantes, sizeof(t_total_estudantes), 1, file);
    fread(total_fichas, sizeof(t_total_fichas), 1, file);
    fread(total_exercicios, sizeof(t_total_exercicios), 1, file);
    fread(total_submissoes, sizeof(t_total_submissao), 1, file);
    fclose(file);
    printf("Dados carregados com sucesso.\n");
}
//-------- Fim Funções para gravar/ler ficheiros --------

//-------- Funções Estatísticas --------

int total_submissoes_estudante(t_total_estudantes *total_estudantes, t_total_submissao *total_submissoes) {
    int contador;
    for (int i = 0; i < total_estudantes->total; i++){
        contador = 0;
        t_estudante e = total_estudantes->estudantes[i];
        printf("Estudante %d:\n", e.id_estudante);
        for (int k = 0; k < total_submissoes->total; k++){
            t_submissao s = total_submissoes->submissoes[k];
            if (e.id_estudante == s.id_estudante){
                contador++;
            }
        }
        printf("%d submissoes realizadas\n----------------\n", contador);
    }

    return contador;
}

float media_classificacoes_estudante(t_total_estudantes *total_estudantes, t_total_submissao *total_submissoes) {
    float media;
    int dividendo;
    int divisor;
    for (int i = 0; i < total_estudantes->total; i++){
        dividendo = 0;
        divisor = 0;
        t_estudante e = total_estudantes->estudantes[i];
        printf("Estudante %d: ", e.id_estudante);
        for (int k = 0; k < total_submissoes->total; k++){
            t_submissao s = total_submissoes->submissoes[k];
            if (e.id_estudante == s.id_estudante){
                dividendo += s.classificacao;
                divisor++; 
            }
        }
        if(divisor > 0){
            media = (float)dividendo / divisor;
        } else {
            media = 0.0;
        }
        printf("%.2f\n----------------\n", media);
    }

    return media;
}

float percentagem_exercicios_estudante(t_total_estudantes *total_estudantes, t_total_submissao *total_submissoes, t_total_fichas *total_fichas) {
    float percentagem;
    int exercicios_realizados;
    for (int i = 0; i < total_estudantes->total; i++){
        exercicios_realizados = 0;
        t_estudante e = total_estudantes->estudantes[i];
        printf("Estudante %d:\n", e.id_estudante);
        for (int k = 0; k < total_submissoes->total; k++){
            t_submissao s = total_submissoes->submissoes[k];
            if (e.id_estudante == s.id_estudante){
                exercicios_realizados++;
                for (int j = 0; j < total_fichas->total; j++){
                    t_ficha_exercicios f = total_fichas->fichas[j];
                    printf("Ficha %d: \n", f.id_ficha_exercicios);
                    if(s.id_ficha_exercicios == f.id_ficha_exercicios){
                        int quantidade_exercicios = f.quantidade_exercicios;
                        percentagem = ((float)exercicios_realizados / quantidade_exercicios) * 100;
                        printf("%.2f%%\n", percentagem);
                    }
                }
            }
        }
        printf("----------------\n");
    }
    return percentagem;
}

//-------- Fim Funções Estatísticas --------

//-------- Funções de busca/validação --------
int encontrar_ficha(int id_ficha, t_total_fichas *total_fichas){
    for (int i = 0; i < total_fichas->total; i++)
    {
        t_ficha_exercicios f = total_fichas->fichas[i];
        if(id_ficha == f.id_ficha_exercicios) {
            return 1;
            break;
        }
    }
}

int encontrar_estudante(int id_estudante, t_total_estudantes *total_estudantes){
    for (int i = 0; i < total_estudantes->total; i++)
    {
        t_estudante e = total_estudantes->estudantes[i];
        if(id_estudante == e.id_estudante) {
            return 1;
            break;
        }
    }
}

int encontrar_exercicio(int id_exercicio, int id_ficha, t_total_exercicios *total_exercicios){
    for (int i = 0; i < total_exercicios->total; i++)
    {
        t_exercicio ex = total_exercicios->exercicios[i];
        if(id_exercicio == ex.id_exercicio) {
            if(id_ficha == ex.id_ficha_exercicios) {
                return 1;
                break;
            }
        }
    }
}

int inserir_id_estudante(char texto[], t_total_estudantes *total_estudantes) {
    int valor;
    do{
        printf("%s", texto);
        scanf("%d", &valor);
        getchar();
    }while(encontrar_estudante(valor, total_estudantes) != 1);

    return valor;
}

int inserir_id_ficha(char texto[], t_total_fichas *total_fichas) {
    int valor;
    do{
        printf("%s", texto);
        scanf("%d", &valor);
        getchar();
    }while(encontrar_ficha(valor, total_fichas) != 1);

    return valor;
}

int inserir_id_exercicio(char texto[], int ficha_id, t_total_exercicios *total_exercicios) {
    int valor;
    do{
        printf("%s", texto);
        scanf("%d", &valor);
        getchar();
        if(encontrar_exercicio(valor, ficha_id, total_exercicios) != 1) {
            printf("O identificador do exercicio que voce inseriu nao foi encontrado na ficha que voce inseriu.\nInsira um exercicio que exista na ficha que voce inseriu\n");
        }
    }while(encontrar_exercicio(valor, ficha_id, total_exercicios) != 1);

    return valor;
}

int validar_valor(){
    char buffer[100];
    int opcao;
    if (fgets(buffer, sizeof(buffer), stdin)){ // Lê a entrada como string
        char *endptr;
        opcao = strtol(buffer, &endptr, 10); // Converte para inteiro
        if (*endptr != '\n' && *endptr != '\0')
        {
            // Se houver caracteres inválidos após o número
            printf("Entrada invalida! Por favor, insira um numero.\n");
            sleep(1);
            opcao = -1; // Força repetir o loop
        }
    }
    else{
        printf("Erro ao ler a entrada. Tente novamente.\n");
        opcao = -1; // Força repetir o loop
    }

    return opcao;
}
//-------- Fim Funções de busca/validação --------