#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h> 
#include "funcoes.h"

 
#define NOME_TXT_TEMPORARIO "temp_saida1.txt"

int conversor() {
    char nomearquivo[256]; 
    strcpy(nomearquivo, achararquivo());
    char *pdf_entrada = nomearquivo; // PDF que queremos ler
    char comando[2000];
    
    // --- PARTE 1: Converter usando system() ---
   
    snprintf(comando, sizeof(comando), "pdftotext \"%s\" \"%s\"", pdf_entrada, NOME_TXT_TEMPORARIO);
   
    int status = system(comando);
    if (status != 0) {
        fprintf(stderr, "Erro ao converter o PDF.\n");
        return 1;
    }
    printf("PDF convertido para %s com sucesso.\n", NOME_TXT_TEMPORARIO);

    return 0;
}
