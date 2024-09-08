# Chroma Key

## Descrição

Este projeto é uma implementação em C que lê uma imagem no formato PPM (Portable Pixmap) e separa suas componentes de cor (vermelho, verde e azul) em imagens distintas. O formato PPM é um formato de imagem simples que armazena os dados dos pixels em texto ou binário. Aqui, focamos em arquivos no formato P3 (texto).

## Estrutura do Projeto

- `main.c`: Arquivo principal que contém a função `main` e gerencia o fluxo do programa.
- `Photo.h`: Arquivo de cabeçalho que contém as declarações das funções e estruturas utilizadas.
- `Photo.c`: Arquivo que contém as definições das funções para manipulação de imagens PPM.

## Funcionalidades

- Ler uma imagem PPM do tipo P3.
- Separar e salvar as componentes de cor (R, G, B) em arquivos distintos.

## Como Compilar

Para compilar o projeto, você pode usar o `gcc`. Certifique-se de que você tem o `gcc` instalado. Abra um terminal no diretório do projeto e execute:

```sh
gcc main.c Photo.c -o chroma_key

./main nome_imagem.ppm
