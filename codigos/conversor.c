#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOME_TXT_TEMPORARIO "temp_saida.txt"


int conversor(const char *caminho_pdf_recebido) {
    char comando[2000];
    
    
    if (caminho_pdf_recebido == NULL) {
        return 1;
    }
    snprintf(comando, sizeof(comando), "pdftotext -layout \"%s\" \"%s\"", caminho_pdf_recebido, NOME_TXT_TEMPORARIO);
   
    int status = system(comando);
    
    if (status != 0) {
        fprintf(stderr, "Erro ao converter o PDF: %s\n", caminho_pdf_recebido);
        return 1;
    }
    
    printf("PDF convertido com sucesso.\n");
    
    return 0;
}