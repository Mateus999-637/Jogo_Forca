#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <curl/curl.h>
#include "cJSON.h"

//funções (nao repetição)
typedef struct {
    char *dados;
    size_t tamanho;
} Resposta;

bool play_again2() {
    char c;
    do {
        printf("\nDeseja jogar de novo? [y/n] ");
        scanf(" %c", &c);
    } while (c != 'y' && c != 'n');
    if (c == 'y') return true;
    else return false;
}

void pedir_palavra(char palavra_secreta[], int *tamanho_ps, char palavra_secreta_underlines[]) {
    do {
        printf("\nBem vindo ao jogo da forca. \n");
        printf("\nEscreva a palavra secreta: ");
        scanf(" %63s", palavra_secreta);
        *tamanho_ps = strlen(palavra_secreta);
        if (*tamanho_ps < 7) {
            system("cls");
            printf("\nA palavra nao pode ter menos de 7 letras");
            continue;
        } else if (*tamanho_ps > 15) {
            system("cls");
            printf("\nA palavra nao pode ter mais de 15 letras");
            continue;
        }
        system("cls");
        for (int i = 0; i < *tamanho_ps; i++) {
            palavra_secreta_underlines[i] = '_';
            printf(" %c", palavra_secreta_underlines[i]);
        }
    } while (*tamanho_ps < 7 || *tamanho_ps > 15);
}

// pegando a api
size_t escrever_resposta(void *conteudo, size_t tamanho, size_t nmemb, void *userp) {
    Resposta *r = (Resposta *)userp;
    size_t tamanho_novo = tamanho * nmemb;
    r->dados = realloc(r->dados, r->tamanho + tamanho_novo + 1);
    memcpy(r->dados + r->tamanho, conteudo, tamanho_novo);
    r->tamanho += tamanho_novo;
    r->dados[r->tamanho] = '\0';
    return tamanho_novo;
}

bool palavra_valida(const char *p) {
    size_t n = strlen(p);
    if (n < 7 || n > 15) return false;
    for (size_t i = 0; i < n; i++) {
        if (!(p[i] >= 'a' && p[i] <= 'z')) return false;
    }
    return true;
}

bool chamar_api(char *palavra) {
    for (int tentativa = 0; tentativa < 30; tentativa++) {
        CURL *curl = curl_easy_init();
        if (!curl) return false;
        Resposta resposta = {0};

        curl_easy_setopt(curl, CURLOPT_URL, "https://api.dicionario-aberto.net/random");
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, escrever_resposta);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &resposta);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

        CURLcode res = curl_easy_perform(curl);
        bool achou = false;

        if (res != CURLE_OK) {
            printf("Erro no curl: %s\n", curl_easy_strerror(res));
        } else if (resposta.dados) {
            cJSON *json = cJSON_Parse(resposta.dados);
            if (json) {
                cJSON *w = cJSON_GetObjectItem(json, "word");
                if (cJSON_IsString(w) && palavra_valida(w->valuestring)) {
                    strcpy(palavra, w->valuestring);
                    achou = true;
                }
                cJSON_Delete(json);
            }
        }

        free(resposta.dados);
        curl_easy_cleanup(curl);
        if (achou) return true;
    }
    return false;
}

