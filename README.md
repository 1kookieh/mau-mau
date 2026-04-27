# Simulador de Mau-mau

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C.svg?style=flat&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/17)
[![CMake](https://img.shields.io/badge/build-CMake%20%E2%89%A53.15-064F8C.svg?style=flat&logo=cmake&logoColor=white)](https://cmake.org/)
[![CI](https://github.com/1kookieh/mau-mau/actions/workflows/cpp-ci.yml/badge.svg)](https://github.com/1kookieh/mau-mau/actions/workflows/cpp-ci.yml)
[![Testes](https://img.shields.io/badge/testes-passando-brightgreen.svg)](tests)
[![Licença: MIT](https://img.shields.io/badge/licen%C3%A7a-MIT-green.svg)](LICENSE)
[![Versão](https://img.shields.io/badge/vers%C3%A3o-v1.0.0-blue.svg)](CHANGELOG.md)

Simulação em **C++17** do jogo Mau-mau, construída em cima de duas
estruturas de dados escritas à mão: uma **pilha própria** usada tanto
pelo monte de compra quanto pelo lixo de descarte, e uma **lista
circular duplamente encadeada** para os jogadores ativos.

O projeto começou como exercício acadêmico (*Estrutura de Dados I*,
PUC-GO — Prof. Alexandre Ribeiro) e foi reestruturado aqui como
repositório de portfólio, com documentação completa, testes e CI.

## Resumo para recrutadores

Este projeto demonstra fundamentos de programação que aparecem com frequência em entrevistas técnicas: estruturas de dados implementadas manualmente, modelagem orientada a objetos, simulação de regras, testes automatizados e build reprodutível com CMake.

Pontos técnicos principais:

- C++17 com separação entre headers e implementações;
- pilha dinâmica própria, sem `std::stack`;
- lista circular duplamente encadeada para controlar jogadores;
- motor de jogo separado da entrada/saída;
- testes unitários sem dependências externas;
- CI com GitHub Actions.

## Por que este projeto importa tecnicamente

Para recrutadores e Tech Leads, este projeto demonstra fundamentos que aparecem em entrevistas técnicas: estruturas de dados, invariantes, simulação baseada em regras, separação entre headers e implementações, build com CMake e testes automatizados sem dependências pesadas.

---

## Sumário

1. [Resumo do problema](#resumo-do-problema)
2. [Objetivo](#objetivo)
3. [Por que este projeto importa tecnicamente](#por-que-este-projeto-importa-tecnicamente)
4. [Estruturas de dados](#estruturas-de-dados)
5. [Regras do jogo](#regras-do-jogo)
6. [Demonstração rápida](#demonstração-rápida)
7. [Como compilar](#como-compilar)
8. [Como executar](#como-executar)
9. [Como rodar os testes](#como-rodar-os-testes)
10. [Estrutura de pastas](#estrutura-de-pastas)
11. [Arquitetura](#arquitetura)
12. [Principais decisões técnicas](#principais-decisões-técnicas)
13. [Complexidade](#complexidade)
14. [O que o projeto demonstra](#o-que-o-projeto-demonstra)
15. [O que aprendi](#o-que-aprendi)
16. [Melhorias futuras](#melhorias-futuras)
17. [Como contribuir](#como-contribuir)
18. [Licença](#licença)

---

## Resumo do problema

Simular `N` partidas de Mau-mau. Em cada partida, recebe-se o número de
jogadores `J` (2 a 10) e **104 cartas já embaralhadas** (dois baralhos).
Os jogadores jogam rodadas até restar apenas um — esse é o vencedor.

**Saída** (exatamente neste formato):

```
Vencedor da partida X: Jogador Y.
```

## Objetivo

- Exercitar **estruturas de dados próprias** — sem `std::stack`, sem
  `std::list`.
- Exercitar **modelagem de uma simulação baseada em regras** com código
  legível.
- Entregar um **repositório com cara de portfólio** — testes,
  documentação, CI, versionamento semântico.

## Estruturas de dados

| Estrutura                                   | Papel                                    |
|---------------------------------------------|------------------------------------------|
| `Stack<T>` — escrita à mão                  | Monte de compra e lixo de descarte       |
| `PlayerList` — lista circular duplamente encadeada | Jogadores ativos em cada rodada   |
| `std::vector<Card>`                         | Mão de cada jogador (ordem é irrelevante)|

## Regras do jogo

- 2 a 10 jogadores, **104 cartas** (dois baralhos).
- A cada rodada são distribuídas 5 cartas por jogador.
- O jogador descarta uma carta de **mesmo valor ou mesmo naipe** da
  carta no topo do lixo.
- Se não tem carta válida → compra uma, tenta jogar; se não puder,
  passa a vez.
- Cartas especiais:
  - **Ás (A)** — o próximo jogador perde a vez.
  - **Sete (G)** — o próximo jogador compra 2 cartas e perde a vez.
  - **Nove (I)** — o jogador anterior compra 3 cartas.
  - **Dama (L)** — inverte o sentido do jogo.
- Monte vazio → reconstruído a partir do lixo (o topo permanece).
- A rodada termina quando algum jogador zera a mão.
- O jogador com maior pontuação na mão é eliminado. Desempate: menor
  id.
- A partida termina quando resta um único jogador.

## Demonstração rápida

**Entrada** (`samples/sample_input.txt`):

```
1
2
A0 B0 C0 ... (104 cartas)
```

**Saída**:

```
Vencedor da partida 1: Jogador 2.
```

Codificação da carta: dois caracteres. Valor `A..M` → 1..13
(Ás, 2..10, Valete, Dama, Rei). Naipe `0..3` →
paus, copas, espada, ouro.

Veja também [docs/demo.md](docs/demo.md) para um roteiro curto de demonstração em entrevista.

## Como compilar

Requer **C++17** e **CMake ≥ 3.15**.

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

### Build opcional com sanitizers (GCC/Clang)

```bash
cmake -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
```

## Como executar

```bash
./mau_mau < ../samples/sample_input.txt
```

## Como rodar os testes

```bash
cd build
ctest --output-on-failure
# ou diretamente
./mau_mau_tests
```

A bateria de testes é mínima e sem dependências externas (cabeçalho
único em `tests/test_utils.hpp`). As suítes cobrem:

- `Card`: parsing, matching e ordenação com desempate.
- `Stack<T>`: comportamento LIFO, crescimento, exceção em pilha vazia.
- `PlayerList`: travessia circular, inversão de sentido, peek, remoção.
- `Game`: partida completa ponta-a-ponta, pontuação e validação de
  entrada.

## Estrutura de pastas

```
mau-mau/
├── CMakeLists.txt
├── README.md
├── CHANGELOG.md
├── CONTRIBUTING.md
├── LICENSE
├── .gitignore
├── include/              # Cabeçalhos públicos
│   ├── Card.hpp
│   ├── Game.hpp
│   ├── Player.hpp
│   ├── PlayerList.hpp
│   └── Stack.hpp
├── src/                  # Implementações
│   ├── Card.cpp
│   ├── Game.cpp
│   ├── Player.cpp
│   ├── PlayerList.cpp
│   └── main.cpp
├── tests/                # Testes unitários sem dependências
│   ├── test_card.cpp
│   ├── test_game.cpp
│   ├── test_main.cpp
│   ├── test_player_list.cpp
│   ├── test_stack.cpp
│   └── test_utils.hpp
├── samples/
│   └── sample_input.txt
├── docs/
│   ├── architecture.md
│   ├── decisions.md
│   ├── git-history.md
│   └── recruiter-notes.md
└── .github/
    ├── workflows/cpp-ci.yml
    ├── ISSUE_TEMPLATE/
    │   ├── bug_report.md
    │   └── feature_request.md
    └── pull_request_template.md
```

## Arquitetura

```
     Entrada (stdin)
          │
          ▼
       ┌───────┐
       │ main  │   lê N, J e as 104 cartas por partida
       └───┬───┘
           ▼
       ┌───────┐
       │ Game  │   laços de partida, rodada e eliminação
       └───┬───┘
     ┌─────┴─────────────────┐
     ▼                       ▼
┌────────────┐        ┌────────────────┐
│ Stack<Card>│ × 2    │   PlayerList   │  lista circular duplamente
│ monte/lixo │        │  de jogadores  │  encadeada
└────────────┘        └────────┬───────┘
                               ▼
                          ┌────────┐
                          │ Player │  mão + pontuação + melhor carta
                          └───┬────┘
                              ▼
                          ┌────────┐
                          │  Card  │  parse, match, ordenação
                          └────────┘
```

Detalhes completos em [docs/architecture.md](docs/architecture.md).

## Principais decisões técnicas

Toda ambiguidade do enunciado está registrada em
[docs/decisions.md](docs/decisions.md). Destaques:

- O lixo **começa vazio** em cada rodada (o primeiro jogador pode jogar
  qualquer carta).
- **Sete** pune **e** pula a vez; **Nove** pune o anterior sem roubar a
  vez dele.
- **Dama** inverte o sentido e em seguida passa a vez normalmente.
- Carta comprada é jogada imediatamente **se for válida**, caso
  contrário vai para a mão.
- Desempate na eliminação: **menor id de jogador** (determinístico).
- Guarda contra deadlock: a rodada encerra de forma limpa após uma
  volta completa sem ninguém jogar.

## Complexidade

| Operação                                     | Custo              |
|----------------------------------------------|--------------------|
| `Stack::push` / `pop` / `top`                | amortizado **O(1)**|
| `PlayerList::advance` / `reverse` / `peek`   | **O(1)**           |
| `PlayerList::remove_current`                 | **O(1)**           |
| `Player::pick_best`                          | **O(h)** — h ≤ 104 |
| Uma rodada                                   | **O(T · h)**       |

## O que o projeto demonstra

- **Estruturas de dados implementadas do zero** — pilha com gestão
  manual de memória e lista circular duplamente encadeada com
  reversão/peek/remoção em O(1).
- **Modelagem orientada a objetos** com classes de responsabilidade
  única (`Card`, `Player`, `PlayerList`, `Game`, `Stack`).
- **Arquitetura modular** — `main` só faz I/O; o motor do jogo é puro.
- **Simulação baseada em regras** incluindo efeitos especiais e um laço
  de jogo não-trivial.
- **Código testável** — harness sem dependências, cobertura de cada
  tipo público, testes ponta-a-ponta.
- **Documentação profissional** — README, arquitetura, decisões, notas
  para recrutadores, CHANGELOG, CONTRIBUTING.
- **Versionamento** — [SemVer](https://semver.org/) +
  [Conventional Commits](https://www.conventionalcommits.org/).

## O que aprendi

- Escolher **exatamente** a estrutura de dados certa para cada
  subproblema — a lista circular duplamente encadeada elimina toda uma
  classe de casos de borda que existiria com índices em vetores.
- Escrever uma `Stack<T>` dinâmica honesta usando `::operator new` +
  placement-new, com política de crescimento e ordem de destruição
  corretas.
- Isolar I/O da lógica, tornando o motor trivialmente testável sem um
  framework pesado.
- Registrar cada regra ambígua como uma **decisão explícita** em vez de
  esconder o critério no meio do código.

## Melhorias futuras

- Modo `--verbose` com log de cada turno.
- Exportação do histórico da partida (JSON / CSV).
- Flag para variações de regra (`--classic`, `--plus-four`, …).
- CLI amigável com parser de argumentos.
- Estatísticas da partida: duração média, carta mais jogada, etc.
- Relatório de cobertura via `gcov`/`lcov`.
- Análise estática no CI (`clang-tidy`, `cppcheck`).
- Matriz de build no GitHub Actions (GCC / Clang / MSVC).
- `Dockerfile` para execução reprodutível.
- Benchmark: `Stack<T>` própria vs `std::stack<T>`.
- Interface gráfica ou de terminal simples.

## Como contribuir

Leia o [CONTRIBUTING.md](CONTRIBUTING.md).

## Licença

[MIT](LICENSE).
