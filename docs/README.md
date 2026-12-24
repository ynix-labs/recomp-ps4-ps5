# Documentação — Ynix Recomp PS4 & PS5

Bem-vindo ao índice central da documentação do **Ynix Recomp PS4 & PS5** (foco inicial no PS4, com expansão planejada para PS5 após validação completa). Todas as especificações técnicas, guias de módulos e metas do projeto estão interligadas a partir daqui.

[Ferramentas de diagnóstico](../tools/README.md) para triagem e validação rápida dos ELF.

## Documentos Técnicos (`docs/`)

| Documento | Descrição |
| :--- | :--- |
| [Arquitetura Modular](ARCHITECTURE.md) | Visão geral dos módulos (`pkg`, `loader`, `lifter`, `emitter`, `runtime`, `cli`) e fluxo de dados |
| [Formato PKG & SFO](PKG_AND_SFO.md) | Especificação nativa de pacotes PS4 `.pkg` (CNT), tabela de entradas e `param.sfo` |
| [Lifter x86-64 & Emissor C++](LIFTER_AND_EMITTER.md) | Decodificação System V AMD64, descoberta multi-função e geração de C++20 |
| [Runtime Orbis OS HLE](ORBIS_RUNTIME.md) | `CpuContext`, `MemorySpace`, threading, logs/telemetria e stubs HLE |
| [GPU, PM4 & Shaders SPIR-V](GPU_AND_SHADERS.md) | `Pm4Parser`, `VideoOutDevice`, `GcnShaderDecoder` e `SpirvEmitter` |
| [Empacotamento & VFS Nativo](PACKAGING_AND_VFS.md) | Estrutura `<Jogo>.exe` + `data.pak` compactado/protegido lido via VFS |
| [Smoke Test Cross-Gen](CROSSGEN_SMOKE_TEST.md) | Auditoria comparativa de *Vampire Survivors* (PS4 vs. PS5) |
| [Referências Técnicas Salvas](references/README.md) | Repositório local de documentações externas, specs e tabelas úteis |

## Metas do Projeto (`metas/`)

