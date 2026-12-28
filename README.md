# Ynix Recomp PS4 & PS5

Recompilador estático modular em **C++20** para binários e pacotes do PlayStation 4 (Orbis OS) e PlayStation 5 (Prospero OS / ELF64 x86-64), convertendo código de máquina em código-fonte C++20 nativo de PC vinculado a um *runtime* HLE.

> **Alvo atual:** *Limbo* para PS4 (`CUSA01664`); PS5 está fora do foco ativo. A saída canônica é `games/build/standalone/Limbo/build/Limbo.exe`. CTest raiz passou 6/6; a build canônica terminou com código 0. Cobertura do SELF: 99,6024% (609.272/611.704 instruções), 149/547 NIDs resolvidos. As Metas 376–378 corrigiram a recursão de mutex, o binding HLE de `malloc` e a reentrada que falhava em `guest_pc=0x318c5`. O runtime ficou ativo por 20 segundos, sem erro registrado; GDB mostrou `0x516e28=0x2802520` e `0x515260=0` durante `sub_47210`. A Meta 379 investiga esse estado. Ainda não há primeiro frame confirmado. Veja [Progresso do Limbo](docs/PROGRESS.md) e [Metas](metas/README.md).

## Estrutura Modular

```text
├── CMakeLists.txt
├── include/
│   ├── pkg/        # Parser e extrator nativo de arquivos PS4 .pkg (CNT)
│   ├── loader/     # Carregador ELF64/SELF e resolvedor de NIDs do Orbis OS
│   ├── lifter/     # Decodificador e lifter x86-64 (System V AMD64 ABI)
│   ├── emitter/    # Gerador de projeto C++20 nativo
│   └── runtime/    # Contexto de CPU, memória virtual e stubs HLE do Orbis OS
├── src/
│   ├── pkg/        # Implementação do módulo PKG
│   ├── loader/     # Implementação do módulo Loader
│   ├── lifter/     # Implementação do módulo Lifter
│   ├── emitter/    # Implementação do módulo Emitter
│   ├── runtime/    # Implementação do módulo Runtime
│   └── cli/        # Executável ps4recomp
├── tools/          # Diagnóstico e comparação de cobertura/ELF
└── tests/
    ├── test_e2e_pipeline.cpp
    ├── test_pkg.cpp
    ├── test_recomp.cpp
    ├── test_runtime_av.cpp
    └── test_vfs_pak.cpp
```

## Como Compilar e Testar

```powershell
cmake -B build -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=g++
cmake --build build
ctest --test-dir build --output-on-failure
```

## Uso da CLI (`ps4recomp`)

```powershell
# Inspecionar um pacote PS4 (.pkg)
./build/ps4recomp --pkg-info jogo.pkg

# Extrair entradas de um pacote PS4 (.pkg) para um diretório
./build/ps4recomp --pkg-extract ./extraido jogo.pkg

# Recompilar diretamente a partir de um .pkg para C++20 nativo
./build/ps4recomp --pkg-recomp jogo.pkg -o ./saida_nativa

# Inspecionar cabeçalhos, segmentos e NIDs de um ELF64/SELF
./build/ps4recomp --inspect eboot.elf

# Recompilar um ELF64 para um projeto C++20 nativo
./build/ps4recomp eboot.elf -o ./saida_nativa

# Medir cobertura do Limbo
.\build\ps4recomp.exe --coverage work/limbo/eboot.bin

# Regenerar e compilar a única build canônica do Limbo (seeds validadas vêm do manifesto)
python tools/ynix_query.py build limbo --generate --jobs 3

# Consultas e execução do Limbo (o alias ps4 nas ferramentas é Vampire Survivors)
python tools/ynix_query.py status limbo
python tools/ynix_query.py inspect limbo 0x1bb133 --lines 20
python tools/ynix_query.py run limbo --seconds 15
```

## Documentação e Metas
Estado atual do Limbo: build canônica concluída; runtime ultrapassou `_is_signal_return` e para em `msync` (`tZY4+SZNFhA`, `0x6287F8`), em investigação na Meta 368. Ainda não há primeiro frame. Consulte [Progresso do Limbo](docs/PROGRESS.md).

* [Índice Central da Documentação](docs/README.md) — Arquitetura, PKG/SFO, Lifter x86-64 e Runtime Orbis OS.
* [Progresso do Limbo](docs/PROGRESS.md) — Barra de progresso, marcos e evidências do alvo PS4 atual.
* [Metas do Projeto](metas/README.md) — Acompanhamento das metas com arquivos `INFO` e `STATUS`.
