
# Sistema de Gestão de Vacinas
> **Nota:** Este projeto foi desenvolvido como trabalho académico para a disciplina de *Algoritmos e Estruturas de Dados (IAED)* no Instituto Superior Técnico, Universidade de Lisboa.

Este projeto é um sistema de gestão de vacinas em C, desenvolvido individualmente para a disciplina de IAED. Permite gerir lotes de vacinas, inoculações de utentes e simular o avanço do tempo, cumprindo requisitos rigorosos de memória e entrada/saída.

## Funcionalidades
- Registo e gestão de lotes de vacinas
- Aplicação de doses a utentes
- Listagem, remoção e consulta de vacinas e inoculações
- Simulação do avanço do tempo
- Mensagens de erro em português e inglês (argumento `pt`)

## Tecnologias
- C (GCC recomendado)
- Makefile (para testes automáticos)

## Como começar
1. Compile o projeto com:
   ```sh
   gcc -O3 -Wall -Wextra -Werror -Wno-unused-result -o proj *.c
   ```
2. (Opcional) Descompacte os testes públicos:
   ```sh
   unzip public-tests.zip
   cd public-tests
   ```
3. Execute todos os testes com:
   ```sh
   make
   ```
   O Makefile irá compilar, correr e comparar os outputs, mostrando quais passaram ou falharam.

## Utilização
- Execute o programa:
  ```sh
  ./proj < test.in > test.myout
  diff test.myout test.out
  ```
- Para mensagens de erro em português:
  ```sh
  ./proj pt < test.in > test.myout
  ```

## Estrutura do Projeto
- `.c` e `.h` — Lógica principal e estruturas de dados
- `public-tests/` — Casos de teste públicos e Makefile para testes automáticos
- `debugging.md` — Dicas de depuração
- `guidelines.md` — Boas práticas de programação

## Notas
- Não utilize variáveis globais, `goto`, `extern` ou `qsort`
- Apenas bibliotecas padrão: `stdio.h`, `stdlib.h`, 

## Testes
- Passou todos os testes públicos
- Passou todos os testes privados

## Autor
- Aires Nélio Chichava

## Licença
Este projeto destina-se apenas a fins educativos.



