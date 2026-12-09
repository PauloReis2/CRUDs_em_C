//programa CRUD de cadastros de produtos
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct cad{
    int codigo;
    char nome[50];
    float preco;
};
//decidi usar ponteiros para mudar realmente o valor dentroo do main
//poderia ter feito utilizando variaveis globais, mas como estou estudando bastante sobre ponteiros decidi utiliza-los
void cadastrar(int *codigo, char *nome, float *preco);
void exibir(int *codigo, char *nome, float *preco);
void atualizar(struct cad lista[], int total);
void deletar(struct cad lista[], int *total);

int main(){
    struct cad lista[50];
    int opcao = 0, total = 0;

    do{
        printf("--------------------------------\n");
        printf("PROGRAMA DE CADASTRO DE PRODUTOS\n");
        printf("----------------------------------\n");
        printf("ESCOLHA UMA OPCAO ABAIXO\n");
        printf("1. cadastrar produto\n");
        printf("2. ver cadastros realizado\n");
        printf("3. atualizar cadastro\n");
        printf("4. deletar cadastro\n");
        printf("5. sair\n");
        scanf("%d", &opcao);

        switch(opcao){
            case 1:
             	cadastrar(&lista[total].codigo, lista[total].nome, &lista[total].preco);
				 total++;  
             break;
            case 2:
             	exibir(&lista[total].codigo, lista[total].nome, &lista[total].preco);
             break;
            case 3:
            	atualizar(lista, total);
            	break;
            case 4:
            	deletar(lista, &total);
            	break;
            case 5:
            	printf("SAINDO\n");
            	system("pause");
        }
    }while(opcao != 5);
    return 0;
}


void cadastrar(int *codigo, char *nome, float *preco){
    FILE *arquivo;

    printf("Digite o codigo do produto:\n");
    scanf("%d", codigo);
    getchar();
    printf("Digite o nome do produto:\n");
    fgets(nome, 50, stdin);
    nome[strcspn(nome, "\n")] = '\0';
    printf("Digite o preco do produto:\n");
    scanf("%f", preco);
    getchar();

    arquivo = fopen("cadastro.txt", "a");
    if(arquivo == NULL){
        printf("ERRO AO ABRIR ARQUIVO\n");
        exit(1);
    }
    fprintf(arquivo, "Codigo: %d| Nome: %s| Preco: %.2f\n", *codigo, nome, *preco);
    fclose(arquivo);
}
void exibir(int *codigo, char *nome, float *preco){
    FILE *arquivo;
    char linha[200];

    arquivo = fopen("cadastro.txt", "r");
    if(arquivo == NULL){
        printf("SEM CADASTROS REALIZADOS\n");
        return;
    }
    while(fgets(linha, sizeof(linha), arquivo) != NULL){
        printf("---------------------------------\n");
		printf("TELA DE VISUALIZACAO DE CADASTROS\n");
        printf("---------------------------------\n");
        printf("%s", linha);
    }
    fclose(arquivo);

}
void atualizar(struct cad lista[], int total){
	int atualiza;
	FILE *arquivo;
	int i;
	
	printf("Digite o codigo do item que deseja atualizar:\n");
	scanf("%d", &atualiza);
	
	for(i = 0; i < total; i++){
		if(atualiza == lista[i].codigo){
			printf("Digite o nome atualizado:\n");
			scanf("%s", lista[i].nome);
			printf("Digite o preco atualizado:\n");
			scanf("%f", &lista[i].preco);
			break;
		}
		
	}
	arquivo = fopen("cadastro.txt", "w");
	if(arquivo == NULL){
		printf("ERRO\n");
	}
	for(i = 0; i < total; i++){
		fprintf(arquivo, "Codigo: %d| Nome: %s| Preco: %.2f\n", lista[i].codigo, lista[i].nome, lista[i].preco);
	}
	fclose(arquivo);
}
void deletar(struct cad lista[], int *total){
	int deleta;
	FILE *arquivo;
	int i, j, achou = 0;
	
	printf("Digite o codigo do item que deseja deletar:\n");
	scanf("%d", &deleta);
	
	for(i = 0; i < *total; i++){
		if(deleta == lista[i].codigo){
			for(j = i; j < *total - 1;  j++){
				lista[j] = lista[j + 1];
			}
			(*total)--;
			achou = 1;
			break;
		}
	}
	if(achou == 1){
		arquivo = fopen("cadastro.txt", "w");
		if(arquivo == NULL){
			printf("ERRO\n");
		}
		for(i = 0; i < *total; i++){
			fprintf(arquivo, "Codigo: %d| Nome: %s| Preco: %.2f\n", lista[i].codigo, lista[i].nome, lista[i].preco);
		}
		fclose(arquivo);
	}else{
		printf("ARQUIVO NAO ENCONTRADO\n");
	}
}