# Notas para recrutadores

Um passeio curto pelo projeto: o que ele prova, o que olhar primeiro e o
que perguntar em uma entrevista técnica.

## O que o projeto demonstra

- **Estruturas de dados implementadas do zero** — uma pilha baseada em
  arranjo dinâmico (`Stack<T>`) com gestão manual de memória e uma
  lista circular duplamente encadeada (`PlayerList`) com
  reversão/peek/remoção em O(1).
- **Modelagem orientada a objetos** com classes de responsabilidade
  única (`Card`, `Player`, `PlayerList`, `Game`, `Stack`).
- **Simulação baseada em regras** incluindo efeitos de cartas especiais
  (Ás pula, Sete +2, Nove -3, Dama inverte) e um laço de jogo
  não-trivial.
- **Arquitetura modular** — I/O vive só em `main.cpp`; o motor é puro e
  testável.
- **Código testável** — harness de testes sem dependências; cada tipo
  público tem uma suíte; testes ponta-a-ponta de partida.
- **Manutenibilidade** — registro de decisões para cada ambiguidade do
  enunciado original, sem conhecimento tribal escondido no código.
- **Pronto para GitHub** — README, CHANGELOG, CONTRIBUTING, LICENSE,
  templates de issue e PR, GitHub Actions.
- **Versionamento** — [SemVer](https://semver.org/lang/pt-BR/) +
  [Conventional Commits](https://www.conventionalcommits.org/pt-br/).

## O que olhar primeiro

1. **[`include/PlayerList.hpp`](../include/PlayerList.hpp)** —
   a estrutura exigida pelo enunciado, feita de forma limpa.
2. **[`include/Stack.hpp`](../include/Stack.hpp)** —
   pilha com memória manual e a regra dos cinco.
3. **[`src/Game.cpp`](../src/Game.cpp)** —
   laço do jogo e efeitos das cartas especiais.
4. **[`docs/decisions.md`](decisions.md)** —
   cada ambiguidade do enunciado transformada em decisão explícita.
5. **[`tests/`](../tests)** —
   o harness sem dependências e as suítes.

## Bons tópicos para entrevista

- **Por que lista circular duplamente encadeada?** `advance` em O(1),
  reversão em O(1) (só uma flag de sentido), remoção em O(1) na
  eliminação e peek no anterior em O(1) para o efeito do Nove — tudo
  cai de graça da estrutura de dados.
- **Complexidade do `Player::pick_best`.** Varredura em O(h) com "melhor
  até agora"; h é no máximo o tamanho da mão, limitado por 104.
- **Como funciona o desempate?** `Card::is_better_than` compara valores
  primeiro; em caso de empate, compara prioridade de naipe (menor
  número = maior prioridade: paus > copas > espada > ouro).
- **Reconstrução do monte.** Fazer `pop` no lixo já produz a ordem
  reversa pedida no enunciado; o código só empurra cada carta no monte
  depois de guardar o topo do lixo.
- **Modelagem dos efeitos especiais.** Cada efeito é uma funçãozinha
  que atua no estado compartilhado do `Round`. O dispatch é um `if`
  simples sobre o caractere de valor — fácil de estender.
- **Tratamento de deadlock.** Uma rodada pode travar se as duas pilhas
  se esgotarem. Um contador `idle_turns` em `play_round` quebra depois
  de uma volta completa da mesa e deixa a eliminação normal decidir.
- **Posse e segurança de memória.** `unique_ptr<Player>` em `survivors`
  torna a partida livre de vazamentos mesmo se `play_round` lançar.
  `Stack<T>` implementa a regra dos cinco explicitamente.
- **Trade-offs escolhidos.** Por que reutilizar as 104 cartas entre
  rodadas da mesma partida. Por que menor id como desempate. Por que
  começar com o lixo vazio.

## Possíveis extensões que valem mencionar

- Modo `--verbose` com log de cada turno.
- Exportação JSON / CSV da linha do tempo da partida.
- Flags de variação de regra (`--plus-four`, `--stacking-sevens`, …).
- Análise estática no CI (`clang-tidy`, `cppcheck`).
- Relatório de cobertura.
- Benchmark: `Stack<T>` própria vs `std::stack<T>`.
- UI de terminal simples para acompanhar uma partida interativamente.

## Números rápidos

- **Linguagem:** C++17, somente biblioteca padrão.
- **Build:** CMake ≥ 3.15. Pronto para sanitizers.
- **Tamanho:** ~600 linhas de implementação, ~200 linhas de testes,
  zero dependências externas.
- **Testes:** quatro suítes, dezenas de asserções, todas passando.
