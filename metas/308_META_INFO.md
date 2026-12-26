# Meta 308 — Alvo explícito do Limbo nas ferramentas

## Objetivo
Adicionar o Limbo como alvo explícito nas consultas e comandos de execução para que `run limbo`, `status limbo` e consultas ao C++ gerado usem `CUSA01664`, sem selecionar o Vampire Survivors pelo alias genérico `ps4`.

## Evidência atual
- `tools/ynix_tools.py::game_path("ps4")` aponta para `CUSA47783_Vampire_Survivors`.
- `tools/ynix_query.py` associa `ps4` ao build do Vampire Survivors e `run ps4` inicia esse executável.
- O Limbo tem SELF em `work/limbo/eboot.bin`, projeto CMake em `games/build/standalone/Limbo` e executável em `games/build/standalone/Limbo/build/Limbo.exe`.
- Uma chamada anterior ao comando genérico `run ps4` iniciou o alvo Vampire Survivors por engano; o log desse alvo foi atualizado. Nenhum código do jogo foi alterado nessa execução.
- O alvo `limbo` aparece em `paths`, usa os arquivos CMake ativos do projeto Limbo, tem `status` próprio e consultas `function`/`inspect` sobre o C++ gerado. `inspect limbo` não trata o SELF como ELF plano.
- `python tools/ynix_query.py build limbo` retornou 0. `run limbo --seconds 15` montou `data.pak`, reproduziu `0x1bb133`, gravou stdout em `runtime-console.log` e stderr em `runtime-error-console.log`, sem esperar ENTER.
- A suíte de ferramentas passou 7/7 e CTest passou 6/6; cobertura do SELF permanece em 99,5989% (609.291/611.745 instruções) e 145/547 NIDs resolvidos.
- A cópia histórica `games/build/standalone/Limbo/Limbo.exe` (54.297.456 bytes, 25/12) falhou antes do callback, em outro endereço inválido. Ela foi removida; resta somente `games/build/standalone/Limbo/build/Limbo.exe`.

## Escopo
Adicionar o nome `limbo` aos caminhos e operações de build, execução, status e consultas do C++ gerado. Manter `ps4` e `ps5` associados aos alvos existentes. Usar o diretório do projeto Limbo como working directory para que `data.pak` seja montado.

## Critérios de conclusão
- `paths` informa os caminhos distintos para PS4, PS5 e Limbo.
- `run limbo` inicia exclusivamente `games/build/standalone/Limbo/build/Limbo.exe` no diretório do Limbo.
- `status limbo`, `function limbo` e `inspect limbo` consultam os artefatos do Limbo.
- Testes de ferramentas e CTest passam; `run limbo` reproduz o log real do alvo.
- A meta e o uso seguro dos comandos ficam documentados e publicados.