//game
int main(void) {

    printf("modo maquina (2), modo player (1): \n");
    int option;
    scanf("%d", &option);

    switch (option) {

    case 1: {
        system("cls");
        char palavra_secreta[64];
        int tamanho_ps = 0;
        char escolha;
        char tentativa[26];
        int posicao = 0;
        char palavra_secreta_underlines[16];
        int acertos = 0;
        int erros = 0;
        bool play_again = true;

        while (play_again) {
            pedir_palavra(palavra_secreta, &tamanho_ps, palavra_secreta_underlines);

            while (1) {
                bool acertou = false;
                printf("\nPor favor, digite uma letra: \n");
                scanf(" %c", &escolha);

                bool repetida = false;
                for (int t = 0; t < posicao; t++) {
                    if (tentativa[t] == escolha) {
                        repetida = true;
                        break;
                    }
                }

                if (repetida) {
                    printf("Letra %c ja tentada!", escolha);
                    continue;
                }

                tentativa[posicao] = escolha;
                posicao++;
                system("cls");

                for (int i = 0; i < tamanho_ps; i++) {
                    if (palavra_secreta[i] == escolha) {
                        palavra_secreta_underlines[i] = escolha;
                        acertou = true;
                    }
                    printf(" %c", palavra_secreta_underlines[i]);
                }

                if (acertou) acertos++;

                if (!acertou) {
                    printf(" Essa letra nao existe na palavra. \n");
                    erros++;
                    printf(" Voce tem %d erros.", erros);
                } else {
                    printf(" Voce tem %d acertos:", acertos);
                }

                bool venceu = true;
                for (int v = 0; v < tamanho_ps; v++) {
                    if (palavra_secreta_underlines[v] == '_') {
                        venceu = false;
                        break;
                    }
                }

                if (venceu) {
                    printf("\nParabens, voce acertou a palavra! era %s", palavra_secreta);
                    acertos = 0; erros = 0; posicao = 0;
                    if (!play_again2()) play_again = false;
                    break;
                }

                if (erros == 7) {
                    printf("\nGame over! A palavra era: %s", palavra_secreta);
                    acertos = 0; erros = 0; posicao = 0;
                    if (!play_again2()) play_again = false;
                    break;
                }
            }
        }
        break;
    }

    case 2: {
        char palavra_secreta[16];
        char palavra_secreta_underlines[16];
        int tamanho_ps = 0;
        char escolha;
        char tentativa[26];
        int posicao = 0;
        int acertos = 0;
        int erros = 0;
        bool play_again = true;

        while (play_again) {
            if (!chamar_api(palavra_secreta)) {
                printf("Nao consegui buscar uma palavra.\n");
                break;
            }
            tamanho_ps = strlen(palavra_secreta);

            system("cls");
            printf("Dica: palavra com %d letras\n", tamanho_ps);
            for (int i = 0; i < tamanho_ps; i++) {
                palavra_secreta_underlines[i] = '_';
                printf(" %c", palavra_secreta_underlines[i]);
            }

            while (1) {
                bool acertou = false;
                printf("\nPor favor, digite uma letra: \n");
                scanf(" %c", &escolha);

                bool repetida = false;
                for (int t = 0; t < posicao; t++) {
                    if (tentativa[t] == escolha) {
                        repetida = true;
                        break;
                    }
                }

                if (repetida) {
                    printf("Letra %c ja tentada!", escolha);
                    continue;
                }

                tentativa[posicao] = escolha;
                posicao++;
                system("cls");

                for (int i = 0; i < tamanho_ps; i++) {
                    if (palavra_secreta[i] == escolha) {
                        palavra_secreta_underlines[i] = escolha;
                        acertou = true;
                    }
                    printf(" %c", palavra_secreta_underlines[i]);
                }

                if (acertou) acertos++;

                if (!acertou) {
                    printf(" Essa letra nao existe na palavra. \n");
                    erros++;
                    printf(" Voce tem %d erros.", erros);
                } else {
                    printf(" Voce tem %d acertos:", acertos);
                }

                bool venceu = true;
                for (int v = 0; v < tamanho_ps; v++) {
                    if (palavra_secreta_underlines[v] == '_') {
                        venceu = false;
                        break;
                    }
                }

                if (venceu) {
                    printf("\nParabens, voce acertou a palavra! era %s", palavra_secreta);
                    acertos = 0; erros = 0; posicao = 0;
                    if (!play_again2()) play_again = false;
                    break;
                }

                if (erros == 7) {
                    printf("\nGame over! A palavra era: %s", palavra_secreta);
                    acertos = 0; erros = 0; posicao = 0;
                    if (!play_again2()) play_again = false;
                    break;
                }
            }
        }
        break;
    }
    }
    return 0;
}