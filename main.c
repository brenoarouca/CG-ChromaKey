#include <stdio.h>
#include "Photo.h"
#include <string.h>

int main(int argc, char *argv[]){
    IMAGEM *Original = NULL;
    if (argc < 2 ){
        printf("você esqueceu de fornecer o nome do arquivo!\n");
        return 0;
    }
    
    for (int i = 1; i < argc; i++){
        Original = abrir_arquivo(argv[i]);
        char *nomeArq = strtok(argv[i], ".");
        salvar_imagem(Original, nomeArq);
        limparMemoria(Original);
        Original = NULL;   
    }
}