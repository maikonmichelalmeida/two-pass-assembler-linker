#include <iostream>
#include <fstream>
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
using namespace std;
#define TAM_MEM 120

struct operadores{
  int operador;
  int operando;
};

struct operadores memoria[TAM_MEM];
int pc = 0;
int ac = 0;

int imprime_memoria(){
  int i;
  for(i=0; i<TAM_MEM; i++){
    printf("\n[i] = %.3d *** %d %d", i, memoria[i].operador, memoria[i].operando);
  }
  printf("\n\nAC: %d\n\n", ac);
  return 0;
}

int carrega_memoria(char *nomeArq){
  // inserir forma do usuario inserir o nome do codigo a carregar inves do forçado "codigo.txt"
  int i = 0;
  FILE *arq;
  //char nomeArq[30];
  //printf("Digite o nome do codigo a ser executado: ");
  //scanf("%s", nomeArq);
  arq = fopen(nomeArq, "r");
  if(arq == NULL) {
     printf("Erro, nao foi possivel abrir o arquivo\n");
     return 1;
  }
  else
    while(i < TAM_MEM &&
          fscanf(arq,"%d %d\n", &memoria[i].operador, &memoria[i].operando) == 2){
      i++;
  }
   fclose(arq);
  return 0;
};
int executa_codigo_memoria(){
  int steps = 0;
  while(pc < TAM_MEM && steps++ < 1000000){
    //cout<<endl<<"PC: "<<pc;
    switch (memoria[pc].operador) {
      case 0:
        ac += memoria[memoria[pc].operando].operando;
        pc++;
        break;
      case 1:
        pc = memoria[pc].operando; //-1 para compensar o pc++3
        break;
      case 2:
        if(ac < 0){
          pc = memoria[pc].operando;
        }
        else{
            pc++;
        };
        break;
      case 3:
        if(ac > 0){
          pc = memoria[pc].operando;
        }
        else{
            pc++;
        };
        break;
      case 4:
        if(ac == 0){
          pc = memoria[pc].operando;
        }
        else{
            pc++;
        };
        break;
      case 5:
        ac /= memoria[memoria[pc].operando].operando;
        pc++;
        break;
      case 6:
        ac = memoria[memoria[pc].operando].operando;
        pc++;
        break;
      case 7:
        //ac *= memoria[pc].operando;
        ac *= memoria[memoria[pc].operando].operando;
        pc++;
        break;
      case 8:
        printf("\nDigite o valor que entrara no endereco %d: ", memoria[pc].operando);
        if (scanf("%d", &memoria[memoria[pc].operando].operando) != 1) {
          printf("\nEntrada encerrada.\n");
          return 0;
        }
        pc++;
        break;
      case 9:
        pc = TAM_MEM; // força a sair do while
        break;
      case 10:
        memoria[memoria[pc].operando].operando = ac;
        pc++;
        break;
      case 11:
        ac -= memoria[memoria[pc].operando].operando;
        pc++;
        break;
      case 12:
        printf("\nO endereço: %.3d  possui valor:  %d", memoria[pc].operando, memoria[memoria[pc].operando].operando);
        pc++;
        break;
      default:
        printf("\nO arquivo contem dados invalidos. A execução será interrompida...\n");
        pc = TAM_MEM;
    }
  }
  if (steps >= 1000000) {
    printf("\nLimite de instrucoes atingido.\n");
    return 1;
  }
  printf("\n");
  return 0;
}

int main(int argc, char *argv[]){
      if (argc != 2) {
        fprintf(stderr, "Uso: %s <codigo-ligado>\n", argv[0]);
        return 2;
      }
      if (carrega_memoria(argv[1]) != 0) {
        return 1;
      }
      executa_codigo_memoria();
      //imprime_memoria();
 }