* [Índice de Metas](../metas/README.md)
  * **Meta 01** — [Info](../metas/01_META_INFO.md) | [Status](../metas/01_META_STATUS.md) *(Fundação Modular, PKG/SFO & Loader ELF64)*
  * **Meta 02** — [Info](../metas/02_META_INFO.md) | [Status](../metas/02_META_STATUS.md) *(Lifter x86-64, CFG Multi-Função & Emissor C++20)*
  * **Meta 03** — [Info](../metas/03_META_INFO.md) | [Status](../metas/03_META_STATUS.md) *(SSE/AVX, Jump Tables & Expansão Orbis OS)*
  * **Meta 04** — [Info](../metas/04_META_INFO.md) | [Status](../metas/04_META_STATUS.md) *(Backend Gráfico Vulkan GNM/GNMX & Input/Áudio)*
  * **Meta 05** — [Info](../metas/05_META_INFO.md) | [Status](../metas/05_META_STATUS.md) *(Empacotamento Criptografado `.pak` & VFS Nativo)*
  * **Meta 06** — [Info](../metas/06_META_INFO.md) | [Status](../metas/06_META_STATUS.md) *(Parser PFS Nativo & Extração Direta de `.pkg` Reais)*
  * **Meta 07** — [Info](../metas/07_META_INFO.md) | [Status](../metas/07_META_STATUS.md) *(Módulos Dinâmicos `.prx`/`.sprx` & Realocações ELF64)*
  * **Meta 08** — [Info](../metas/08_META_INFO.md) | [Status](../metas/08_META_STATUS.md) *(Pipeline Unificado `.exe` + `data.pak` Criptografado)*
  * **Meta 09** — [Info](../metas/09_META_INFO.md) | [Status](../metas/09_META_STATUS.md) *(Parser Completo de SELF & Segmentos Comerciais do PS4)*
  * **Meta 10** — [Info](../metas/10_META_INFO.md) | [Status](../metas/10_META_STATUS.md) *(Decodificação x86-64 Avançada: `imul`, Shifts, Bitwise & SIB)*
  * **Meta 11** — [Info](../metas/11_META_INFO.md) | [Status](../metas/11_META_STATUS.md) *(Registradores de Contexto GPU PM4 & Memória Gráfica)*
  * **Meta 12** — [Info](../metas/12_META_INFO.md) | [Status](../metas/12_META_STATUS.md) *(Decodificador de Shaders GCN/PSSL & Emissão SPIR-V)*
  * **Meta 13** — [Info](../metas/13_META_INFO.md) | [Status](../metas/13_META_STATUS.md) *(Primitivas de Threading & Sincronização Orbis OS)*
  * **Meta 14** — [Info](../metas/14_META_INFO.md) | [Status](../metas/14_META_STATUS.md) *(Sistema de Logs, Diagnóstico & Perfilamento do Runtime)*
  * **Meta 15** — [Info](../metas/15_META_INFO.md) | [Status](../metas/15_META_STATUS.md) *(Modo Dev no VFS & Threads Reais `scePthreadCreate`)*
  * **Meta 16** — [Info](../metas/16_META_INFO.md) | [Status](../metas/16_META_STATUS.md) *(Tradução Real de Instruções GCN → SPIR-V)*
  * **Meta 17** — [Info](../metas/17_META_INFO.md) | [Status](../metas/17_META_STATUS.md) *(Tabela de Saltos & Blocos Básicos no Lifter)*
  * **Meta 18** — [Info](../metas/18_META_INFO.md) | [Status](../metas/18_META_STATUS.md) *(Resolução de Jump Tables & Dados `.rodata` no Lifter)*
  * **Meta 19** — [Info](../metas/19_META_INFO.md) | [Status](../metas/19_META_STATUS.md) *(Chamadas `call [rip+disp32]` GOT/PLT & Stubs Orbis OS)*
  * **Meta 20** — [Info](../metas/20_META_INFO.md) | [Status](../metas/20_META_STATUS.md) *(Diagnóstico de Cobertura na CLI `--coverage`)*
  * **Meta 21** — [Info](../metas/21_META_INFO.md) | [Status](../metas/21_META_STATUS.md) *(Descompactação Deflate/Zlib Nativa para Segmentos SELF)*
  * **Meta 22** — [Info](../metas/22_META_INFO.md) | [Status](../metas/22_META_STATUS.md) *(Endereçamento de Pilha `lea [rsp/rbp+disp]` & Lifter)*
  * **Meta 23** — [Info](../metas/23_META_INFO.md) | [Status](../metas/23_META_STATUS.md) *(Despacho de Funções em `scePthreadCreate`)*
  * **Meta 24** — [Info](../metas/24_META_INFO.md) | [Status](../metas/24_META_STATUS.md) *(Despacho Dinâmico em `call reg` via Tabela de Funções)*
  * **Meta 25** — [Info](../metas/25_META_INFO.md) | [Status](../metas/25_META_STATUS.md) *(Semântica de 32 bits & Flags `CF`)*
  * **Meta 26** — [Info](../metas/26_META_INFO.md) | [Status](../metas/26_META_STATUS.md) *(Suporte a `movzx` / `movsx` & Extensões de Sinal/Zero)*
  * **Meta 27** — [Info](../metas/27_META_INFO.md) | [Status](../metas/27_META_STATUS.md) *(Despacho de `syscall` Orbis OS & `sceKernelClockGettime`)*
  * **Meta 28** — [Info](../metas/28_META_INFO.md) | [Status](../metas/28_META_STATUS.md) *(Alocador de Heap `malloc`/`free`/`calloc`/`realloc`)*
  * **Meta 29** — [Info](../metas/29_META_INFO.md) | [Status](../metas/29_META_STATUS.md) *(Funções `libc` Essenciais `memcpy`/`memset`/`memcmp`/`strcmp`)*
  * **Meta 30** — [Info](../metas/30_META_INFO.md) | [Status](../metas/30_META_STATUS.md) *(Operações de String x86-64 `rep movsb`/`rep stosb` no Lifter)*
  * **Meta 31** — [Info](../metas/31_META_INFO.md) | [Status](../metas/31_META_STATUS.md) *(Sistema de Arquivos Orbis OS `sceKernelOpen`/`Read`/`Lseek`/`Close`/`Stat`)*
  * **Meta 32** — [Info](../metas/32_META_INFO.md) | [Status](../metas/32_META_STATUS.md) *(Carregamento de Módulos PRX / SPRX `sceKernelLoadStartModule`/`Dlsym`)*
  * **Meta 33** — [Info](../metas/33_META_INFO.md) | [Status](../metas/33_META_STATUS.md) *(Salto Indireto `jmp [rip + disp32]` e Thunks PLT/GOT no Lifter)*
  * **Meta 34** — [Info](../metas/34_META_INFO.md) | [Status](../metas/34_META_STATUS.md) *(Cobertura do Lifter & Smoke Test E2E Multi-Função)*
  * **Meta 35** — [Info](../metas/35_META_INFO.md) | [Status](../metas/35_META_STATUS.md) *(Instruções Condicionais `cmovcc` e `setcc` x86-64 no Lifter)*
  * **Meta 36** — [Info](../metas/36_META_INFO.md) | [Status](../metas/36_META_STATUS.md) *(Endereçamento SIB `[base + index*scale + disp]` no Lifter)*
  * **Meta 37** — [Info](../metas/37_META_INFO.md) | [Status](../metas/37_META_STATUS.md) *(Sistema de SaveData Orbis OS `libSceSaveData`)*
  * **Meta 38** — [Info](../metas/38_META_INFO.md) | [Status](../metas/38_META_STATUS.md) *(Operações Unárias e Extensão de Sinal `neg`/`not`/`inc`/`dec`/`cdq`/`cqo`)*
  * **Meta 39** — [Info](../metas/39_META_INFO.md) | [Status](../metas/39_META_STATUS.md) *(Divisão Inteira x86-64 `div` e `idiv` no Lifter)*
  * **Meta 40** — [Info](../metas/40_META_INFO.md) | [Status](../metas/40_META_STATUS.md) *(Conversões SSE2 `cvtsi2ss`/`cvtsi2sd`/`cvttss2si`/`cvttsd2si`)*
  * **Meta 41** — [Info](../metas/41_META_INFO.md) | [Status](../metas/41_META_STATUS.md) *(Extração e Análise Real do `Limbo.pkg` para `games/build/standalone`)*
  * **Meta 42** — [Info](../metas/42_META_INFO.md) | [Status](../metas/42_META_STATUS.md) *(PFS Assinado/Criptografado `dinodeS32` + EKPFS/AES-XTS)*
  * **Meta 43** — [Info](../metas/43_META_INFO.md) | [Status](../metas/43_META_STATUS.md) *(`--passcode` e Montagem de `pfs_image.dat` Interno)*
  * **Meta 44** — [Info](../metas/44_META_INFO.md) | [Status](../metas/44_META_STATUS.md) *(Janela Nativa Win32 + Vulkan Swapchain no `GpuBackend`)*
  * **Meta 45** — [Info](../metas/45_META_INFO.md) | [Status](../metas/45_META_STATUS.md) *(Backend de Áudio Nativo `AudioOutDevice` no `orbis_runtime`)*
  * **Meta 46** — [Info](../metas/46_META_INFO.md) | [Status](../metas/46_META_STATUS.md) *(Entrada de Controle Nativa `PadDevice` + Teclado Win32)*
  * **Meta 47** — [Info](../metas/47_META_INFO.md) | [Status](../metas/47_META_STATUS.md) *(Instruções de Bit Scan x86-64 `bsf` / `bsr` / `bt` no Lifter)*
  * **Meta 48** — [Info](../metas/48_META_INFO.md) | [Status](../metas/48_META_STATUS.md) *(`bswap` e Contagem de Bits `popcnt` / `lzcnt` / `tzcnt`)*
  * **Meta 49** — [Info](../metas/49_META_INFO.md) | [Status](../metas/49_META_STATUS.md) *(Operações Atômicas e Troca `xchg` / `cmpxchg` / `lock`)*
  * **Meta 50** — [Info](../metas/50_META_INFO.md) | [Status](../metas/50_META_STATUS.md) *(Comparação Escalar SSE/SSE2 `ucomiss` / `ucomisd` / `comiss`)*
  * **Meta 51** — [Info](../metas/51_META_INFO.md) | [Status](../metas/51_META_STATUS.md) *(Aritmética Double SSE2 `subsd`/`mulsd`/`divsd` e `movd`/`movq`)*
  * **Meta 52** — [Info](../metas/52_META_INFO.md) | [Status](../metas/52_META_STATUS.md) *(Conversões & Raiz SSE2 `cvtss2sd`/`cvtsd2ss`/`sqrtss`/`sqrtsd`)*
  * **Meta 53** — [Info](../metas/53_META_INFO.md) | [Status](../metas/53_META_STATUS.md) *(Carga/Armazenamento SSE2 em Memória `movss`/`movsd [base+disp]`)*
  * **Meta 54** — [Info](../metas/54_META_INFO.md) | [Status](../metas/54_META_STATUS.md) *(Carga/Armazenamento Vetorial 128-bit `movaps`/`movups`/`movdqa`/`movdqu`)*
  * **Meta 55** — [Info](../metas/55_META_INFO.md) | [Status](../metas/55_META_STATUS.md) *(Vetores SSE Empacotados `addps`/`subps`/`mulps`/`divps`/`andps`/`orps`)*
  * **Meta 56** — [Info](../metas/56_META_INFO.md) | [Status](../metas/56_META_STATUS.md) *(Embaralhamento Vetorial SSE/SSE2 `shufps` / `pshufd`)*
  * **Meta 57** — [Info](../metas/57_META_INFO.md) | [Status](../metas/57_META_STATUS.md) *(Mínimo e Máximo SSE/SSE2 `minss`/`maxss`/`minsd`/`maxsd`/`minps`/`maxps`)*
  * **Meta 58** — [Info](../metas/58_META_INFO.md) | [Status](../metas/58_META_STATUS.md) *(Acesso de Memória 8-bit e 16-bit `0x88`/`0x8A`/`movzx [base+disp]`)*
  * **Meta 59** — [Info](../metas/59_META_INFO.md) | [Status](../metas/59_META_STATUS.md) *(Largura Explícita 32-bit em Memória `mov r32, [mem]` / `mov [mem], r32`)*
  * **Meta 60** — [Info](../metas/60_META_INFO.md) | [Status](../metas/60_META_STATUS.md) *(ALU e Comparação com Memória `add`/`sub`/`cmp [base+disp]`)*
  * **Meta 61** — [Info](../metas/61_META_INFO.md) | [Status](../metas/61_META_STATUS.md) *(Escrita Imediata em Memória `mov [base+disp], imm32` `0xC7 /0`)*
  * **Meta 62** — [Info](../metas/62_META_INFO.md) | [Status](../metas/62_META_STATUS.md) *(Pilha com Memória `push [base+disp]` / `pop [base+disp]`)*
  * **Meta 63** — [Info](../metas/63_META_INFO.md) | [Status](../metas/63_META_STATUS.md) *(Chamadas/Saltos de Vtable `call [reg+disp]` / `jmp [reg+disp]`)*
  * **Meta 64** — [Info](../metas/64_META_INFO.md) | [Status](../metas/64_META_STATUS.md) *(Rotação de Bits `rol` / `ror` no Lifter)*
  * **Meta 65** — [Info](../metas/65_META_INFO.md) | [Status](../metas/65_META_STATUS.md) *(Deslocamentos e Rotações por `CL` `0xD3` no Lifter — Concluída)*
  * **Meta 66** — [Info](../metas/66_META_INFO.md) | [Status](../metas/66_META_STATUS.md) *(Multiplicação 128-bit `0xF7 /4 /5` e `shld`/`shrd` no Lifter — Concluída)*
  * **Meta 67** — [Info](../metas/67_META_INFO.md) | [Status](../metas/67_META_STATUS.md) *(`cbw`/`cwde`/`cdqe` `0x98` e `adc`/`sbb` no Lifter — Concluída)*
  * **Meta 68** — [Info](../metas/68_META_INFO.md) | [Status](../metas/68_META_STATUS.md) *(ALU/TEST em Memória `[base+disp], imm` `0x81`/`0x83`, `0xF7 /0` — Concluída)*
  * **Meta 69** — [Info](../metas/69_META_INFO.md) | [Status](../metas/69_META_STATUS.md) *(Operações 8-bit `0xC6 /0`, `0xF6 /0`, `0x80` no Lifter — Concluída)*
  * **Meta 70** — [Info](../metas/70_META_INFO.md) | [Status](../metas/70_META_STATUS.md) *(`xadd` `0x0F 0xC1` e `movd` 32-bit no Lifter — Concluída)*
  * **Meta 71** — [Info](../metas/71_META_INFO.md) | [Status](../metas/71_META_STATUS.md) *(`cmpxchg` `0x0F 0xB1` e `xchg` `0x87` em Memória — Concluída)*
  * **Meta 72** — [Info](../metas/72_META_INFO.md) | [Status](../metas/72_META_STATUS.md) *(`inc`/`dec` `0xFF /0 /1` e `not`/`neg` `0xF7 /2 /3` em Memória — Concluída)*
  * **Meta 73** — [Info](../metas/73_META_INFO.md) | [Status](../metas/73_META_STATUS.md) *(Deslocamentos e Rotações em Memória `[base+disp]` `0xC1`/`0xD1`/`0xD3` — Concluída)*
  * **Meta 74** — [Info](../metas/74_META_INFO.md) | [Status](../metas/74_META_STATUS.md) *(Operações SSE2 Escalares `ss`/`sd` com Memória `[base+disp]` — Concluída)*
  * **Meta 75** — [Info](../metas/75_META_INFO.md) | [Status](../metas/75_META_STATUS.md) *(`ucomiss`/`ucomisd`, `cvtsi2ss`/`sd` e `sqrtss`/`sd` com Memória — Concluída)*
  * **Meta 76** — [Info](../metas/76_META_INFO.md) | [Status](../metas/76_META_STATUS.md) *(Operações SSE2 Vetoriais `addps`/`mulps`/`xorps`/`pxor` com Memória — Concluída)*
  * **Meta 77** — [Info](../metas/77_META_INFO.md) | [Status](../metas/77_META_STATUS.md) *(Operações SSE2 Vetoriais `pd` `addpd`/`mulpd`/`movapd` — Concluída)*
  * **Meta 78** — [Info](../metas/78_META_INFO.md) | [Status](../metas/78_META_STATUS.md) *(Operações SSE2 Inteiras `paddd`/`psubd`/`paddq`/`pand`/`por` — Concluída)*
  * **Meta 79** — [Info](../metas/79_META_INFO.md) | [Status](../metas/79_META_STATUS.md) *(Deslocamentos e Comparações SSE2 `pslld`/`psllq`/`pcmpeqd` — Concluída)*
  * **Meta 80** — [Info](../metas/80_META_INFO.md) | [Status](../metas/80_META_STATUS.md) *(Entrada por Diretório no VFS + Parser `param.json` PS5 — Concluída)*
  * **Meta 81** — [Info](../metas/81_META_INFO.md) | [Status](../metas/81_META_STATUS.md) *(Abstração de Backend Gráfico `GNM` vs. `AGC` — Concluída)*
  * **Meta 82** — [Info](../metas/82_META_INFO.md) | [Status](../metas/82_META_STATUS.md) *(Tabela de Stubs / NIDs Separada por SDK `Orbis` vs. `Prospero` — Concluída)*
  * **Meta 83** — [Info](../metas/83_META_INFO.md) | [Status](../metas/83_META_STATUS.md) *(Smoke Test Cross-Gen: Vampire Survivors PS4 vs. PS5 — Concluída)*
  * **Meta 84** — [Info](../metas/84_META_INFO.md) | [Status](../metas/84_META_STATUS.md) *(Camada de Descompressão/I/O Plugável `Kraken`/`Oodle` — Concluída)*
  * **Meta 85** — [Info](../metas/85_META_INFO.md) | [Status](../metas/85_META_STATUS.md) *(Parser de `PT_SCE_DYNLIBDATA` `DT_SCE_*` no `BinaryLoader` — Concluída)*
  * **Meta 86** — [Info](../metas/86_META_INFO.md) | [Status](../metas/86_META_STATUS.md) *(Expansão de NIDs Reais e Descoberta de Funções PS4/PS5 — Concluída)*
  * **Meta 87** — [Info](../metas/87_META_INFO.md) | [Status](../metas/87_META_STATUS.md) *(Suporte Inicial a Prefixos `VEX` AVX/AVX2 `0xC4`/`0xC5` — Concluída)*
  * **Meta 88** — [Info](../metas/88_META_INFO.md) | [Status](../metas/88_META_STATUS.md) *(Extensão `VEX` `vucomis*`, `vcvt*`, `vsqrt*` e `[rip+disp32]` — Concluída)*
  * **Meta 89** — [Info](../metas/89_META_INFO.md) | [Status](../metas/89_META_STATUS.md) *(Endereçamento `SIB` Completo em `ALU`/`CMP`/`VEX` — Concluída)*
  * **Meta 90** — [Info](../metas/90_META_INFO.md) | [Status](../metas/90_META_STATUS.md) *(Diagnóstico de PFS `mode = 0x0d` em `.pkg` PS4 `CUSA47783` — Concluída)*
  * **Meta 91** — [Info](../metas/91_META_INFO.md) | [Status](../metas/91_META_STATUS.md) *(Histograma de bytes de opcode não decodificados no `--coverage` — Concluída)*
  * **Meta 92** — [Info](../metas/92_META_INFO.md) | [Status](../metas/92_META_STATUS.md) *(Instruções de adição byte `0x00` / `0x02` no lifter — Concluída)*
  * **Meta 93** — [Info](../metas/93_META_INFO.md) | [Status](../metas/93_META_STATUS.md) *(No-op multi-byte `0F 1F /0` no lifter — Concluída)*
  * **Meta 94** — [Info](../metas/94_META_INFO.md) | [Status](../metas/94_META_STATUS.md) *(PUSH `FF /6` com registrador e endereço SIB — Concluída)*
  * **Meta 95** — [Info](../metas/95_META_INFO.md) | [Status](../metas/95_META_STATUS.md) *(Distribuição das extensões ModRM desconhecidas para opcode `0xFF` — Concluída)*
  * **Meta 96** — [Info](../metas/96_META_INFO.md) | [Status](../metas/96_META_STATUS.md) *(ADD `r/m32/64, r32/64` em memória no lifter — Concluída)*
  * **Meta 97** — [Info](../metas/97_META_INFO.md) | [Status](../metas/97_META_STATUS.md) *(Histograma do opcode após prefixo `0x66` nos desconhecidos — Concluída)*
  * **Meta 98** — [Info](../metas/98_META_INFO.md) | [Status](../metas/98_META_STATUS.md) *(Prefixos de segmento ignorados em modo 64-bit — Concluída)*
  * **Meta 99** — [Info](../metas/99_META_INFO.md) | [Status](../metas/99_META_STATUS.md) *(Distribuição do segundo byte nos desconhecidos `0x0F` — Concluída)*
  * **Meta 100** — [Info](../metas/100_META_INFO.md) | [Status](../metas/100_META_STATUS.md) *(Saltos condicionais próximos `0F 80`–`0F 8F` no lifter — Concluída)*
  * **Meta 101** — [Info](../metas/101_META_INFO.md) | [Status](../metas/101_META_STATUS.md) *(Distribuição do segundo byte em desconhecidos com prefixo REX.W `0x48`)*
  * **Meta 102** — [Info](../metas/102_META_INFO.md) | [Status](../metas/102_META_STATUS.md) *(MOVSXD `REX.W + 0x63` no lifter)*
  * **Meta 103** — [Info](../metas/103_META_INFO.md) | [Status](../metas/103_META_STATUS.md) *(CMP `r/m64, r64` `REX.W + 0x39` no lifter)*
  * **Meta 104** — [Info](../metas/104_META_INFO.md) | [Status](../metas/104_META_STATUS.md) *(Extensões ModRM desconhecidas em `REX.W + 0x83`)*
  * **Meta 105** — [Info](../metas/105_META_INFO.md) | [Status](../metas/105_META_STATUS.md) *(`CMP [RIP+disp32], imm8` `REX.W + 0x83 /7`)*
  * **Meta 106** — [Info](../metas/106_META_INFO.md) | [Status](../metas/106_META_STATUS.md) *(`OR r/m8, r8` e `OR r8, r/m8`)*
  * **Meta 107** — [Info](../metas/107_META_INFO.md) | [Status](../metas/107_META_STATUS.md) *(`CMP EAX/RAX, imm32` `0x3D`)*
  * **Meta 108** — [Info](../metas/108_META_INFO.md) | [Status](../metas/108_META_STATUS.md) *(Resolver NIDs importados do PS5 com mapa público verificado)*
  * **Meta 109** — [Info](../metas/109_META_INFO.md) | [Status](../metas/109_META_STATUS.md) *(`memalign`/`reallocalign` para imports PS5)*
  * **Meta 110** — [Info](../metas/110_META_INFO.md) | [Status](../metas/110_META_STATUS.md) *(Preservar library/module nos imports ELF)*
  * **Meta 111** — [Info](../metas/111_META_INFO.md) | [Status](../metas/111_META_STATUS.md) *(HLE `atan2` / `atan2f`)*
  * **Meta 112** — [Info](../metas/112_META_INFO.md) | [Status](../metas/112_META_STATUS.md) *(HLE `sprintf` / `snprintf`)*
  * **Meta 113** — [Info](../metas/113_META_INFO.md) | [Status](../metas/113_META_STATUS.md) *(HLE dos locks internos C)*
  * **Meta 114** — [Info](../metas/114_META_INFO.md) | [Status](../metas/114_META_STATUS.md) *(Atomic fetch add/sub de 32 bits)*
  * **Meta 115** — [Info](../metas/115_META_INFO.md) | [Status](../metas/115_META_STATUS.md) *(HLE `strncpy` / `strnlen` — Concluída)*
  * **Meta 116** — [Info](../metas/116_META_INFO.md) | [Status](../metas/116_META_STATUS.md) *(HLE de busca `strchr` / `strrchr` / `memchr` — Concluída)*
  * **Meta 117** — [Info](../metas/117_META_INFO.md) | [Status](../metas/117_META_STATUS.md) *(HLE `strstr` — Concluída)*
  * **Meta 118** — [Info](../metas/118_META_INFO.md) | [Status](../metas/118_META_STATUS.md) *(HLE `bcmp` — Concluída)*
  * **Meta 119** — [Info](../metas/119_META_INFO.md) | [Status](../metas/119_META_STATUS.md) *(HLE `strtol` — Concluída)*
  * **Meta 120** — [Info](../metas/120_META_INFO.md) | [Status](../metas/120_META_STATUS.md) *(HLE `qsort` — Concluída)*
  * **Meta 121** — [Info](../metas/121_META_INFO.md) | [Status](../metas/121_META_STATUS.md) *(HLEs `__isnan` / `__isinf` — Concluída)*
  * **Meta 122** — [Info](../metas/122_META_INFO.md) | [Status](../metas/122_META_STATUS.md) *(HLE `qsort_s` — Concluída)*
  * **Meta 123** — [Info](../metas/123_META_INFO.md) | [Status](../metas/123_META_STATUS.md) *(HLE `memmove` — Concluída)*
  * **Meta 124** — [Info](../metas/124_META_INFO.md) | [Status](../metas/124_META_STATUS.md) *(HLEs `strcasecmp` / `strncasecmp` — Concluída)*
  * **Meta 125** — [Info](../metas/125_META_INFO.md) | [Status](../metas/125_META_STATUS.md) *(HLE `memset_s` — Concluída)*
  * **Meta 126** — [Info](../metas/126_META_INFO.md) | [Status](../metas/126_META_STATUS.md) *(HLE `memccpy` — Concluída)*
  * **Meta 127** — [Info](../metas/127_META_INFO.md) | [Status](../metas/127_META_STATUS.md) *(HLE `vsnprintf` — Concluída)*
  * **Meta 128** — [Info](../metas/128_META_INFO.md) | [Status](../metas/128_META_STATUS.md) *(HLEs atômicos 32-bit — Concluída)*
  * **Meta 129** — [Info](../metas/129_META_INFO.md) | [Status](../metas/129_META_STATUS.md) *(HLE `strdup` — Concluída)*
  * **Meta 130** — [Info](../metas/130_META_INFO.md) | [Status](../metas/130_META_STATUS.md) *(HLEs stdio de leitura — Concluída)*
  * **Meta 131** — [Info](../metas/131_META_INFO.md) | [Status](../metas/131_META_STATUS.md) *(HLE `cbrt` / `cbrtf` — Concluída)*
  * **Meta 132** — [Info](../metas/132_META_INFO.md) | [Status](../metas/132_META_STATUS.md) *(HLE `modf` — Concluída)*
  * **Meta 133** — [Info](../metas/133_META_INFO.md) | [Status](../metas/133_META_STATUS.md) *(HLE `sprintf_s` — Concluída)*
  * **Meta 134** — [Info](../metas/134_META_INFO.md) | [Status](../metas/134_META_STATUS.md) *(HLE `time` — Concluída)*
  * **Meta 135** — [Info](../metas/135_META_INFO.md) | [Status](../metas/135_META_STATUS.md) *(HLEs atômicos compare-exchange — Concluída)*
  * **Meta 136** — [Info](../metas/136_META_INFO.md) | [Status](../metas/136_META_STATUS.md) *(HLE `uncaught_exception` — Concluída)*
  * **Meta 137** — [Info](../metas/137_META_INFO.md) | [Status](../metas/137_META_STATUS.md) *(HLEs `fabs` / `floor` / `ceil` — Concluída)*
  * **Meta 138** — [Info](../metas/138_META_INFO.md) | [Status](../metas/138_META_STATUS.md) *(HLE `modff` — Concluída)*
  * **Meta 139** — [Info](../metas/139_META_INFO.md) | [Status](../metas/139_META_STATUS.md) *(HLE `__atomic_compare_exchange_4` — Concluída)*
  * **Meta 140** — [Info](../metas/140_META_INFO.md) | [Status](../metas/140_META_STATUS.md) *(HLE stdio `fwrite` — Concluída)*
  * **Meta 141** — [Info](../metas/141_META_INFO.md) | [Status](../metas/141_META_STATUS.md) *(HLE stdio `fflush` — Concluída)*
  * **Meta 142** — [Info](../metas/142_META_INFO.md) | [Status](../metas/142_META_STATUS.md) *(HLE `sscanf` — Concluída)*
  * **Meta 143** — [Info](../metas/143_META_INFO.md) | [Status](../metas/143_META_STATUS.md) *(HLEs stdio `fgetc` / `fputc` — Concluída)*
  * **Meta 144** — [Info](../metas/144_META_INFO.md) | [Status](../metas/144_META_STATUS.md) *(HLE `vfprintf` — Concluída)*
  * **Meta 145** — [Info](../metas/145_META_INFO.md) | [Status](../metas/145_META_STATUS.md) *(HLE `gmtime` — Concluída)*
  * **Meta 146** — [Info](../metas/146_META_INFO.md) | [Status](../metas/146_META_STATUS.md) *(HLE C++ `operator delete` alinhado)*
  * **Meta 147** — [Info](../metas/147_META_INFO.md) | [Status](../metas/147_META_STATUS.md) *(Diagnóstico de __cxa_pure_virtual)*
  * **Meta 148** — [Info](../metas/148_META_INFO.md) | [Status](../metas/148_META_STATUS.md) *(Diagnóstico de `__cxa_rethrow_primary_exception` — Concluída)*
  * **Meta 149** — [Info](../metas/149_META_INFO.md) | [Status](../metas/149_META_STATUS.md) *(Diagnóstico de `std::terminate`)*
  * **Meta 150** — [Info](../metas/150_META_INFO.md) | [Status](../metas/150_META_STATUS.md) *(Diagnóstico de `_Xbad_alloc`)*
  * **Meta 151** — [Info](../metas/151_META_INFO.md) | [Status](../metas/151_META_STATUS.md) *(Diagnóstico de `_Xlength_error`)*
  * **Meta 152** — [Info](../metas/152_META_INFO.md) | [Status](../metas/152_META_STATUS.md) *(Incremento de refcount de exceção C++ — Concluída)*
  * **Meta 153** — [Info](../metas/153_META_INFO.md) | [Status](../metas/153_META_STATUS.md) *(Decremento de refcount de exceção C++)*
  * **Meta 154** — [Info](../metas/154_META_INFO.md) | [Status](../metas/154_META_STATUS.md) *(Diagnóstico de `_Xout_of_range`)*
  * **Meta 155** — [Info](../metas/155_META_INFO.md) | [Status](../metas/155_META_STATUS.md) *(Conversão C++ unsigned `_Stoul`)*
  * **Meta 156** — [Info](../metas/156_META_INFO.md) | [Status](../metas/156_META_STATUS.md) *(Diagnóstico guest `abort`)*
  * **Meta 157** — [Info](../metas/157_META_INFO.md) | [Status](../metas/157_META_STATUS.md) *(Diagnóstico `std::bad_function_call`)*
  * **Meta 158** — [Info](../metas/158_META_INFO.md) | [Status](../metas/158_META_STATUS.md) *(HLE guest `std::_Execute_once`)*
  * **Meta 159** — [Info](../metas/159_META_INFO.md) | [Status](../metas/159_META_STATUS.md) *(HLE `strtod`)*
  * **Meta 160** — [Info](../metas/160_META_INFO.md) | [Status](../metas/160_META_STATUS.md) *(HLE guest `wcslen`)*
  * **Meta 161** — [Info](../metas/161_META_INFO.md) | [Status](../metas/161_META_STATUS.md) *(HLE guest `wcscmp`)*
  * **Meta 162** — [Info](../metas/162_META_INFO.md) | [Status](../metas/162_META_STATUS.md) *(HLE guest `strspn`)*
  * **Meta 163** — [Info](../metas/163_META_INFO.md) | [Status](../metas/163_META_STATUS.md) *(HLE guest `strtok`)*
  * **Meta 164** — [Info](../metas/164_META_INFO.md) | [Status](../metas/164_META_STATUS.md) *(Tabela guest `_Getpctype`)*
  * **Meta 165** — [Info](../metas/165_META_INFO.md) | [Status](../metas/165_META_STATUS.md) *(Tabela guest `_Getptolower`)*
  * **Meta 166** — [Info](../metas/166_META_INFO.md) | [Status](../metas/166_META_STATUS.md) *(Tabela guest `_Getptoupper`)*
  * **Meta 167** — [Info](../metas/167_META_INFO.md) | [Status](../metas/167_META_STATUS.md) *(Build C++ gerado de PPSA21703 — Concluída)*
  * **Meta 168** — [Info](../metas/168_META_INFO.md) | [Status](../metas/168_META_STATUS.md) *(Lifter `PSHUFB` 0F 38 00 — Concluída)*
  * **Meta 169** — [Info](../metas/169_META_INFO.md) | [Status](../metas/169_META_STATUS.md) *(Diagnóstico de opcodes `0F 38` — Concluída)*
  * **Meta 170** — [Info](../metas/170_META_INFO.md) | [Status](../metas/170_META_STATUS.md) *(Lifter MOVBE `0F 38 F0/F1` — Concluída)*
  * **Meta 171** — [Info](../metas/171_META_INFO.md) | [Status](../metas/171_META_STATUS.md) *(Lifter `ADD EAX, imm32` — Concluída)*
  * **Meta 172** — [Info](../metas/172_META_INFO.md) | [Status](../metas/172_META_STATUS.md) *(Lifter `TEST r/m8, r8` — Concluída)*
  * **Meta 173** — [Info](../metas/173_META_INFO.md) | [Status](../metas/173_META_STATUS.md) *(Contexto de NIDs pendentes — Concluída)*
  * **Meta 174** — [Info](../metas/174_META_INFO.md) | [Status](../metas/174_META_STATUS.md) *(`.sce_dynlib_data`: nomes de contextos NID — Concluída)*
  * **Meta 175** — [Info](../metas/175_META_INFO.md) | [Status](../metas/175_META_STATUS.md) *(libc HLE `catchReturnFromMain` — Concluída)*
  * **Meta 176** — [Info](../metas/176_META_INFO.md) | [Status](../metas/176_META_STATUS.md) *(libc HLE diagnóstica `std::exception::_Raise` — Concluída)*

  * **Meta 177** — [Info](../metas/177_META_INFO.md) | [Status](../metas/177_META_STATUS.md) *(diagnóstico libc `_Doraise` (`tyHd3P7oDrU` — Concluída))*
  * **Meta 178** — [Info](../metas/178_META_INFO.md) | [Status](../metas/178_META_STATUS.md) *(destrutor guest `std::ios_base::failure` — Concluída)*
  * **Meta 179** — [Info](../metas/179_META_INFO.md) | [Status](../metas/179_META_STATUS.md) *(resolver `std::iostream_category()`)*
  * **Meta 180** — [Info](../metas/180_META_INFO.md) | [Status](../metas/180_META_STATUS.md) *(Destravar análise PS4 CUSA47783 — Parcial)*
  * **Meta 181** — [Info](../metas/181_META_INFO.md) | [Status](../metas/181_META_STATUS.md) *(Lacunas RIP-relative e libc PS4/PS5 — Parcial)*
  * **Meta 182** — [Info](../metas/182_META_INFO.md) | [Status](../metas/182_META_STATUS.md) *(POSIX PS4 e categoria iostream PS5 — Em Andamento)*
  * **Meta 183** — [Info](../metas/183_META_INFO.md) | [Status](../metas/183_META_STATUS.md) *(Timer Orbis PS4 e MOV byte-immediate PS5 — Concluída)*
  * **Meta 184** — [Info](../metas/184_META_INFO.md) | [Status](../metas/184_META_STATUS.md) *(Trylock POSIX PS4 e destrutor runtime_error PS5 — Concluída)*
  * **Meta 185** — [Info](../metas/185_META_INFO.md) | [Status](../metas/185_META_STATUS.md) *(HLE `strcat` compartilhado PS4/PS5 — Concluída)*
  * **Meta 186** — [Info](../metas/186_META_INFO.md) | [Status](../metas/186_META_STATUS.md) *(`sceKernelPread` no VFS PS4/PS5 — Concluída)*
  * **Meta 187** — [Info](../metas/187_META_INFO.md) | [Status](../metas/187_META_STATUS.md) *(HLE `strncat` compartilhado PS4/PS5 — Concluída)*
  * **Meta 188** — [Info](../metas/188_META_INFO.md) | [Status](../metas/188_META_STATUS.md) *(HLE `setenv` PS4/PS5 — Concluída)*
  * **Meta 189** — [Info](../metas/189_META_INFO.md) | [Status](../metas/189_META_STATUS.md) *(HLE `sincos`/`sincosf` PS4/PS5 — Concluída)*
  * **Meta 190** — [Info](../metas/190_META_INFO.md) | [Status](../metas/190_META_STATUS.md) *(HLE `__isfinitef` PS4/PS5 — Concluída)*
  * **Meta 191** — [Info](../metas/191_META_INFO.md) | [Status](../metas/191_META_STATUS.md) *(HLE `__udivti3` PS4/PS5 — Concluída)*
  * **Meta 192** — [Info](../metas/192_META_INFO.md) | [Status](../metas/192_META_STATUS.md) *(HLE `strtoull` PS4/PS5 — Concluída)*
  * **Meta 193** — [Info](../metas/193_META_INFO.md) | [Status](../metas/193_META_STATUS.md) *(HLE `std::locale::facet::_Register` PS4/PS5 — Concluída)*
  * **Meta 194** — [Info](../metas/194_META_INFO.md) | [Status](../metas/194_META_STATUS.md) *(`std::locale` global PS4/PS5 — Concluída)*
  * **Meta 195** — [Info](../metas/195_META_INFO.md) | [Status](../metas/195_META_STATUS.md) *(Mapeamento da imagem gerada PS4/PS5 — Concluída)*
  * **Meta 196** — [Info](../metas/196_META_INFO.md) | [Status](../metas/196_META_STATUS.md) *(CMP relativo a RIP — Concluída)*
  * **Meta 197** — [Info](../metas/197_META_INFO.md) | [Status](../metas/197_META_STATUS.md) *(MOV imediato de 16 bits relativo a RIP — Concluída)*
  * **Meta 198** — [Info](../metas/198_META_INFO.md) | [Status](../metas/198_META_STATUS.md) *(MOV relativo a RIP — Concluída)*
  * **Meta 199** — [Info](../metas/199_META_INFO.md) | [Status](../metas/199_META_STATUS.md) *(Pilha de chamadas convidadas — Concluída)*
  * **Meta 200** — [Info](../metas/200_META_INFO.md) | [Status](../metas/200_META_STATUS.md) *(Argumentos de inicialização convidados — Concluída)*
  * **Meta 201** — [Info](../metas/201_META_INFO.md) | [Status](../metas/201_META_STATUS.md) *(Operações VEX relativas a RIP — Concluída)*
  * **Meta 202** — [Info](../metas/202_META_INFO.md) | [Status](../metas/202_META_STATUS.md) *(MOVZX relativo a RIP — Concluída)*
  * **Meta 203** — [Info](../metas/203_META_INFO.md) | [Status](../metas/203_META_STATUS.md) *(Chamadas diretas a thunks PLT — Concluída)*
  * **Meta 204** — [Info](../metas/204_META_INFO.md) | [Status](../metas/204_META_STATUS.md) *(Decodificação do inicializador — Concluída)*
  * **Meta 205** — [Info](../metas/205_META_INFO.md) | [Status](../metas/205_META_STATUS.md) *(VMOVLPS relativo a RIP — Concluída)*
  * **Meta 206** — [Info](../metas/206_META_INFO.md) | [Status](../metas/206_META_STATUS.md) *(VSHUFPS entre registradores — Concluída)*
  * **Meta 207** — [Info](../metas/207_META_INFO.md) | [Status](../metas/207_META_STATUS.md) *(VDPPS entre registradores — Concluída)*
  * **Meta 208** — [Info](../metas/208_META_INFO.md) | [Status](../metas/208_META_STATUS.md) *(Comparação flutuante relativa a RIP — Concluída)*
  * **Meta 209** — [Info](../metas/209_META_INFO.md) | [Status](../metas/209_META_STATUS.md) *(Aritmética VEX empacotada — Concluída)*
  * **Meta 210** — [Info](../metas/210_META_INFO.md) | [Status](../metas/210_META_STATUS.md) *(Verificação rápida de função — Concluída)*
  * **Meta 211** — [Info](../metas/211_META_INFO.md) | [Status](../metas/211_META_STATUS.md) *(Inserção de pista VEX — Concluída)*
  * **Meta 212** — [Info](../metas/212_META_INFO.md) | [Status](../metas/212_META_STATUS.md) *(VINSERTF128 — Concluída)*
  * **Meta 213** — [Info](../metas/213_META_INFO.md) | [Status](../metas/213_META_STATUS.md) *(VSHUFPD YMM — Concluída)*
  * **Meta 214** — [Info](../metas/214_META_INFO.md) | [Status](../metas/214_META_STATUS.md) *(Movimentos YMM — Concluída)*
  * **Meta 215** — [Info](../metas/215_META_INFO.md) | [Status](../metas/215_META_STATUS.md) *(Registro de saída da libc — Concluída)*
  * **Meta 216** — [Info](../metas/216_META_INFO.md) | [Status](../metas/216_META_STATUS.md) *(Ferramentas de diagnóstico rápido — Concluída)*
  * **Meta 217** — [Info](../metas/217_META_INFO.md) | [Status](../metas/217_META_STATUS.md) *(Encerramento da libc guest — Concluída)*
  * **Meta 218** — [Info](../metas/218_META_INFO.md) | [Status](../metas/218_META_STATUS.md) *(VMOVDQU YMM no PS4 — Concluída)*
  * **Meta 219** — [Info](../metas/219_META_INFO.md) | [Status](../metas/219_META_STATUS.md) *(CMP AL imediato — Concluída)*
  * **Meta 220** — [Info](../metas/220_META_INFO.md) | [Status](../metas/220_META_STATUS.md) *(MOVSX de memória — Concluída)*
  * **Meta 221** — [Info](../metas/221_META_INFO.md) | [Status](../metas/221_META_STATUS.md) *(CMP de registradores de 8 bits — Concluída)*
  * **Meta 222** — [Info](../metas/222_META_INFO.md) | [Status](../metas/222_META_STATUS.md) *(Saltos condicionais curtos — Concluída)*
  * **Meta 223** — [Info](../metas/223_META_INFO.md) | [Status](../metas/223_META_STATUS.md) *(VMOVD e VMOVQ — Concluída)*
  * **Meta 224** — [Info](../metas/224_META_INFO.md) | [Status](../metas/224_META_STATUS.md) *(VPSHUFD — Concluída)*
  * **Meta 225** — [Info](../metas/225_META_INFO.md) | [Status](../metas/225_META_STATUS.md) *(VMOVDQU de memória — Concluída)*
  * **Meta 226** — [Info](../metas/226_META_INFO.md) | [Status](../metas/226_META_STATUS.md) *(VEXTRACTPS e UD2 — Concluída)*
  * **Meta 227** — [Info](../metas/227_META_INFO.md) | [Status](../metas/227_META_STATUS.md) *(Callbacks e VBROADCASTSS — Concluída)*
  * **Meta 228** — [Info](../metas/228_META_INFO.md) | [Status](../metas/228_META_STATUS.md) *(VUNPCKLPS e geração PS4 — Concluída)*
  * **Meta 229** — [Info](../metas/229_META_INFO.md) | [Status](../metas/229_META_STATUS.md) *(Thunks de importação — Concluída)*
  * **Meta 230** — [Info](../metas/230_META_INFO.md) | [Status](../metas/230_META_STATUS.md) *(Atributos de mutex e VMOVLHPS — Concluída)*
  * **Meta 231** — [Info](../metas/231_META_INFO.md) | [Status](../metas/231_META_STATUS.md) *(Protocolo de mutex e VSQRTPS — Concluída)*
  * **Meta 232** — [Info](../metas/232_META_INFO.md) | [Status](../metas/232_META_STATUS.md) *(Semáforos pthread e VANDPS — Concluída)*
  * **Meta 233** — [Info](../metas/233_META_INFO.md) | [Status](../metas/233_META_STATUS.md) *(Canário PS4 e mutex PS5 — Concluída)*

