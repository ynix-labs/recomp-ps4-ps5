# Ynix Recomp PS4 & PS5

Recompilador estático modular em **C++20** para binários e pacotes do PlayStation 4 (Orbis OS) e PlayStation 5 (Prospero OS / ELF64 x86-64), convertendo código de máquina em código-fonte C++20 nativo de PC vinculado a um *runtime* HLE.

> **Alvo atual:** *Limbo* para PS4 (`CUSA01664`); PS5 está fora do foco ativo. O executável canônico é `games/build/standalone/Limbo/build/Limbo.exe`. A janela abre e três buffers VideoOut são registrados, mas ainda não há primeiro frame: zero submits GNM e zero flips. O parser guest reporta `shaderBinarySize 624` contra `Program size 8720`; a Meta 392 identificou o registro 1352 de `limbo_boot.pkgps4` como origem do buffer, e a Meta 393 investiga a divergência. A Meta 394 corrigiu a leitura de `limbo_runtime.pkgps4` no VFS, sem alterar o erro do shader. CTest mais recente: 6/6; build canônica: código 0. Veja [Progresso do Limbo](docs/PROGRESS.md) e [Metas](metas/README.md).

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
Estado atual do Limbo: a janela nativa abre e registra três buffers de vídeo. A correção MOVZX/SIB removeu o erro do parser; o runtime agora para em `Unresolved CallMemDisp` em `0x1B92D0`, destino `0x1B9580`. Ainda sem primeiro frame. A única build do jogo fica em [Limbo.exe](games/build/standalone/Limbo/build/Limbo.exe); `build/` na raiz é do recompilador/testes. Consulte [Progresso do Limbo](docs/PROGRESS.md). O limpador está em [cleanup_limbo_builds.ps1](tools/cleanup_limbo_builds.ps1) e o atalho foi criado na Área de Trabalho.

* [Índice Central da Documentação](docs/README.md) — Arquitetura, PKG/SFO, Lifter x86-64 e Runtime Orbis OS.
* [Progresso do Limbo](docs/PROGRESS.md) — Barra de progresso, marcos e evidências do alvo PS4 atual.
* [Metas do Projeto](metas/README.md) — Acompanhamento das metas com arquivos `INFO` e `STATUS`.
