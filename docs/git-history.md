# Histórico ideal de commits

O repositório foi construído em commits pequenos e revisáveis seguindo o
padrão [Conventional Commits](https://www.conventionalcommits.org/pt-br/),
para que o próprio histórico funcione como linha do tempo do projeto.

## Sequência recomendada

```text
chore: initialize project structure
chore: configure CMake build system
feat: add card model and parsing logic
feat: implement stack structure for draw and discard piles
feat: implement circular doubly linked player list
feat: add player model and hand management
feat: implement Mau-mau round simulation
feat: add special card effects (Ace, Seven, Nine, Queen)
feat: implement deck rebuilding logic
feat: add player elimination flow
test: add card parsing and comparison tests
test: add stack behavior tests
test: add circular list tests
test: add game rule tests
docs: add detailed README
docs: add architecture documentation
docs: add technical decisions document
docs: add recruiter notes
chore: add GitHub Actions workflow, issue and PR templates
chore: prepare release v1.0.0
```

> As mensagens ficam em inglês por convenção — Conventional Commits é um
> padrão internacional. O conteúdo do commit (o diff) é o que importa
> para quem estiver lendo.

## Criando a release

```bash
# Um commit por passo lógico:
git add include/Card.hpp src/Card.cpp
git commit -m "feat: add card model and parsing logic"

# Repita para cada bullet acima…

# Quando o projeto estiver completo, crie a tag v1.0.0:
git tag -a v1.0.0 -m "Release version 1.0.0"

# Publique tudo:
git push origin main
git push origin v1.0.0
```

## Por que isso importa

- Recrutadores abrem o histórico e enxergam **o que foi construído, em
  que ordem**, com mensagens de significado claro.
- Cada commit é **auto-contido** e poderia ser revertido com segurança.
- Tags marcam pontos estáveis e publicáveis no tempo.
- Conventional Commits habilitam ferramentas futuras (geração
  automática de changelog, automação de release) sem esforço adicional.

## Convenção das mensagens

| Prefixo    | Significado                                      |
|------------|--------------------------------------------------|
| `feat`     | nova funcionalidade                              |
| `fix`      | correção de bug                                  |
| `refactor` | mudança estrutural sem alterar comportamento    |
| `test`     | adição ou alteração somente de testes           |
| `docs`     | apenas documentação                             |
| `chore`    | ferramental, metadados, build                   |
| `perf`     | melhoria somente de performance                 |

Corpo (opcional) explica o **porquê**. O rodapé pode referenciar
issues.