---
Voltar ao [README principal](../README.md).

  * **Meta 234** — [Info](../metas/234_META_INFO.md) | [Status](../metas/234_META_STATUS.md) *(Afinidade PS4 e importação PS5 — Concluída)*

  * **Meta 235** — [Info](../metas/235_META_INFO.md) | [Status](../metas/235_META_STATUS.md) *(Prioridade PS4 e consulta virtual PS5 — Concluída)*

  * **Meta 236** — [Info](../metas/236_META_INFO.md) | [Status](../metas/236_META_STATUS.md) *(Pasta de dados PS4 e memória direta PS5 — Concluída)*

  * **Meta 237** — [Info](../metas/237_META_INFO.md) | [Status](../metas/237_META_STATUS.md) *(Metadados SELF e memória direta — Concluída)*

  * **Meta 238** — [Info](../metas/238_META_INFO.md) | [Status](../metas/238_META_STATUS.md) *(Chamadas internas e exports IL2CPP — Concluída)*

  * **Meta 239** — [Info](../metas/239_META_INFO.md) | [Status](../metas/239_META_STATUS.md) *(Ligação estática — Concluída)*

  * **Meta 240** — [Info](../metas/240_META_INFO.md) | [Status](../metas/240_META_STATUS.md) *(Alocação C++ e memória PS5 — Concluída (100%))*

