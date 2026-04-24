# 🍰 QuizGame
## Sistema de Quiz Interativo em C

[![C](https://img.shields.io/badge/C-11%2B-A8B9CC?style=flat&logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))
[![License](https://img.shields.io/badge/License-Academic-blue?style=flat)](LICENSE)

> **Projeto Final em linguagem C ATEC TPSI-CAS-0725**
>
> Sistema de quiz interativo com perguntas de escolha múltipla, gestão de jogadores e ranking. Projeto desenvolvido em linguagem C segundo os requisitos definidos pelo professor.

---

## 📋 Índice

- [Funcionalidades](#-funcionalidades)
- [Arquitetura](#-arquitetura)
- [Stack-Tecnológico](#️-stack-tecnológico)
- [Dados](#-dados)
- [Operações](#-operações)
- [Setup](#-setup)
- [Desenvolvimento](#-desenvolvimento)
- [Estrutura do Projeto](#-estrutura-do-projeto)
- [Contribuição](#-contribuição)
- [Licença](#-licença)

---

## ✨ Funcionalidades

### 🎮 Quiz Interativo

- **Identificação do Jogador** — Nickname de 3 letras antes de iniciar
- **Perguntas de Escolha Múltipla** — 3 opções por pergunta
- **Sistema de Dificuldade** — Fácil (10 pts), Médio (20 pts), Difícil (30 pts)
- **20 Perguntas por Jogo** — selectionadas aleatoriamente
- **Verificação Automática** — Resposta correta/errada instantânea
- **Pontuação Final** — Pontos acumulados durante o jogo

### 🏆 Ranking

- **Top 10 Jogadores** — Ranking persistente
- **Ordenação Automática** — Por pontuação decrescente
- **Atualização Dinâmica** — Novo ranking após cada jogo

### 📝 Gestão de Perguntas

- **Adicionar Perguntas** — Criar nova pergunta com 3 opções
- **Definir Correta** — Indicar qual opção é a resposta correta
- **Definir Dificuldade** — Nível fácil, médio ou difícil
- **Importação TXT** — Carregar perguntas de ficheiro .txt
- **Ver Perguntas** — Listar todas as perguntas existentes
- **Apagar Perguntas** — Remover perguntas uma a uma

### 💾 Persistência

- **Perguntas em .bin** — Guardar/carregar perguntas em binário
- **Ranking em .bin** — Guardar/carregar ranking em binário
- **Estado Mantido** — Dados preservados entre execuções

---

## 🏗️ Arquitetura

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                        APLICAÇÃO CONSOLE (C)                                │
│                         Quiz Interativo                                     │
└───────────────────────────────────┬─────────────────────────────────────────┘
                                    │
                    ┌───────────────┼───────────────┐
                    ▼               ▼               ▼
             ┌──────────┐   ┌──────────┐   ┌──────────┐
             │  Quiz    │   │Ranking   │   │Perguntas │
             │  Game    │   │ (Top 10) │   │ (500)    │
             └──────────┘   └──────────┘   └──────────┘
                    │               │               │
                    └───────────────┼───────────────┘
                                    ▼
             ┌────────────────────────────────────────────────────────────┐
             │                    FICHEIROS BINÁRIOS                      │
             │  ├── perguntas.bin                                         │
             │  └── ranking.bin                                           │
             └────────────────────────────────────────────────────────────┘
```

### Estrutura de Dados

| Estrutura | Campos | Descrição |
|-----------|--------|-----------|
| `struct Pergunta` | texto, opcoes[3], correta, dificuldade | Pergunta do quiz |
| `struct Jogador` | nome[4], pontuacao | Jogador no ranking |

---

## 🛠️ Stack Tecnológico

| Tecnologia | Versão | Finalidade |
|------------|--------|------------|
| **C** | C11+ | Linguagem de programação |
| **stdio.h** | - | Input/output padrão |
| **stdlib.h** | - | Funções utilitárias |
| **string.h** | - | Manipulação de strings |
| **time.h** | - | Geração de números aleatórios |
| **fread/fwrite** | - | leitura/escrita binária |

---

## 💾 Dados

### Estrutura de Ficheiros

```
perguntas.bin
├── totalPerguntas (int)
└── perguntas[] (struct Pergunta)
```

```
ranking.bin
├── totalRanking (int)
└── ranking[] (struct Jogador)
```

### Layout do Ficheiro TXT (Importação)

```
Linha 1: Texto da pergunta
Linha 2: Texto da Opção 1
Linha 3: Texto da Opção 2
Linha 4: Texto da Opção 3
Linha 5: Número da opção correta (1, 2 ou 3)
Linha 6: Nível de dificuldade (1=Fácil, 2=Médio, 3=Difícil)
```

---

## 🎮 Operações

### Menu Principal

| Opção | Descrição |
|-------|-----------|
| 1 | **Jogar** — Iniciar novo quiz |
| 2 | **Ver Ranking** — Mostrar top 10 |
| 3 | **Adicionar Pergunta** — Criar nova pergunta |
| 4 | **Ver Perguntas** — Listar todas |
| 5 | **Apagar Pergunta** — Remover uma pergunta |
| 6 | **Importar TXT** — Carregar de perguntas.txt |
| 0 | **Sair** — Terminar aplicação |

### Sistema de Pontuação

| Dificuldade | Pontos por Resposta Correta |
|------------|----------------------------|
| Fácil | **10 pontos** |
| Médio | **20 pontos** |
| Difícil | **30 pontos** |

### Validação de Inputs

- **Nickname** — Exatamente 3 letras (maiúsculas automaticamente)
- **Opções de-menu** — Valores dentro do intervalo válido
- **Respostas** — Apenas 1, 2 ou 3

---

## 🚀 Setup

### Pré-requisitos

- **Compilador C** (GCC, MinGW, clang, etc.)
- **Sistema operativo** Windows/macOS/Linux

### Compilação (Windows - MinGW)

```bash
gcc main.c -o QuizGame.exe
```

### Compilação (Linux/macOS)

```bash
gcc main.c -o QuizGame
```

### Execução

```bash
# Windows
QuizGame.exe

# Linux/macOS
./QuizGame
```

### Ficheiros Gerados

Ao executar, a aplicação cria automaticamente:
- `perguntas.bin` — Guardar perguntas
- `ranking.bin` — Guardar ranking

---

## 💻 Desenvolvimento

### Regras de Código

```
✔ Structs: struct Pergunta, struct Jogador
✔ Naming: camelCase com underscore
✔ Funções: verbos + contexto (mostrarMenu, lerInt)
✔ Constantes: MAX_ prefixo (MAX_PERGUNTAS, MAX_OPCOES)
✔ Arrays: limites definidos por macros
```

### Padrão de Leitura/Gravação Binária

```c
// Leitura
FILE *f = fopen("ficheiro.bin", "rb");
fread(&variavel, sizeof(tipo), 1, f);
fclose(f);

// Escrita
FILE *f = fopen("ficheiro.bin", "wb");
fwrite(&variavel, sizeof(tipo), 1, f);
fclose(f);
```

### Variáveis Globais

```c
#define MAX_PERGUNTAS 500
#define MAX_OPCOES 3
#define MAX_TEXTO_PERGUNTA 128
#define MAX_TEXTO_OPCAO 64
#define MAX_NOME 4
#define MAX_RANKING 10

struct Pergunta perguntas[MAX_PERGUNTAS];
int totalPerguntas = 0;
struct Jogador ranking[MAX_RANKING];
int totalRanking = 0;
```

---

## 📁 Estrutura do Projeto

```
QuizGame/
│
├── main.c                      # Código fonte principal
├── CMakeLists.txt             # Configuração CMake
├── perguntas.txt              # Ficheiro de importação (exemplo)
│
├── perguntas.bin              # Perguntas guardadas (gerado)
├── ranking.bin               # Ranking guardado (gerado)
│
└── cmake-build-debug/        # Diretório de build (CMake)
    ├── QuizGame.exe          # Executável
    └── ...
```

---

## 🤝 Contribuição

1. Fork o repositório
2. Criar branch (`git checkout -b feature/nova-funcionalidade`)
3. Commit das alterações (`git commit -m 'Adicionar nova funcionalidade'`)
4. Push para o branch (`git push origin feature/nova-funcionalidade`)
5. Abrir Pull Request

### Convenções de Código

- Comentar funções no início
- Usar `const` quando apropriado
- Validar todos os inputs do utilizador
- Verificar ponteiros de FILE após fopen

---

## 📄 Licença

Projeto académico desenvolvido para **ATEC TPSI-CAS-0725** — Curso de Especialização Tecnológica em Técnicas e Programação de Sistemas de Informação.

---

<div align="center">

**Made with 🍰 for QuizGame**

[![C](https://img.shields.io/badge/C-11%2B-A8B9CC?style=flat&logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))

</div>