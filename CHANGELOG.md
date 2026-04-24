# Changelog

Todas as alterações relevantes deste projeto são documentadas neste
arquivo.

O formato segue [Keep a Changelog](https://keepachangelog.com/pt-BR/1.1.0/),
e o projeto adota [Versionamento Semântico](https://semver.org/lang/pt-BR/).

## [1.0.0] - 2026-04-24

### Adicionado
- Simulação inicial do jogo Mau-mau em C++17.
- Lista circular duplamente encadeada para os jogadores ativos
  (implementação própria, sem `std::list`).
- Pilha própria baseada em arranjo dinâmico usada pelo monte de compra
  (*monte*) e pelo lixo de descarte (*lixo*).
- Modelo de `Card` com parsing de valor/naipe e ordenação com
  desempate.
- Modelo de `Player` com gestão de mão e escolha da melhor carta legal.
- Efeitos de cartas especiais: Ás (pula), Sete (+2), Nove (-3
  anterior), Dama (inverte o sentido).
- Reconstrução do monte a partir do lixo, preservando o topo.
- Eliminação de rodada pela maior pontuação de mão, com desempate
  determinístico.
- Guarda contra deadlock, evitando loops infinitos em rodadas
  patológicas.
- Entrada e saída compatíveis com a especificação acadêmica original.
- Harness de testes unitários sem dependências externas.
- Testes para `Card`, `Stack<T>`, `PlayerList` e partida completa.
- Entrada de exemplo em `samples/`.
- Documentação: README, arquitetura, registro de decisões, notas para
  recrutadores e histórico ideal de commits.
- Workflow do GitHub Actions com build + testes em cada push e pull
  request.
- Templates de issue e pull request.
- Licença MIT.

### Alterado
- Propriedade dos jogadores migrada para `std::unique_ptr<Player>`
  para evitar vazamentos em caminhos de exceção.
- Warnings de compilador mais rigorosos (`-Wshadow`, `-Wconversion`,
  `/permissive-`).
- Build opcional com ASan + UBSan via `-DENABLE_SANITIZERS=ON`.

### Corrigido
- Caso de borda em que a rodada poderia entrar em deadlock se ambas as
  pilhas se esgotassem sem jogadas legais restantes.
- Limpeza de mão entre rodadas, antes baseada em referência
  auto-invalidante, substituída por método explícito
  `Player::clear_hand()`.
- Remoção de código morto (`Game::deal`, `Game::draw_one`,
  `Round::owned`) que poderia vazar memória se alguma vez fosse
  religado.

[1.0.0]: https://github.com/USUARIO/mau-mau/releases/tag/v1.0.0
