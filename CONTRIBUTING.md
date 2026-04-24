# Como contribuir

Obrigado pelo interesse! Este é principalmente um projeto de portfólio,
então a régua é **clareza e qualidade**, não volume de features.

## Ambiente de desenvolvimento

Requisitos:
- Compilador C++17 (GCC ≥ 9, Clang ≥ 10, MSVC ≥ 19.2)
- CMake ≥ 3.15

```bash
git clone https://github.com/USUARIO/mau-mau.git
cd mau-mau
mkdir build && cd build
cmake ..
cmake --build .
ctest --output-on-failure
```

## Rodando os testes

```bash
cd build
./mau_mau_tests              # binário direto
ctest --output-on-failure    # via CTest
```

Build com sanitizers (GCC/Clang):

```bash
cmake -DENABLE_SANITIZERS=ON -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .
./mau_mau_tests
```

## Estilo de código

- **C++17**, sem bibliotecas externas no caminho quente.
- Prefira RAII, `const` em todo lugar, referências em vez de ponteiros
  nas APIs.
- Cabeçalhos públicos em `include/`, implementações em `src/`.
- Comentários devem explicar **o porquê**, não o quê.
- Nomes em inglês no código, `snake_case` para locais/funções,
  `CamelCase` para tipos.

## Mensagens de commit

Siga [Conventional Commits](https://www.conventionalcommits.org/pt-br/):

| Tipo       | Uso                                               |
|------------|---------------------------------------------------|
| `feat`     | nova funcionalidade visível ao usuário            |
| `fix`      | correção de bug                                   |
| `refactor` | mudança estrutural sem alterar comportamento      |
| `test`     | adição ou alteração somente de testes             |
| `docs`     | somente documentação                              |
| `chore`    | ferramental, metadados, build                     |
| `perf`     | melhoria somente de performance                   |

Exemplos:
```
feat: adiciona modo verbose na CLI
fix: evita deadlock quando ambas as pilhas se esgotam
docs: descreve a regra de reconstrução do monte
```

## Abrindo issues

Use os templates em `.github/ISSUE_TEMPLATE/`:
- **Bug report** — passos para reproduzir, esperado vs. observado.
- **Feature request** — motivação, proposta, alternativas.

## Pull requests

- Mantenha o PR focado — uma mudança lógica por PR.
- Inclua ou atualize testes para qualquer mudança de comportamento.
- Garanta que o `ctest` está verde antes de pedir revisão.
- Atualize o `CHANGELOG.md` sob `## [Unreleased]` se a mudança for
  visível ao usuário.
- O template do PR guia o restante do checklist.

## Segurança

Não abra issues públicas para vulnerabilidades. Envie um e-mail direto
ao mantenedor.
