# Montador, ligador e simulador de máquina didática

Fiz este trabalho de Programação de Sistemas em C++ em 2019. O programa lê dois módulos Assembly, monta as tabelas de símbolos, resolve referências externas, gera o código ligado e executa o resultado em uma máquina didática baseada em acumulador.

## Fluxo implementado

1. A primeira passagem identifica instruções, labels, SPACE, GLOBAL e EXTERN.
2. O ligador combina as tabelas e ajusta endereços entre os dois módulos.
3. A segunda passagem converte mnemônicos e operandos simbólicos em pares numéricos.
4. O simulador carrega essa imagem em memória e interpreta treze operações.

## Conjunto de instruções

ADD, JMP, JLT, JGT, JEQ, DIVIDE, LOAD, MULT, IN, STOP, STORE, SUB e OUT.

## Exemplo recuperado

Os módulos em examples/ implementam o cálculo iterativo de fatorial, com símbolos globais e externos atravessando a fronteira dos arquivos. Para a entrada 5, a execução acadêmica observada produz 120.

## Validação atual

O GitHub Actions:

- compila montador/ligador e simulador com g++;
- liga os dois módulos de exemplo;
- compara as 28 palavras geradas com a imagem esperada;
- executa o simulador com entrada 5, confirma o resultado 120 e encerra de modo limpo ao atingir EOF.

O programa de exemplo é interativo e retorna ao laço de leitura depois de exibir o resultado. A versão recuperada encerra de modo limpo quando a entrada termina e inclui um limite de instruções contra laços acidentais.

## Compilar e testar

Use make e make test em Linux ou outro ambiente com g++.

Para uso manual:

1. execute build/assembler-linker com os dois módulos e o caminho de saída;
2. execute build/simulator com a imagem ligada;
3. informe um número inteiro quando a instrução IN solicitar.

## Partes que desenvolvi

- compiladores e programação de sistemas;
- análise léxica simples e duas passagens;
- tabelas de símbolos, relocação e ligação;
- máquina virtual baseada em acumulador;
- manipulação de arquivos e estruturas em C++;
- recuperação e teste reprodutível de software legado.

## Proveniência

Os fontes em legacy/ e os módulos em examples/ são os anexos enviados por Maikon ao professor Celso Maciel da Costa em novembro de 2019. A pasta src/ preserva a lógica e corrige validação de argumentos, um acesso fora dos limites na tabela de pseudoinstruções, linhas vazias, encerramento por EOF e proteção do simulador contra execução infinita. A automação, os testes e esta documentação foram adicionados em 2026. Não há licença declarada para o material acadêmico original.
