# Ynix Recomp PS4 & PS5

Recompilador estático modular em **C++20** para binários e pacotes do PlayStation 4 (Orbis OS) e PlayStation 5 (Prospero OS / ELF64 x86-64), convertendo código de máquina em código-fonte C++20 nativo de PC vinculado a um *runtime* HLE.

> **Alvo atual:** *Limbo* para PS4 (`CUSA01664`); PS5 está fora do foco ativo. O executável atualizado foi gerado e compilado em `games/build/standalone/Limbo/build/Limbo.exe` (58.973.559 bytes) e monta `data.pak`. CTest passou 6/6. As Metas 281 e 282 corrigiram OR de memória no alocador e flags de `ADD RCX, 32` em `0x19965C`; a cobertura é 98,923% (613.906/620.590 instruções) e há 132/547 NIDs resolvidos. A execução registra 190 chamadas HLE, zero syscalls desconhecidas e zero saltos indiretos sem alvo, mas segue sem janela/primeiro frame. O rastreamento agora aponta para a busca da árvore em `sub_2ed090`; a Meta 283 investiga a marca de nó sentinela em `+0x19`. Veja [Progresso do Limbo](docs/PROGRESS.md) e [Metas](metas/README.md).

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

# Medir cobertura do Limbo e semear um alvo guest descoberto nos logs
.\build\ps4recomp.exe --coverage work/limbo/eboot.bin --seed 0x192D00
.\build\ps4recomp.exe work/limbo/eboot.bin -o games/build/standalone/Limbo --name Limbo --seed 0x192D00
```

## Documentação e Metas
* [Índice Central da Documentação](docs/README.md) — Arquitetura, PKG/SFO, Lifter x86-64 e Runtime Orbis OS.
* [Progresso do Limbo](docs/PROGRESS.md) — Barra de progresso, marcos e evidências do alvo PS4 atual.
* [Metas do Projeto](metas/README.md) — Acompanhamento das metas com arquivos `INFO` e `STATUS`.
