/*
Uergs Guaíba
Programação de sistemas
Maikon Michel de Almeida
Montador-Ligador
22/11/2019
*/

#include <iostream>
#include <fstream>
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
using namespace std;

struct memoria{
    string simbolo;
    int valor;
    int tab_origem;
    int endereco;
    int tipo; // 0 para label 1 para space 2 para global 3 para extern
};

struct operadores{
  int operador;
  int operando;
};

struct memoria tab_var[80];
struct operadores codigo[200];
string word[3];
int n_var = 0;// conrola a inserção do codigo processado em struct operacao codigo;
int n_vt = 0; // numero de variaveis que sao inclusas na tabela
int p_cod = 0;
int n_cod[2] = {0, 0}; //contadores de linhas de codigo de cada codigo fonte (são dois codigos fontes, por isso indice 2)
int lin_cod;
int erro = 0;

void get_words(char *linha){
    int i;
    for(i=0;i<3;i++){
        word[i] = ""; //para limpar os dados de [P-1]
    }
    i = 0;
    char *token = strtok(linha, " ");
    while(token != NULL && i < 3) {
        word[i] = token;
        token = strtok(NULL, " ");
        i++;
    }
}

int is_cod(string word){
    int codigo = 0;
    int i;
    string codigos[] = {"", "ADD", "JMP", "JLT", "JGT", "JEQ",  "DIVIDE", "LOAD", "MULT", "IN", "STOP", "STORE", "SUB", "OUT"};
    for(i=1;i<=13; i++){
        if(codigos[i] == word){
            codigo = i;
            i = 14; // break
        }
    }
    return codigo;
}
int is_key(string word){
    int codigo = 0;
    int i;
    string codigos[] = {"", "SPACE", "GLOBAL", "EXTERN"};
    for(i=1;i<=3; i++){
        if(codigos[i] == word){
            codigo = i;
            i = 5; // break
        }
    }
    return codigo;
}

int is_var(string word, int tab){
    int codigo = 0;
    int i;
    for(i=0; i<n_var; i++){
        //cout<<endl<<"1: "<<word<<" * 2: "<<tab_var[i].simbolo<<" * 3: "<<tab_var[i].tab_origem;
        if(word == tab_var[i].simbolo && tab_var[i].tab_origem == tab){
            codigo = i+1;
            i = n_var; // break
        }
    }
    return codigo;
}

void do_tab(int tab){
    if (word[0].empty()) {
        return;
    }
    int chave;
    chave = is_key(word[0]);
    if(chave){ // caso seja usa pseudo instrução incluir na tabela de simbolos
        //cout<<endl<<is_var(word[1], tab)<<" * "<<word[1];
        if(is_var(word[1], tab)){
            cout<<"A linha"<<endl<<word[0]<<" "<<word[1]<<" "<<word[2]<<endl<<"Contem erro de declaracao dupla!";
            erro = 1;
        }
        tab_var[n_var].simbolo = word[1];
        tab_var[n_var].valor = atoi(word[2].c_str());
        tab_var[n_var].tipo = chave;
        tab_var[n_var].endereco = n_vt;
        tab_var[n_var].tab_origem = tab;
        n_var++;
        if(chave != 3){
            n_vt++;
        }
    }
    else if(!is_cod(word[0]) && is_cod(word[1]) && word[2] != ""){// case seja uma instrucao com label, incluir na tabela de simbolos o label
        tab_var[n_var].simbolo = word[0];
        tab_var[n_var].tipo = 4;
        tab_var[n_var].tab_origem = tab;
        tab_var[n_var].endereco = n_vt;
        if(tab == 1){
            tab_var[n_var].valor = n_cod[tab] + n_cod[0];
        }
        else{
            tab_var[n_var].valor = n_cod[tab];
        }
        n_vt++;
        n_var++;
        n_cod[tab]++;
    }
    else{
        n_cod[tab]++;
    }
}

void do_cod(int tab){
    if (word[0].empty()) {
        return;
    }
    if(!is_key(word[0])){ // ignorar as linhas que contem palavras chaves, que são pseudo instruções. Todas outras são linha de código
        if(is_cod(word[0]) && is_var(word[1], tab)){
            codigo[p_cod].operador = is_cod(word[0]) - 1;
            if(tab_var[is_var(word[1], tab) - 1].tipo == 4){
                codigo[p_cod].operando = tab_var[is_var(word[1], tab) - 1].valor;
            }
            else{
                codigo[p_cod].operando = tab_var[is_var(word[1], tab) - 1].endereco;
            }
            //cout<<endl<<"operando: "<<is_var(word[1], tab) - 1;
            p_cod++;
        }
        else if(!is_cod(word[0]) && is_cod(word[1]) && is_var(word[2], tab)){
            codigo[p_cod].operador = is_cod(word[1]) - 1;
            if(tab_var[is_var(word[2], tab) - 1].tipo == 4){
                codigo[p_cod].operando = tab_var[is_var(word[2], tab) - 1].valor;
            }
            else{
                codigo[p_cod].operando = tab_var[is_var(word[2], tab) - 1].endereco;
            }
            //cout<<endl<<"operando: "<<is_var(word[2], tab) - 1;
            p_cod++;
        }
        else if(word[0] == "STOP" && word[1] == "" && word[2] == "") {
            codigo[p_cod].operador = 9;
            p_cod++;
        }
        else{
            cout<<endl<<"A linha "<<endl<<word[0]<<" "<<word[1]<<" "<<word[2]<<endl<<"Contem erro!"<<endl;
            cout<<endl<<"VAR1: "<<word[0]<<"| VAR2:"<<is_var(word[1], tab);//<<" | 3:"<< word[2];
            erro = 1;
        }
    }
}

