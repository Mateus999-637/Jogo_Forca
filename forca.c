#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

//ESSE JOGO TERÁ A VERSÃO COM 2 JOGADORES E A VERSÃO CONTRA A MÁQUINA ( COM DICAS )

int main(){
	
	char palavra_secreta[15];
	//maximo de 15 letras
	
	char escolha;
	
	int acertos = 0;
	int erros = 0;
	
	// se chegar a 7 erros, o programa encerra.
	
	printf("Bem vindo ao jogo da forca. \n");
	printf("Escreva a palavra secreta: ");
	scanf(" %s", &palavra_secreta);
	
	int tamanho_ps = strlen(palavra_secreta);
	char palavra_secreta_underlines[tamanho_ps];
	
	system("cls");
	
	for (int i=0; i<tamanho_ps; i++){
		printf("_ ");
		palavra_secreta_underlines[i] = '_';
	}
	
	while (1){
	
	bool acertou = false;
	
	printf(" Por favor, digite uma letra: \n");
	scanf(" %c", &escolha);

    system("cls");
	
	for (int i =0; i<tamanho_ps; i++){
		if (palavra_secreta[i] == escolha){	
		palavra_secreta_underlines[i] = escolha;
		acertou = true;
		acertos++;
		}
		printf(" %c", palavra_secreta_underlines[i]);
	}
	
	if (!acertou){
		printf(" Essa letra nao existe na palavra. \n");
		erros++;
		printf(" Voce tem %d erros.", erros);
	}
	else{
		printf(" Voce tem %d acertos:", acertos);
	}
	
	if ( acertos == tamanho_ps){
		printf("\nParabens, voce acertou a palavra! era %s", palavra_secreta);
		break;
	}
	
	if (erros == 7) {
		printf("\nO programa encerrou. Tentativa maxima de 7. A palavra secreta era: %s", palavra_secreta);
		break;
	}
 }
	return 0;
}