# 📚 Algoritmos e Estruturas de Dados

Repositório destinado ao armazenamento de códigos-fonte, projetos e atividades desenvolvidos durante a disciplina de **Algoritmos e Estruturas de Dados**.

Os projetos são desenvolvidos na linguagem C e têm como objetivo aplicar, na prática, os conceitos de programação, organização de dados e estruturas de dados estudados ao longo da disciplina.

## 👥 Autores

Este repositório e seus projetos foram desenvolvidos em dupla por:

- **Anderson Silva dos Santos Dantas** — Matrícula: 20250019895
- **Alessandro Henrique Ramos** — Matrícula: 20250020009

## 📁 Estrutura do Repositório

O repositório está organizado da seguinte forma:

```text
ufma-algoritmo-e-estrutura-de-dados/
│
├── .vscode/       # Configurações do ambiente de desenvolvimento
├── crud/          # Projeto CRUD - P1
├── tad/           # Projeto TAD - P2
├── exercícios/    # Exercícios e atividades da disciplina
│
├── .editorconfig  # Padronização do código
└── README.md      # Documentação do repositório
```

## 📝 Projetos Desenvolvidos

### 1. CRUD — Primeira Avaliação (P1)

O projeto da primeira avaliação consiste no desenvolvimento de uma aplicação em C que implementa as quatro operações fundamentais de manipulação de dados, conhecidas pela sigla CRUD:

- **Create (Criar):** Adicionar novos registros.
- **Read (Ler):** Consultar e listar registros existentes.
- **Update (Atualizar):** Modificar registros cadastrados.
- **Delete (Excluir):** Remover registros.

O objetivo é aplicar os conceitos de programação e manipulação de dados na construção de um sistema funcional executado pelo terminal.

**Diretório:** `crud/`

### 2. TAD — Segunda Avaliação (P2)

O projeto da segunda avaliação consiste no desenvolvimento de um **Tipo Abstrato de Dados (TAD) para avaliação de uma cafeteria**, implementado na linguagem C.

A aplicação permite cadastrar e gerenciar avaliações realizadas pelos usuários, armazenando o nome do avaliador e sua respectiva nota, que varia de 1 a 5.

As principais funcionalidades são:

- **Adicionar:** Cadastrar uma nova avaliação.
- **Mostrar:** Exibir todas as avaliações cadastradas.
- **Buscar:** Localizar avaliações pelo nome do avaliador.
- **Atualizar:** Modificar o nome e a nota de uma avaliação existente.
- **Remover:** Excluir uma avaliação cadastrada.
- **Relatório:** Apresentar a quantidade de avaliações, a média das notas, a distribuição dos votos por nota e os valores máximo e mínimo.

O projeto utiliza uma **lista simplesmente encadeada** para armazenar e organizar dinamicamente as avaliações, aplicando conceitos de alocação dinâmica de memória, estruturas autorreferenciadas, ponteiros e operações sobre listas.

**Diretório:** `tad/`

## 📖 Exercícios e Atividades

O diretório `exercícios/` reúne códigos e atividades práticas desenvolvidos durante as aulas, com o propósito de exercitar os conceitos abordados na disciplina.

## 🛠️ Tecnologias e Ferramentas

- **Linguagem de programação:** C.
- **Compilador:** GCC.
- **Ambiente de desenvolvimento:** Visual Studio Code.
- **Controle de versão:** Git e GitHub.

## 🚀 Como executar os projetos

Para executar os programas localmente, é necessário possuir um compilador C, como o GCC, instalado na máquina.

### 1. Clonar o repositório

```bash
git clone https://github.com/aleessandrohr/ufma-algoritmo-e-estrutura-de-dados.git
```

### 2. Acessar o diretório do projeto desejado

Para a P1:

```bash
cd ufma-algoritmo-e-estrutura-de-dados/crud
```

Para a P2:

```bash
cd ufma-algoritmo-e-estrutura-de-dados/tad
```

### 3. Compilar o programa

Utilize o GCC, substituindo `arquivo.c` pelo nome do arquivo-fonte desejado:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 arquivo.c -o programa
```

### 4. Executar

No Linux:

```bash
./programa
```

No Windows:

```bash
programa.exe
```

---

**Universidade Federal do Maranhão (UFMA)**  
**Disciplina:** Algoritmos e Estruturas de Dados  
**Repositório acadêmico — Projetos P1 e P2**
