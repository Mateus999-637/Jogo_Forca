#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <stdbool.h>

//ESSE JOGO TERÁ A VERSÃO COM 2 JOGADORES E A VERSÃO CONTRA A MÁQUINA ( COM DICAS )

int main(){

        setlocale(LC_ALL, "Portuguese");

        char palavra_secreta[15];
        //maximo de 15 letras
        int tamanho_ps = 0;
        char escolha;
        char tentativa[15];
        int posicao = 0;
        char palavra_secreta_underlines[15];
        int acertos = 0;
        int erros = 0;

        do{ // loop mínima quantidade
        
            printf("\nBem vindo ao jogo da forca. \n");
            printf("\nEscreva a palavra secreta: ");
            scanf(" %s", &palavra_secreta);

            tamanho_ps = strlen(palavra_secreta);
            
            if (tamanho_ps < 7) {
            printf ("\nA palavra não pode ter menos de 7 letras");
            system("cls");
            continue;
            } 

            system("cls");

            for (int i=0; i<tamanho_ps; i++){
                //printf("_ ");
                palavra_secreta_underlines[i] = '_';
                printf(" %c", palavra_secreta_underlines[i]);
                
            }
            
        } while ( tamanho_ps < 7 );
        
		while (1){ //game loop
	
	        bool acertou = false;
	
	        printf(" Por favor, digite uma letra: \n");
	        scanf(" %c", &escolha);
	        
	        bool repetida = false;
	        
	        for (int t = 0; t < posicao; t++){
	                if (tentativa[t] == escolha){
	                repetida = true;
	                break;
	            }
	        }    
	        
	        if (repetida) { 
	        printf("Letra já tentada!");
	        continue;
	        }
	        
	        tentativa[posicao] = escolha;
	        posicao++;
	        
	        system("cls");
	
	        for (int i =0; i<tamanho_ps; i++){
	                if (palavra_secreta[i] == escolha){        
	                palavra_secreta_underlines[i] = escolha;
	                acertou = true;
	                }
	                printf(" %c", palavra_secreta_underlines[i]);
	        }
	        
	        if(acertou) acertos++;
	        
	
	        if (!acertou){
	                printf(" Essa letra não existe na palavra. \n");
	                erros++;
	                printf(" Você tem %d erros.", erros);
	        }
	        else{
	                printf(" Você tem %d acertos:", acertos);
	        }
	        
	        bool venceu = true;
	        
	        for (int verificando_underlines = 0; verificando_underlines < tamanho_ps; verificando_underlines++){
	            if (palavra_secreta_underlines[verificando_underlines] == '_'){
	            venceu = false;
	            break;
	            }
	        }    
	        
	        if (venceu){
	        printf("\nParabéns, você acertou a palavra! era %s", palavra_secreta);
	        break;
	        }
	        
	        if (erros == 7) {
	                printf("\nO programa encerrou. Tentativa máxima de 7. A palavra secreta era: %s", palavra_secreta);
	                break;
	        }
	    }
	return 0;
}