void passagem_2(string nomeArq1, string nomeArq2){
    char depot[80];
    ifstream leitura1;
    ifstream leitura2;
    leitura1.open(nomeArq1);
    leitura2.open(nomeArq2);
    if(!leitura1.is_open( ) || !leitura2.is_open())
    {
        cout<<"Não foi possível abrir todos os arquivos! Programa será terminado!\n";
        leitura1.clear( ); //reseta o objeto leitura, para limpar memória do sistema}
        leitura2.clear( );
    }
    else{
        while (leitura1.getline(depot, 80) && !erro) {
            get_words(depot); // separa no vetor word[i] as palavras da linha
            do_cod(0);
        }
        while (leitura2.getline(depot, 80) && !erro) {
            get_words(depot); // separa no vetor word[i] as palavras da linha
            do_cod(1);
        }
    }
    leitura1.close();
    leitura2.close();
}


void passagem_1(string nomeArq1, string nomeArq2){
    char depot[80];
    ifstream leitura1;
    ifstream leitura2;
    leitura1.open(nomeArq1);
    leitura2.open(nomeArq2);
    if(!leitura1.is_open( ) || !leitura2.is_open())
    {
        cout<<"Não foi possível abrir todos os arquivos! Programa será terminado!\n";
        leitura1.clear( ); //reseta o objeto leitura, para limpar memória do sistema}
        leitura2.clear( );
    }
    else{
        while (leitura1.getline(depot, 80) && !erro) {
            get_words(depot); // separa no vetor word[i] as palavras da linha
            do_tab(0);
        }
        while (leitura2.getline(depot, 80) && !erro) {
            get_words(depot); // separa no vetor word[i] as palavras da linha
            do_tab(1);
        }
    }
    leitura1.close();
    leitura2.close();
    lin_cod = n_cod[0] + n_cod[1];
}

void ajusta_enderecos(){ // ajusta os endereco das variaveis de acordo com o numero de codigos contados
    int i, j;
    for(i=0; i<n_var; i++){ // primeiro desloca para frente os enderecos de acordo com o numero de linhas necessarias para os codigos
            tab_var[i].endereco = tab_var[i].endereco + lin_cod;
    }
    for(i=0; i<n_var; i++){
        if(tab_var[i].tipo == 3){ // procura as referencias das variaveis tipo 3 (extern)
            for(j=0;j<n_var;j++){
                if(tab_var[j].simbolo == tab_var[i].simbolo && (tab_var[j].tipo == 2 || tab_var[j].tipo == 4)){
                    //cout<<endl<<"Var analisada: "<<tab_var[i].simbolo<<" Origem: "<<tab_var[i].tab_origem<<" | ENDERECO: "<<tab_var[i].endereco<<" | VALOR: "<<tab_var[j].valor;;
                    //cout<<endl<<"Var encontrada: "<<tab_var[j].simbolo<<" Origem: "<<tab_var[j].tab_origem<<" | ENDERECO: "<<tab_var[j].endereco<<" | VALOR: "<<tab_var[j].valor;;
                    if(tab_var[j].tipo == 4){
                        tab_var[i].endereco = tab_var[j].valor; //caso o endereco tenha vindo da outra tabela, precisa deslocar
                    }
                    else{
                        tab_var[i].endereco = tab_var[j].endereco; //caso o endereco tenha vindo da outra tabela, precisa deslocar
                    }
                    j = n_var; // break
                }
            }
        }
    }
}

void imprime_tabela(){
    int i;
    for(i=0;i<n_var;i++){
        cout<<endl<<"sim: "<<tab_var[i].simbolo<<" | Valor:"<<tab_var[i].valor<<" | Tipo:"<<tab_var[i].tipo<<" | End:"<<tab_var[i].endereco<<" | Orig:"<<tab_var[i].tab_origem;
    }
    cout<<endl;
}

void imprime_codigo(){
    int i;
    for(i=0;i<lin_cod+n_vt;i++){
        cout<<endl<<"Operador: "<<codigo[i].operador<<" | Operando:"<<codigo[i].operando;
    }
    cout<<endl;
}
void passa_var_cod(){
    int i;
    int ig = 0;
    for(i = 0; i< n_var; i++){ // esse for vai percorrer o espaço reservado para as variaveis do codigo de saida
        if(tab_var[i].tipo == 3){
            ig++;
        }
        else{
            codigo[i + lin_cod-ig].operador = 9;
            codigo[i + lin_cod-ig].operando = tab_var[i].valor;
        }
    }

}

void salvar_novo_codigo(string nomeArq){
    int i;
    ofstream escreve;
    escreve.open(nomeArq);
    for(i=0; i<lin_cod+n_vt; i++){
        escreve<<codigo[i].operador<<" "<<codigo[i].operando<<endl;
    }
    escreve.close();
    if(!erro){
        cout<<endl<<endl<<"CODIGO GRAVADO COM SUCESSO!!!"<<endl<<endl;
    }
}

int main (int argc, char* argv[]){
    if (argc != 4) {
        cerr << "Uso: " << argv[0]
             << " <modulo-1> <modulo-2> <codigo-saida>" << endl;
        return 2;
    }
    passagem_1(string(argv[1]), string(argv[2]));
    ajusta_enderecos();
    passa_var_cod();
    passagem_2(string(argv[1]), string(argv[2]));
    imprime_tabela();
    imprime_codigo();
    salvar_novo_codigo(string(argv[3]));
    return 0;
}


