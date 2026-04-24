# Demonstração

Este documento resume como apresentar o `mau-mau` de forma objetiva para recrutadores ou Tech Leads.

## Fluxo de execução

```bash
mkdir build
cd build
cmake ..
cmake --build .
./mau_mau < ../samples/sample_input.txt
```

No Windows, o executável pode ser gerado em uma subpasta do build dependendo do gerador do CMake.

## Saída esperada

```text
Vencedor da partida 1: Jogador 2.
```

Use a saída real gerada localmente como referência final, porque ela depende do conteúdo completo de `samples/sample_input.txt`.

## O que demonstrar

- `Stack<T>` implementa comportamento LIFO sem `std::stack`.
- `PlayerList` mantém jogadores em uma lista circular duplamente encadeada.
- `Game` concentra as regras da simulação.
- `tests/` valida parsing de cartas, estruturas de dados e partida completa.
- `CMakeLists.txt` permite build reprodutível e integração com CI.

## Pontos bons para entrevista

- Por que a lista circular facilita avançar, voltar e inverter sentido.
- Como a pilha própria cresce e trata pilha vazia.
- Como as cartas especiais alteram o fluxo da partida.
- Como os testes reduzem regressões em regras de jogo.
