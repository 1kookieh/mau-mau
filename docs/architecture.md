# Arquitetura

## Visão geral

```
Entrada (stdin)
     │
     ▼
  ┌───────┐
  │ main  │  — lê N, J e as 104 cartas por partida
  └───┬───┘
      ▼
  ┌───────┐
  │ Game  │  — laço da partida, laço da rodada, eliminação
  └───┬───┘
      │
 ┌────┴──────────────────┐
 ▼                       ▼
┌──────────────┐   ┌─────────────────┐
│ Stack<Card>  │   │   PlayerList    │  lista circular duplamente
│ monte / lixo │   │   de jogadores  │  encadeada
└──────────────┘   └─────────┬───────┘
                             ▼
                         ┌────────┐
                         │ Player │   mão + id + pontuação
                         └───┬────┘
                             ▼
                         ┌────────┐
                         │  Card  │   parsing, match, ordenação
                         └────────┘
```

## Módulos

| Módulo       | Arquivo                  | Responsabilidade                                                  |
|--------------|--------------------------|-------------------------------------------------------------------|
| `Card`       | `include/Card.hpp`       | Codificação, parsing, regra de match e ordenação com desempate.   |
| `Stack<T>`   | `include/Stack.hpp`      | Pilha LIFO própria usada por ambas as pilhas do jogo.             |
| `Player`     | `include/Player.hpp`     | Gestão da mão, pontuação e escolha da melhor carta legal.         |
| `PlayerList` | `include/PlayerList.hpp` | Lista circular duplamente encadeada com sentido e remoção O(1).   |
| `Game`       | `include/Game.hpp`       | Orquestração de partida/rodada, efeitos especiais, eliminação.    |
| `main`       | `src/main.cpp`           | Somente I/O — nada de lógica de jogo.                             |

## Lista circular duplamente encadeada

Cada `Node` guarda `Player* player`, `Node* prev` e `Node* next`. Uma
flag `forward_` controla o sentido da travessia sem mexer nos ponteiros —
o efeito da Dama simplesmente inverte a flag em **O(1)**.

```
        ┌─→[J1]⇄[J2]⇄[J3]⇄[J4]←┐
        └───────────────────────┘
```

As operações centrais são todas **O(1)**:

| Método            | O que faz                                                        |
|-------------------|------------------------------------------------------------------|
| `append`          | Insere antes de `current_`, preservando a circularidade.         |
| `current`         | Jogador no cursor.                                               |
| `advance`         | Avança um nó no sentido atual.                                   |
| `reverse`         | Inverte a flag de sentido.                                       |
| `peek_next`       | Jogador um passo à frente no sentido atual.                      |
| `peek_previous`   | Jogador um passo atrás no sentido atual.                         |
| `remove_current`  | Desconecta o nó atual e move o cursor para o próximo no sentido. |

## Pilhas para as montanhas de cartas

Duas instâncias de `Stack<Card>` modelam o monte de compra e o lixo de
descarte:

- Monte: `push` deposita uma carta no topo, `pop` retira para distribuir
  ou comprar.
- Lixo: `push` quando uma carta é jogada; `top` é a única carta visível
  para os outros jogadores.

A pilha **não** é um wrapper sobre `std::stack` — é um arranjo dinâmico
escrito à mão com crescimento manual (`::operator new`, placement-new,
destruidores explícitos). Isso atende ao requisito acadêmico e rende uma
discussão limpa em entrevista sobre como os contêineres padrão
funcionam por baixo dos panos.

## Fluxo de uma partida

```
run_match(J, baralho)
│
├── monta survivors = [ Player(1), Player(2), …, Player(J) ]
│
└── enquanto survivors.size() > 1
    │
    ├── reseta pilhas + distribui 5 cartas para cada sobrevivente
    ├── play_round()                  # até alguém zerar a mão
    └── elimina o de maior pontuação
                                       (empate → menor id)

→ devolve o id do último sobrevivente
```

## Fluxo de uma rodada

```
repita:
    p = players.current()

    se p.mão.vazia:       retorne p       # rodada encerrada
    se idle_turns ≥ J:    retorne p       # travão contra deadlock

    topo = discard.top() se discard não está vazio, senão ∅

    escolhida = p.pick_best(topo)

    se escolhida:
        discard.push(escolhida); p.mão.remove(escolhida)
        idle_turns = 0
        apply_effect(escolhida)
    senão:
        reconstrói monte se vazio
        se monte vazio: idle_turns++; advance(); continue

        comprada = draw.pop()
        se legal(comprada, topo):
            discard.push(comprada); idle_turns = 0; apply_effect(comprada)
        senão:
            p.mão.add(comprada); idle_turns++; advance()
```

## Efeitos das cartas especiais

Depois que uma carta é jogada com sucesso, o handler correspondente é
acionado:

| Carta         | Efeito                                                              |
|---------------|---------------------------------------------------------------------|
| **A — Ás**    | `advance()` → `advance()` (próximo perde a vez)                     |
| **G — Sete**  | `advance()`; força compra de 2; `advance()` novamente               |
| **I — Nove**  | Força compra de 3 no `peek_previous()`; `advance()` normal          |
| **L — Dama**  | `reverse()`; `advance()` no novo sentido                            |
| Outras        | `advance()` simples                                                 |

`force_draw` usa a mesma lógica de rebuild-se-vazio que qualquer outra
compra.

## Reconstrução do monte

Enunciado: *"um novo monte será formado empilhando cada carta
desempilhada do lixo, exceto o topo do lixo"*.

Implementação em `rebuild_draw_pile_if_needed`:

1. Guarda o topo atual do lixo.
2. Faz `pop` repetido no lixo e `push` no monte — a semântica LIFO já
   inverte a ordem.
3. Empurra o topo guardado de volta no lixo.

Complexidade: **O(n)** em relação às cartas reaproveitadas.

## Tratamento de erros

- `Card::parse` lança `std::invalid_argument` para tokens malformados.
- `Game::run_match` valida `J ∈ [2, 10]` e `|deck| == 104`.
- `main` captura `std::exception`, imprime mensagem legível e sai com
  status 1.
- O travão contra deadlock em `play_round` garante término em entradas
  patológicas, sem loop infinito.

## Modelo de memória

- Os `Player` pertencem exclusivamente ao vetor
  `std::vector<std::unique_ptr<Player>>` dentro de `Game::run_match`.
- `PlayerList` guarda apenas `Player*` observadores — nunca libera a
  memória dos jogadores.
- `Stack<T>` possui seu próprio armazenamento via `::operator new`
  liberado no destrutor; a regra dos cinco está implementada por
  completo (cópia/movimento + atribuição).
- Nenhuma posse compartilhada em lugar nenhum; nenhum `new/delete`
  solto fora de `Stack<T>` e da gestão interna de nós da `PlayerList`.