* **Meta 241** — [Info](../metas/241_META_INFO.md) | [Status](../metas/241_META_STATUS.md) *(Origem dos ponteiros inválidos — Concluída (100%))*
* **Meta 242** — [Info](../metas/242_META_INFO.md) | [Status](../metas/242_META_STATUS.md) *(Inicialização pthread e operações de byte — Concluída (100%))*
* **Meta 243** — [Info](../metas/243_META_INFO.md) | [Status](../metas/243_META_STATUS.md) *(Falha de mutex e ponteiro inválido — Concluída (100%))*
* **Meta 244** — [Info](../metas/244_META_INFO.md) | [Status](../metas/244_META_STATUS.md) *(Estado de registradores na inicialização — Concluída (100%))*

* [Meta 245](../metas/245_META_INFO.md) — Diagnóstico dos acessos inválidos.

* [Meta 246](../metas/246_META_INFO.md) — Progresso da inicialização real.

* [Meta 247](../metas/247_META_INFO.md) — Instruções na inicialização.
* [Meta 253](../metas/253_META_INFO.md) — CMPXCHG16B no PS4 e correção AVX do inicializador PRX no PS5.
* [Meta 254](../metas/254_META_INFO.md) — IMUL no PS4 e funções longas no PS5 — Concluída (100%).
* [Meta 255](../metas/255_META_INFO.md) — Import PS4 e inicialização de módulo PS5 — Concluída (100%).
* [Meta 256](../metas/256_META_INFO.md) — `VANDPS` relativo a RIP no PS4 e preservação dos registradores ABI em chamadas PS5 — Concluída (100%).
* [Meta 257](../metas/257_META_INFO.md) — Import PS4 e comparação RIP-relative PS5 — Concluída (100%).
* [Meta 258](../metas/258_META_INFO.md) — `CMPXCHG16B` RIP-relative no PS4 e `AND RAX, imm32` no PS5 — Concluída (100%).
* [Meta 259](../metas/259_META_INFO.md) — ponteiro inválido no PS4 e fluxo sobreposto no PS5 — Em andamento.
