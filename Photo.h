#ifndef PHOTO_H_INCLUDED
#define PHOTO_H_INCLUDED
#include <stdio.h>
#define EXTENSAO ".ppm"

typedef struct{
    int r, g, b;
}PIXEL;

typedef struct {
    char tipo[3];
    int largura;
    int altura;
    int quantidade_cor;
    PIXEL **pixel;
}IMAGEM;

IMAGEM* abrir_arquivo(char *nome_imagem);
void salvar_imagem(IMAGEM *imagem, char *nomeArq);
IMAGEM* ler_arquivo(FILE *fpin);
void ler_cabecalho(FILE *fpin, IMAGEM *img);
IMAGEM *inicializa();
void limparMemoria(IMAGEM *imagem);
void alocar_Pixel(IMAGEM *img);
void pular_comentarios(FILE *fpin);
void erro();


#endif