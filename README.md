# Gestão de Equipamentos — LP (1.º ano)

Aplicação de consola em **C** para gerir os equipamentos informáticos de uma organização: quem os usa, em que estado estão e que manutenções tiveram. Projeto da unidade curricular de **Linguagens de Programação** (1.º ano).

## Funcionalidades

- **Equipamentos:** criar, editar e apagar. Cada um tem descrição, categoria (impressora, portátil, monitor, router, …), data de aquisição e estado (operacional, em manutenção, não operacional, para reciclagem). Só se pode apagar equipamento marcado para reciclagem.
- **Utilizadores:** criar, editar, ativar/desativar e remover. Um utilizador com equipamentos atribuídos não é apagado, passa a inativo.
- **Atribuição:** ligar e desligar equipamentos de utilizadores. Um utilizador inativo não pode receber equipamento e um equipamento posto para reciclagem perde o utilizador automaticamente.
- **Manutenções:** registar manutenções (atualização de software, técnica, substituição de hardware) e ver o histórico de cada equipamento ordenado por data.
- **Listagens e pesquisa:** todos os equipamentos, os que não têm utilizador, os que estão para reciclagem, e pesquisa por número ou por data de aquisição.
- **Persistência:** os dados ficam guardados em ficheiros binários (`userfile.bin`, `eqfile.bin`) e são carregados quando o programa arranca.

## Detalhes técnicos

- Arrays dinâmicos com `realloc`, que crescem conforme é preciso (incluindo o histórico de manutenções de cada equipamento).
- Validação de todo o input: intervalos numéricos, texto não vazio, datas reais (anos bissextos incluídos), sem datas futuras, e manutenções sempre posteriores à aquisição.
- Ficheiros binários com um número de identificação ("magic number") e verificação de cada leitura: um ficheiro corrompido ou de outra versão é detetado e o programa arranca vazio em vez de falhar.
- IDs únicos que nunca são reutilizados, mesmo depois de apagar registos.
- Código documentado com **Doxygen** (a documentação gerada está em `Doc/html`).

## Estrutura

```
├── Doxyfile                  configuração do Doxygen
├── Doc/html/                 documentação gerada (abrir index.html)
└── LP_8230256_Final/
    ├── include/              headers (.h)
    ├── src/                  código (.c)
    ├── Makefile
    └── nbproject/            projeto NetBeans
```

| Módulo | Responsabilidade |
|---|---|
| `main.c` | Arranque: carrega os dados, mostra o menu e guarda ao sair |
| `menus.c` | Menus da aplicação |
| `equipments.c` | Equipamentos, manutenções, atribuição a utilizadores e ficheiro de equipamentos |
| `users.c` | Utilizadores e ficheiro de utilizadores |
| `list.c` | Listagens e histórico |
| `search.c` | Pesquisas |
| `input.c` | Leitura e validação do input, datas e memória |

## Como compilar e executar

**Com o NetBeans:** abrir a pasta `LP_8230256_Final` como projeto e carregar em *Run*.

**Com o gcc** (dentro da pasta `LP_8230256_Final`):

```bash
gcc -std=c99 -Wall -Wextra -Iinclude src/*.c -o gestao_equipamentos
./gestao_equipamentos
```

## Documentação

A documentação do código está em `Doc/html/index.html`. Para a gerar de novo, com o [Doxygen](https://www.doxygen.nl) instalado, correr na raiz do repositório:

```bash
doxygen Doxyfile
```
