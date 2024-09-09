#include "Photo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

IMAGEM* abrir_arquivo(char *nome_imagem){
    FILE *fpin;
    if ((fpin = fopen(nome_imagem, MODO_LEITURA)) == NULL){
        erro();    
    }
    IMAGEM* imagem_aberta = ler_arquivo(fpin);
    fclose(fpin);
    return imagem_aberta;
}

IMAGEM* ler_arquivo(FILE *fpin){
    IMAGEM* img = inicializa();

    ler_cabecalho(fpin, img);
    alocar_Pixel(img);
    for(int lin = 0; lin < img->altura; lin++){
        for(int col = 0; col < img->largura; col++){
            pular_comentarios(fpin);
            fscanf(fpin, "%d\n", &img->pixel[lin][col].r);
            pular_comentarios(fpin);
            fscanf(fpin, "%d\n", &img->pixel[lin][col].g);
            pular_comentarios(fpin);
            fscanf(fpin, "%d\n", &img->pixel[lin][col].b);
        }
    }
    return img;
}

IMAGEM *inicializa(){
    IMAGEM* img = (IMAGEM*) malloc(sizeof(IMAGEM));
    if (img == NULL){
        erro();
    }
    
    img->altura = 0;
    img->largura = 0;
    img->quantidade_cor = 0;
    strcpy(img->tipo, "");
    img->pixel = NULL;
    return img;
}

void ler_cabecalho(FILE *fpin, IMAGEM *img){
    pular_comentarios(fpin);
    fscanf(fpin, "%s\n", img->tipo);
    pular_comentarios(fpin);
    fscanf(fpin, "%d %d\n", &img->largura, &img->altura);
    pular_comentarios(fpin);
    fscanf(fpin, "%d\n", &img->quantidade_cor);
}

void pular_comentarios(FILE *fpin) {
    char ch;
    while ((ch = fgetc(fpin)) == '#') {
        while (fgetc(fpin) != '\n');
    }
    fseek(fpin, -1, SEEK_CUR);
}

void alocar_Pixel(IMAGEM *img) {
    int largura = img->largura;
    int altura = img->altura;
    img->pixel = malloc(sizeof(PIXEL*) * altura);
    if (img->pixel == NULL){
        erro();
    }
    for (int i = 0; i < altura; i++) {
        img->pixel[i] = malloc(sizeof(PIXEL) * largura);
        if (img->pixel[i] == NULL){
            erro();
        }
    }
}

FILE* nomeArquivo(char* nomeArq, char* color) {
    char nomeImagem[100];
    strcpy(nomeImagem, nomeArq);
    strcat(nomeImagem, "-");
    strcat(nomeImagem, color);
    strcat(nomeImagem, EXTENSAO);
    return fopen(nomeImagem, MODO_CRIACAO);
}

void salvar_imagem(IMAGEM *imagem, char *nomeArq){
    FILE *imgRed, *imgGreen, *imgBlue;

    if ((imgRed = nomeArquivo(nomeArq, "Red")) == NULL){
        erro();
    }
    if ((imgGreen = nomeArquivo(nomeArq, "Green")) == NULL){
        erro();
    }
    if ((imgBlue = nomeArquivo(nomeArq, "Blue")) == NULL){
        erro();
    }

    fprintf(imgRed, "%s\n", imagem->tipo);
    fprintf(imgGreen, "%s\n", imagem->tipo);
    fprintf(imgBlue, "%s\n", imagem->tipo);

    fprintf(imgRed, "%d %d\n", imagem->largura, imagem->altura);
    fprintf(imgGreen, "%d %d\n", imagem->largura, imagem->altura);
    fprintf(imgBlue, "%d %d\n", imagem->largura, imagem->altura);

    fprintf(imgRed, "%d\n", imagem->quantidade_cor);
    fprintf(imgGreen, "%d\n", imagem->quantidade_cor);
    fprintf(imgBlue, "%d\n", imagem->quantidade_cor);

    for(int linha = 0; linha < imagem->altura; linha++){
        for (int coluna = 0; coluna < imagem->largura; coluna++){
            fprintf(imgRed, "%d\n", imagem->pixel[linha][coluna].r);
            fprintf(imgRed, "%d\n", 0);
            fprintf(imgRed, "%d\n", 0);

            fprintf(imgGreen, "%d\n", 0);
            fprintf(imgGreen, "%d\n", imagem->pixel[linha][coluna].g);
            fprintf(imgGreen, "%d\n", 0);
            
            
            fprintf(imgBlue, "%d\n", 0);
            fprintf(imgBlue, "%d\n", 0);
            fprintf(imgBlue, "%d\n", imagem->pixel[linha][coluna].b);
        }
    }
    fclose(imgRed);
    fclose(imgGreen);
    fclose(imgBlue);
}

void limparMemoria(IMAGEM *imagem){
    for (int i = 0; i < imagem->altura; i++){
        free(imagem->pixel[i]);
    }
    free(imagem->pixel);
    free(imagem);
}

void erro(){
    printf("arquivo não pode ser aberto!\n");
    exit(1);
}