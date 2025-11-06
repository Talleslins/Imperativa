#include <stdio.h>
#include <dirent.h>
#include <string.h>

char* achararquivo()
{
    
    static char nome_arquivo[255];
    char *caminho = ".";
    DIR *d = opendir(caminho);
    struct dirent *entrada;
    while ((entrada = readdir(d))!=NULL){
        char *nome = entrada->d_name;
        size_t len = strlen(nome);    

        if(len>4 && strcmp(nome+len-4,".pdf")==0)
        {
            strcpy(nome_arquivo,nome);
            break;
        }
        
    }
    closedir(d);
    return nome_arquivo;
    
}