# Metas do Projeto — Ynix Recomp PS4

Índice único das metas do projeto. Cada meta tem um arquivo INFO para o escopo e um arquivo STATUS para evidências e progresso.

| Meta | Título | Info | Status | Estado Atual |
| :--- | :--- | :--- | :--- | :--- |
| **01** | Fundação Modular, PKG/SFO & Loader ELF64 | [01_META_INFO](01_META_INFO.md) | [01_META_STATUS](01_META_STATUS.md) | Concluída (100%) |
| **02** | Lifter x86-64, CFG Multi-Função & Emissor C++20 | [02_META_INFO](02_META_INFO.md) | [02_META_STATUS](02_META_STATUS.md) | Concluída (100%) |
| **03** | SSE/AVX, Jump Tables & Expansão Orbis OS | [03_META_INFO](03_META_INFO.md) | [03_META_STATUS](03_META_STATUS.md) | Concluída (100%) |
| **04** | Backend Gráfico Vulkan (GNM/GNMX) & Input/Áudio | [04_META_INFO](04_META_INFO.md) | [04_META_STATUS](04_META_STATUS.md) | Concluída (100%) |
| **05** | Empacotamento Compactado (`.pak`) & VFS Nativo | [05_META_INFO](05_META_INFO.md) | [05_META_STATUS](05_META_STATUS.md) | Concluída (100%) |
| **06** | Parser PFS Nativo & Extração Direta de `.pkg` Reais | [06_META_INFO](06_META_INFO.md) | [06_META_STATUS](06_META_STATUS.md) | Concluída (100%) |
| **07** | Módulos Dinâmicos (`.prx`/`.sprx`) & Realocações ELF64 | [07_META_INFO](07_META_INFO.md) | [07_META_STATUS](07_META_STATUS.md) | Concluída (100%) |
| **08** | Pipeline Unificado de Empacotamento Final (`.exe` + `data.pak`) | [08_META_INFO](08_META_INFO.md) | [08_META_STATUS](08_META_STATUS.md) | Concluída (100%) |
| **09** | Parser Completo de SELF & Segmentos Comerciais do PS4 | [09_META_INFO](09_META_INFO.md) | [09_META_STATUS](09_META_STATUS.md) | Concluída (100%) |
| **10** | Decodificação x86-64 Avançada (`imul`, Shifts, Bitwise & SIB) | [10_META_INFO](10_META_INFO.md) | [10_META_STATUS](10_META_STATUS.md) | Concluída (100%) |
| **11** | Registradores de Contexto GPU (PM4) & Memória Gráfica | [11_META_INFO](11_META_INFO.md) | [11_META_STATUS](11_META_STATUS.md) | Concluída (100%) |
| **12** | Decodificador de Shaders GCN/PSSL & Emissão SPIR-V | [12_META_INFO](12_META_INFO.md) | [12_META_STATUS](12_META_STATUS.md) | Concluída (100%) |
| **13** | Primitivas de Threading & Sincronização Orbis OS | [13_META_INFO](13_META_INFO.md) | [13_META_STATUS](13_META_STATUS.md) | Concluída (100%) |
| **14** | Sistema de Logs, Diagnóstico & Perfilamento do Runtime | [14_META_INFO](14_META_INFO.md) | [14_META_STATUS](14_META_STATUS.md) | Concluída (100%) |
| **15** | Modo Dev no VFS (Sem Criptografia) & Threads Reais (`scePthreadCreate`) | [15_META_INFO](15_META_INFO.md) | [15_META_STATUS](15_META_STATUS.md) | Concluída (100%) |
| **16** | Tradução Real de Instruções GCN → SPIR-V (Shader Pipeline) | [16_META_INFO](16_META_INFO.md) | [16_META_STATUS](16_META_STATUS.md) | Concluída (100%) |
| **17** | Tabela de Saltos (*Jump Tables*) & Blocos Básicos no Lifter | [17_META_INFO](17_META_INFO.md) | [17_META_STATUS](17_META_STATUS.md) | Concluída (100%) |
| **18** | Resolução de *Jump Tables* & Dados `.rodata` no Lifter | [18_META_INFO](18_META_INFO.md) | [18_META_STATUS](18_META_STATUS.md) | Concluída (100%) |
| **19** | Chamadas `call [rip+disp32]` (GOT/PLT) & Stubs Orbis OS | [19_META_INFO](19_META_INFO.md) | [19_META_STATUS](19_META_STATUS.md) | Concluída (100%) |
| **20** | Diagnóstico de Cobertura de Instruções & NIDs na CLI (`--coverage`) | [20_META_INFO](20_META_INFO.md) | [20_META_STATUS](20_META_STATUS.md) | Concluída (100%) |
| **21** | Descompactação Deflate/Zlib Nativa para Segmentos SELF | [21_META_INFO](21_META_INFO.md) | [21_META_STATUS](21_META_STATUS.md) | Concluída (100%) |
| **22** | Endereçamento de Pilha (`lea [rsp/rbp+disp]`) & Lifter | [22_META_INFO](22_META_INFO.md) | [22_META_STATUS](22_META_STATUS.md) | Concluída (100%) |
| **23** | Despacho de Funções por Endereço em `scePthreadCreate` | [23_META_INFO](23_META_INFO.md) | [23_META_STATUS](23_META_STATUS.md) | Concluída (100%) |
| **24** | Despacho Dinâmico em `call reg` via Tabela de Funções | [24_META_INFO](24_META_INFO.md) | [24_META_STATUS](24_META_STATUS.md) | Concluída (100%) |
| **25** | Semântica de 32 bits (*Zero-Extension*) & Flags `CF` | [25_META_INFO](25_META_INFO.md) | [25_META_STATUS](25_META_STATUS.md) | Concluída (100%) |
| **26** | Suporte a `movzx` / `movsx` & Extensões de Sinal/Zero | [26_META_INFO](26_META_INFO.md) | [26_META_STATUS](26_META_STATUS.md) | Concluída (100%) |
| **27** | Despacho de `syscall` Orbis OS & `sceKernelClockGettime` | [27_META_INFO](27_META_INFO.md) | [27_META_STATUS](27_META_STATUS.md) | Concluída (100%) |
| **28** | Alocador de Heap (`malloc`/`free`/`calloc`/`realloc`) | [28_META_INFO](28_META_INFO.md) | [28_META_STATUS](28_META_STATUS.md) | Concluída (100%) |
| **29** | Funções `libc` Essenciais (`memcpy`/`memset`/`memcmp`/`strcmp`) | [29_META_INFO](29_META_INFO.md) | [29_META_STATUS](29_META_STATUS.md) | Concluída (100%) |
| **30** | Operações de String x86-64 (`rep movsb`/`rep stosb`) no Lifter | [30_META_INFO](30_META_INFO.md) | [30_META_STATUS](30_META_STATUS.md) | Concluída (100%) |
| **31** | Sistema de Arquivos Orbis OS (`sceKernelOpen`/`Read`/`Lseek`/`Close`/`Stat`) | [31_META_INFO](31_META_INFO.md) | [31_META_STATUS](31_META_STATUS.md) | Concluída (100%) |
| **32** | Carregamento de Módulos PRX / SPRX (`sceKernelLoadStartModule`/`Dlsym`) | [32_META_INFO](32_META_INFO.md) | [32_META_STATUS](32_META_STATUS.md) | Concluída (100%) |
| **33** | Salto Indireto `jmp [rip + disp32]` (Thunks PLT/GOT) no Lifter | [33_META_INFO](33_META_INFO.md) | [33_META_STATUS](33_META_STATUS.md) | Concluída (100%) |
| **34** | Cobertura do Lifter & Smoke Test E2E Multi-Função | [34_META_INFO](34_META_INFO.md) | [34_META_STATUS](34_META_STATUS.md) | Concluída (100%) |
| **35** | Instruções Condicionais `cmovcc` e `setcc` x86-64 no Lifter | [35_META_INFO](35_META_INFO.md) | [35_META_STATUS](35_META_STATUS.md) | Concluída (100%) |
| **36** | Endereçamento SIB `[base + index*scale + disp]` no Lifter | [36_META_INFO](36_META_INFO.md) | [36_META_STATUS](36_META_STATUS.md) | Concluída (100%) |
| **37** | Sistema de SaveData Orbis OS (`libSceSaveData`) | [37_META_INFO](37_META_INFO.md) | [37_META_STATUS](37_META_STATUS.md) | Concluída (100%) |
| **38** | Operações Unárias e Extensão de Sinal (`neg`/`not`/`inc`/`dec`/`cdq`/`cqo`) | [38_META_INFO](38_META_INFO.md) | [38_META_STATUS](38_META_STATUS.md) | Concluída (100%) |
| **39** | Divisão Inteira x86-64 (`div` / `idiv`) no Lifter | [39_META_INFO](39_META_INFO.md) | [39_META_STATUS](39_META_STATUS.md) | Concluída (100%) |
| **40** | Conversões SSE2 (`cvtsi2ss`/`cvtsi2sd`/`cvttss2si`/`cvttsd2si`) | [40_META_INFO](40_META_INFO.md) | [40_META_STATUS](40_META_STATUS.md) | Concluída (100%) |
| **41** | Extração e Análise Real do `Limbo.pkg` (`standalone`) | [41_META_INFO](41_META_INFO.md) | [41_META_STATUS](41_META_STATUS.md) | Parcial (PFS interno bloqueado) |
| **42** | PFS Assinado/Criptografado (`dinodeS32` + EKPFS/AES-XTS) | [42_META_INFO](42_META_INFO.md) | [42_META_STATUS](42_META_STATUS.md) | Concluída (100%) |
| **43** | `--passcode`, chaves do PKG e Montagem de `pfs_image.dat` Interno | [43_META_INFO](43_META_INFO.md) | [43_META_STATUS](43_META_STATUS.md) | Parcial (reaberta na análise do Limbo) |
| **44** | Janela Nativa Win32 + Vulkan Swapchain no `GpuBackend` | [44_META_INFO](44_META_INFO.md) | [44_META_STATUS](44_META_STATUS.md) | Concluída (100%) |
| **45** | Backend de Áudio Nativo (`AudioOutDevice`) no `orbis_runtime` | [45_META_INFO](45_META_INFO.md) | [45_META_STATUS](45_META_STATUS.md) | Concluída (100%) |
| **46** | Entrada de Controle Nativa (`PadDevice` + Teclado Win32) | [46_META_INFO](46_META_INFO.md) | [46_META_STATUS](46_META_STATUS.md) | Concluída (100%) |
| **47** | Instruções de Bit Scan x86-64 (`bsf` / `bsr` / `bt`) no Lifter | [47_META_INFO](47_META_INFO.md) | [47_META_STATUS](47_META_STATUS.md) | Concluída (100%) |
| **48** | `bswap` e Contagem de Bits (`popcnt` / `lzcnt` / `tzcnt`) | [48_META_INFO](48_META_INFO.md) | [48_META_STATUS](48_META_STATUS.md) | Concluída (100%) |
| **49** | Operações Atômicas e Troca (`xchg` / `cmpxchg` / `lock`) | [49_META_INFO](49_META_INFO.md) | [49_META_STATUS](49_META_STATUS.md) | Concluída (100%) |
| **50** | Comparação Escalar SSE/SSE2 (`ucomiss` / `ucomisd` / `comiss`) | [50_META_INFO](50_META_INFO.md) | [50_META_STATUS](50_META_STATUS.md) | Concluída (100%) |
| **51** | Aritmética Double SSE2 (`subsd`/`mulsd`/`divsd`) e `movd`/`movq` | [51_META_INFO](51_META_INFO.md) | [51_META_STATUS](51_META_STATUS.md) | Concluída (100%) |
| **52** | Conversões & Raiz SSE2 (`cvtss2sd`/`cvtsd2ss`/`sqrtss`/`sqrtsd`) | [52_META_INFO](52_META_INFO.md) | [52_META_STATUS](52_META_STATUS.md) | Concluída (100%) |
| **53** | Carga/Armazenamento SSE2 em Memória (`movss`/`movsd [base+disp]`) | [53_META_INFO](53_META_INFO.md) | [53_META_STATUS](53_META_STATUS.md) | Concluída (100%) |
| **54** | Carga/Armazenamento Vetorial 128-bit (`movaps`/`movups`/`movdqa`/`movdqu`) | [54_META_INFO](54_META_INFO.md) | [54_META_STATUS](54_META_STATUS.md) | Concluída (100%) |
| **55** | Vetores SSE Empacotados (`addps`/`subps`/`mulps`/`divps`/`andps`/`orps`) | [55_META_INFO](55_META_INFO.md) | [55_META_STATUS](55_META_STATUS.md) | Concluída (100%) |
| **56** | Embaralhamento Vetorial SSE/SSE2 (`shufps` / `pshufd`) | [56_META_INFO](56_META_INFO.md) | [56_META_STATUS](56_META_STATUS.md) | Concluída (100%) |
| **57** | Mínimo e Máximo SSE/SSE2 (`minss`/`maxss`/`minsd`/`maxsd`/`minps`/`maxps`) | [57_META_INFO](57_META_INFO.md) | [57_META_STATUS](57_META_STATUS.md) | Concluída (100%) |
| **58** | Acesso de Memória 8-bit e 16-bit (`0x88`/`0x8A`/`movzx [base+disp]`) | [58_META_INFO](58_META_INFO.md) | [58_META_STATUS](58_META_STATUS.md) | Concluída (100%) |
| **59** | Largura Explícita 32-bit em Memória (`mov r32, [mem]` / `mov [mem], r32`) | [59_META_INFO](59_META_INFO.md) | [59_META_STATUS](59_META_STATUS.md) | Concluída (100%) |
| **60** | ALU e Comparação com Memória (`add`/`sub`/`cmp [base+disp]`) | [60_META_INFO](60_META_INFO.md) | [60_META_STATUS](60_META_STATUS.md) | Concluída (100%) |
| **61** | Escrita Imediata em Memória (`mov [base+disp], imm32` `0xC7 /0`) | [61_META_INFO](61_META_INFO.md) | [61_META_STATUS](61_META_STATUS.md) | Concluída (100%) |
| **62** | Pilha com Memória (`push [base+disp]` / `pop [base+disp]`) | [62_META_INFO](62_META_INFO.md) | [62_META_STATUS](62_META_STATUS.md) | Concluída (100%) |
| **63** | Chamadas/Saltos de Vtable (`call [reg+disp]` / `jmp [reg+disp]`) | [63_META_INFO](63_META_INFO.md) | [63_META_STATUS](63_META_STATUS.md) | Concluída (100%) |
| **64** | Rotação de Bits (`rol` / `ror`) no Lifter | [64_META_INFO](64_META_INFO.md) | [64_META_STATUS](64_META_STATUS.md) | Concluída (100%) |
| **65** | Deslocamentos e Rotações por `CL` (`0xD3`) no Lifter | [65_META_INFO](65_META_INFO.md) | [65_META_STATUS](65_META_STATUS.md) | Concluída (100%) |
| **66** | Multiplicação 128-bit (`0xF7 /4 /5`) e `shld`/`shrd` no Lifter | [66_META_INFO](66_META_INFO.md) | [66_META_STATUS](66_META_STATUS.md) | Concluída (100%) |
| **67** | `cbw`/`cwde`/`cdqe` (`0x98`) e `adc`/`sbb` no Lifter | [67_META_INFO](67_META_INFO.md) | [67_META_STATUS](67_META_STATUS.md) | Concluída (100%) |
| **68** | ALU/TEST em Memória `[base+disp], imm` (`0x81`/`0x83`, `0xF7 /0`) | [68_META_INFO](68_META_INFO.md) | [68_META_STATUS](68_META_STATUS.md) | Concluída (100%) |
| **69** | Operações 8-bit em Registrador e Memória (`0xC6 /0`, `0xF6 /0`, `0x80`) | [69_META_INFO](69_META_INFO.md) | [69_META_STATUS](69_META_STATUS.md) | Concluída (100%) |
| **70** | `xadd` (`0x0F 0xC1`) e `movd` 32-bit no Lifter | [70_META_INFO](70_META_INFO.md) | [70_META_STATUS](70_META_STATUS.md) | Concluída (100%) |
| **71** | `cmpxchg` (`0x0F 0xB1`) e `xchg` (`0x87`) em Memória | [71_META_INFO](71_META_INFO.md) | [71_META_STATUS](71_META_STATUS.md) | Concluída (100%) |
| **72** | `inc`/`dec` (`0xFF /0 /1`) e `not`/`neg` (`0xF7 /2 /3`) em Memória | [72_META_INFO](72_META_INFO.md) | [72_META_STATUS](72_META_STATUS.md) | Concluída (100%) |
| **73** | Deslocamentos e Rotações em Memória `[base+disp]` (`0xC1`/`0xD1`/`0xD3`) | [73_META_INFO](73_META_INFO.md) | [73_META_STATUS](73_META_STATUS.md) | Concluída (100%) |
| **74** | Operações SSE2 Escalares (`ss`/`sd`) com Memória `[base+disp]` | [74_META_INFO](74_META_INFO.md) | [74_META_STATUS](74_META_STATUS.md) | Concluída (100%) |
| **75** | `ucomiss`/`ucomisd`, `cvtsi2ss`/`sd` e `sqrtss`/`sd` com Memória | [75_META_INFO](75_META_INFO.md) | [75_META_STATUS](75_META_STATUS.md) | Concluída (100%) |
| **76** | Operações SSE2 Vetoriais (`addps`/`mulps`/`xorps`/`pxor`) com Memória | [76_META_INFO](76_META_INFO.md) | [76_META_STATUS](76_META_STATUS.md) | Concluída (100%) |
| **77** | Operações SSE2 Vetoriais `pd` (`addpd`/`mulpd`/`movapd`) | [77_META_INFO](77_META_INFO.md) | [77_META_STATUS](77_META_STATUS.md) | Concluída (100%) |
| **78** | Operações SSE2 Inteiras (`paddd`/`psubd`/`paddq`/`pand`/`por`) | [78_META_INFO](78_META_INFO.md) | [78_META_STATUS](78_META_STATUS.md) | Concluída (100%) |
| **79** | Deslocamentos e Comparações SSE2 (`pslld`/`psllq`/`pcmpeqd`) | [79_META_INFO](79_META_INFO.md) | [79_META_STATUS](79_META_STATUS.md) | Concluída (100%) |
| **80** | Entrada por Diretório no VFS + Parser `param.json` (PS5) | [80_META_INFO](80_META_INFO.md) | [80_META_STATUS](80_META_STATUS.md) | Concluída (100%) |
| **81** | Abstração de Backend Gráfico (`GNM` vs. `AGC`) | [81_META_INFO](81_META_INFO.md) | [81_META_STATUS](81_META_STATUS.md) | Concluída (100%) |
| **82** | Tabela de Stubs / NIDs Separada por SDK (`Orbis` vs. `Prospero`) | [82_META_INFO](82_META_INFO.md) | [82_META_STATUS](82_META_STATUS.md) | Concluída (100%) |
| **83** | Smoke Test Cross-Gen: *Vampire Survivors* (PS4 vs. PS5) | [83_META_INFO](83_META_INFO.md) | [83_META_STATUS](83_META_STATUS.md) | Concluída (100%) |
| **84** | Camada de Descompressão/I/O Plugável (`Kraken`/`Oodle`) | [84_META_INFO](84_META_INFO.md) | [84_META_STATUS](84_META_STATUS.md) | Concluída (100%) |
| **85** | Parser de `PT_SCE_DYNLIBDATA` (`DT_SCE_*`) no `BinaryLoader` | [85_META_INFO](85_META_INFO.md) | [85_META_STATUS](85_META_STATUS.md) | Concluída (100%) |
| **86** | Expansão de NIDs Reais e Descoberta de Funções (PS4/PS5) | [86_META_INFO](86_META_INFO.md) | [86_META_STATUS](86_META_STATUS.md) | Concluída (100%) |
| **87** | Suporte Inicial a Prefixos `VEX` (AVX/AVX2 `0xC4`/`0xC5`) | [87_META_INFO](87_META_INFO.md) | [87_META_STATUS](87_META_STATUS.md) | Concluída (100%) |
| **88** | Extensão `VEX` (`vucomis*`, `vcvt*`, `vsqrt*` e `[rip+disp32]`) | [88_META_INFO](88_META_INFO.md) | [88_META_STATUS](88_META_STATUS.md) | Concluída (100%) |
| **89** | Endereçamento `SIB` Completo em `ALU`/`CMP`/`VEX` | [89_META_INFO](89_META_INFO.md) | [89_META_STATUS](89_META_STATUS.md) | Concluída (100%) |
| **90** | Diagnóstico de PFS `mode = 0x0d` em `.pkg` PS4 (`CUSA47783`) | [90_META_INFO](90_META_INFO.md) | [90_META_STATUS](90_META_STATUS.md) | Concluída (100%) |
| **91** | Histograma de bytes de opcode não decodificados no `--coverage` | [91_META_INFO](91_META_INFO.md) | [91_META_STATUS](91_META_STATUS.md) | Concluída (100%) |
| **92** | Instruções de adição byte `0x00` / `0x02` no lifter | [92_META_INFO](92_META_INFO.md) | [92_META_STATUS](92_META_STATUS.md) | Concluída (100%) |
| **93** | No-op multi-byte `0F 1F /0` no lifter | [93_META_INFO](93_META_INFO.md) | [93_META_STATUS](93_META_STATUS.md) | Concluída (100%) |
| **94** | PUSH `FF /6` com registrador e endereço SIB | [94_META_INFO](94_META_INFO.md) | [94_META_STATUS](94_META_STATUS.md) | Concluída (100%) |
| **95** | Distribuição das extensões ModRM desconhecidas para opcode `0xFF` | [95_META_INFO](95_META_INFO.md) | [95_META_STATUS](95_META_STATUS.md) | Concluída (100%) |
| **96** | ADD `r/m32/64, r32/64` em memória no lifter | [96_META_INFO](96_META_INFO.md) | [96_META_STATUS](96_META_STATUS.md) | Concluída (100%) |
| **97** | Histograma do opcode após prefixo `0x66` nos desconhecidos | [97_META_INFO](97_META_INFO.md) | [97_META_STATUS](97_META_STATUS.md) | Concluída (100%) |
| **98** | Prefixos de segmento ignorados em modo 64-bit | [98_META_INFO](98_META_INFO.md) | [98_META_STATUS](98_META_STATUS.md) | Concluída (100%) |
| **99** | Distribuição do segundo byte nos desconhecidos `0x0F` | [99_META_INFO](99_META_INFO.md) | [99_META_STATUS](99_META_STATUS.md) | Concluída (100%) |
| **100** | Saltos condicionais próximos `0F 80`–`0F 8F` no lifter | [100_META_INFO](100_META_INFO.md) | [100_META_STATUS](100_META_STATUS.md) | Concluída (100%) |
| **101** | Distribuição do segundo byte em desconhecidos com prefixo REX.W `0x48` | [101_META_INFO](101_META_INFO.md) | [101_META_STATUS](101_META_STATUS.md) | Concluída (100%) |
| **102** | `MOVSXD` (`REX.W + 0x63`) no Lifter | [102_META_INFO](102_META_INFO.md) | [102_META_STATUS](102_META_STATUS.md) | Concluída (100%) |
| **103** | `CMP r/m64, r64` (`REX.W + 0x39`) no Lifter | [103_META_INFO](103_META_INFO.md) | [103_META_STATUS](103_META_STATUS.md) | Concluída (100%) |
| **104** | Extensões ModRM desconhecidas em `REX.W + 0x83` | [104_META_INFO](104_META_INFO.md) | [104_META_STATUS](104_META_STATUS.md) | Concluída (100%) |
| **105** | `CMP [RIP+disp32], imm8` (`REX.W + 0x83 /7`) | [105_META_INFO](105_META_INFO.md) | [105_META_STATUS](105_META_STATUS.md) | Concluída (100%) |
| **106** | `OR r/m8, r8` e `OR r8, r/m8` (`0x08`/`0x0A`) | [106_META_INFO](106_META_INFO.md) | [106_META_STATUS](106_META_STATUS.md) | Concluída (100%) |
| **107** | `CMP EAX/RAX, imm32` (`0x3D`) | [107_META_INFO](107_META_INFO.md) | [107_META_STATUS](107_META_STATUS.md) | Concluída (100%) |
| **108** | Resolver NIDs importados do PS5 com mapa público verificado | [108_META_INFO](108_META_INFO.md) | [108_META_STATUS](108_META_STATUS.md) | Concluída (100%) |
| **109** | `memalign`/`reallocalign` para imports de alocação PS5 | [109_META_INFO](109_META_INFO.md) | [109_META_STATUS](109_META_STATUS.md) | Concluída (100%) |
| **110** | Preservar library/module nos imports ELF para resolver NIDs por contexto | [110_META_INFO](110_META_INFO.md) | [110_META_STATUS](110_META_STATUS.md) | Concluída (100%) |
| **111** | HLE de `atan2` / `atan2f` e resolução de NIDs | [111_META_INFO](111_META_INFO.md) | [111_META_STATUS](111_META_STATUS.md) | Concluída (100%) |
| **112** | HLE de formatação C `sprintf`/`snprintf` | [112_META_INFO](112_META_INFO.md) | [112_META_STATUS](112_META_STATUS.md) | Concluída (100%) |
| **113** | HLE dos locks internos C `_Locksyslock` / `_Unlocksyslock` | [113_META_INFO](113_META_INFO.md) | [113_META_STATUS](113_META_STATUS.md) | Concluída (100%) |
| **114** | HLE de atomic fetch add/sub de 32 bits | [114_META_INFO](114_META_INFO.md) | [114_META_STATUS](114_META_STATUS.md) | Concluída (100%) |
| **115** | HLE de `strncpy` / `strnlen` | [115_META_INFO](115_META_INFO.md) | [115_META_STATUS](115_META_STATUS.md) | Concluída (100%) |
| **116** | HLE de busca em memória/string (`strchr`, `strrchr`, `memchr`) | [116_META_INFO](116_META_INFO.md) | [116_META_STATUS](116_META_STATUS.md) | Concluída (100%) |
| **117** | HLE `strstr` para busca de substring | [117_META_INFO](117_META_INFO.md) | [117_META_STATUS](117_META_STATUS.md) | Concluída (100%) |
| **118** | HLE `bcmp` para comparação de memória | [118_META_INFO](118_META_INFO.md) | [118_META_STATUS](118_META_STATUS.md) | Concluída (100%) |
| **119** | HLE `strtol` com base e ponteiro final | [119_META_INFO](119_META_INFO.md) | [119_META_STATUS](119_META_STATUS.md) | Concluída (100%) |
| **120** | HLE `qsort` com comparador guest | [120_META_INFO](120_META_INFO.md) | [120_META_STATUS](120_META_STATUS.md) | Concluída (100%) |
| **121** | HLEs matemáticos `__isnan` / `__isinf` | [121_META_INFO](121_META_INFO.md) | [121_META_STATUS](121_META_STATUS.md) | Concluída (100%) |
| **122** | HLE `qsort_s` com contexto de comparador guest | [122_META_INFO](122_META_INFO.md) | [122_META_STATUS](122_META_STATUS.md) | Concluída (100%) |
| **123** | HLE `memmove` com regiões sobrepostas | [123_META_INFO](123_META_INFO.md) | [123_META_STATUS](123_META_STATUS.md) | Concluída (100%) |
| **124** | HLEs `strcasecmp` / `strncasecmp` | [124_META_INFO](124_META_INFO.md) | [124_META_STATUS](124_META_STATUS.md) | Concluída (100%) |
| **125** | HLE seguro `memset_s` | [125_META_INFO](125_META_INFO.md) | [125_META_STATUS](125_META_STATUS.md) | Concluída (100%) |
| **126** | HLE `memccpy` | [126_META_INFO](126_META_INFO.md) | [126_META_STATUS](126_META_STATUS.md) | Concluída (100%) |
| **127** | HLE `vsnprintf` com `va_list` guest | [127_META_INFO](127_META_INFO.md) | [127_META_STATUS](127_META_STATUS.md) | Concluída (100%) |
| **128** | HLEs atômicos load/store/exchange de 32 bits | [128_META_INFO](128_META_INFO.md) | [128_META_STATUS](128_META_STATUS.md) | Concluída (100%) |
| **129** | HLE `strdup` com heap guest | [129_META_INFO](129_META_INFO.md) | [129_META_STATUS](129_META_STATUS.md) | Concluída (100%) |
| **130** | HLEs stdio de leitura `fopen`/`fread`/`fseek`/`ftell`/`fclose` | [130_META_INFO](130_META_INFO.md) | [130_META_STATUS](130_META_STATUS.md) | Concluída (100%) |
| **131** | HLE matemático `cbrt` / `cbrtf` | [131_META_INFO](131_META_INFO.md) | [131_META_STATUS](131_META_STATUS.md) | Concluída (100%) |
| **132** | HLE `modf` com saída guest | [132_META_INFO](132_META_INFO.md) | [132_META_STATUS](132_META_STATUS.md) | Concluída (100%) |
| **133** | HLE seguro `sprintf_s` | [133_META_INFO](133_META_INFO.md) | [133_META_STATUS](133_META_STATUS.md) | Concluída (100%) |
| **134** | HLE libc `time` | [134_META_INFO](134_META_INFO.md) | [134_META_STATUS](134_META_STATUS.md) | Concluída (100%) |
| **135** | HLEs atômicos compare-exchange de 32 bits | [135_META_INFO](135_META_INFO.md) | [135_META_STATUS](135_META_STATUS.md) | Concluída (100%) |
| **136** | HLE C++ `uncaught_exception` | [136_META_INFO](136_META_INFO.md) | [136_META_STATUS](136_META_STATUS.md) | Concluída (100%) |
| **137** | HLEs matemáticos `fabs` / `floor` / `ceil` | [137_META_INFO](137_META_INFO.md) | [137_META_STATUS](137_META_STATUS.md) | Concluída (100%) |
| **138** | HLE `modff` com saída float guest | [138_META_INFO](138_META_INFO.md) | [138_META_STATUS](138_META_STATUS.md) | Concluída (100%) |
| **139** | HLE `__atomic_compare_exchange_4` | [139_META_INFO](139_META_INFO.md) | [139_META_STATUS](139_META_STATUS.md) | Concluída (100%) |
| **140** | HLE stdio `fwrite` e abertura para escrita | [140_META_INFO](140_META_INFO.md) | [140_META_STATUS](140_META_STATUS.md) | Concluída (100%) |
| **141** | HLE stdio `fflush` | [141_META_INFO](141_META_INFO.md) | [141_META_STATUS](141_META_STATUS.md) | Concluída (100%) |
| **142** | HLE `sscanf` para conversões comuns | [142_META_INFO](142_META_INFO.md) | [142_META_STATUS](142_META_STATUS.md) | Concluída (100%) |
| **143** | HLEs stdio `fgetc` / `fputc` | [143_META_INFO](143_META_INFO.md) | [143_META_STATUS](143_META_STATUS.md) | Concluída (100%) |
| **144** | HLE stdio `vfprintf` com `va_list` guest | [144_META_INFO](144_META_INFO.md) | [144_META_STATUS](144_META_STATUS.md) | Concluída (100%) |
| **145** | HLE UTC `gmtime` | [145_META_INFO](145_META_INFO.md) | [145_META_STATUS](145_META_STATUS.md) | Concluída (100%) |
| **146** | HLE C++ `operator delete` alinhado | [146_META_INFO](146_META_INFO.md) | [146_META_STATUS](146_META_STATUS.md) | Concluída (100%) |
| **147** | Diagnóstico de `__cxa_pure_virtual` | [147_META_INFO](147_META_INFO.md) | [147_META_STATUS](147_META_STATUS.md) | Concluída (100%) |
| **148** | Diagnóstico de `__cxa_rethrow_primary_exception` | [148_META_INFO](148_META_INFO.md) | [148_META_STATUS](148_META_STATUS.md) | Concluída (100%) |
| **149** | Diagnóstico de `std::terminate` | [149_META_INFO](149_META_INFO.md) | [149_META_STATUS](149_META_STATUS.md) | Concluída (100%) |
| **150** | Diagnóstico C++ bad allocation | [150_META_INFO](150_META_INFO.md) | [150_META_STATUS](150_META_STATUS.md) | Concluída (100%) |
| **151** | Diagnóstico de C++ length error | [151_META_INFO](151_META_INFO.md) | [151_META_STATUS](151_META_STATUS.md) | Concluída (100%) |
| **152** | Incremento de refcount de exceção C++ | [152_META_INFO](152_META_INFO.md) | [152_META_STATUS](152_META_STATUS.md) | Concluída (100%) |
| **153** | Decremento de refcount de exceção C++ | [153_META_INFO](153_META_INFO.md) | [153_META_STATUS](153_META_STATUS.md) | Concluída (100%) |
| **154** | Diagnóstico C++ out of range | [154_META_INFO](154_META_INFO.md) | [154_META_STATUS](154_META_STATUS.md) | Concluída (100%) |
| **155** | Conversão C++ unsigned `_Stoul` | [155_META_INFO](155_META_INFO.md) | [155_META_STATUS](155_META_STATUS.md) | Concluída (100%) |
| **156** | Diagnóstico guest `abort` | [156_META_INFO](156_META_INFO.md) | [156_META_STATUS](156_META_STATUS.md) | Concluída (100%) |
| **157** | Diagnóstico `std::bad_function_call` | [157_META_INFO](157_META_INFO.md) | [157_META_STATUS](157_META_STATUS.md) | Concluída (100%) |
| **158** | HLE `std::_Execute_once` guest | [158_META_INFO](158_META_INFO.md) | [158_META_STATUS](158_META_STATUS.md) | Concluída (100%) |
| **159** | HLE `strtod` guest | [159_META_INFO](159_META_INFO.md) | [159_META_STATUS](159_META_STATUS.md) | Concluída (100%) |
| **160** | HLE guest `wcslen` | [160_META_INFO](160_META_INFO.md) | [160_META_STATUS](160_META_STATUS.md) | Concluída (100%) |
| **161** | HLE guest `wcscmp` | [161_META_INFO](161_META_INFO.md) | [161_META_STATUS](161_META_STATUS.md) | Concluída (100%) |
| **162** | HLE guest `strspn` | [162_META_INFO](162_META_INFO.md) | [162_META_STATUS](162_META_STATUS.md) | Concluída (100%) |
| **163** | HLE guest `strtok` | [163_META_INFO](163_META_INFO.md) | [163_META_STATUS](163_META_STATUS.md) | Concluída (100%) |
| **164** | Tabela guest `_Getpctype` | [164_META_INFO](164_META_INFO.md) | [164_META_STATUS](164_META_STATUS.md) | Concluída (100%) |
| **165** | Tabela guest `_Getptolower` | [165_META_INFO](165_META_INFO.md) | [165_META_STATUS](165_META_STATUS.md) | Concluída (100%) |
| **166** | Tabela guest `_Getptoupper` | [166_META_INFO](166_META_INFO.md) | [166_META_STATUS](166_META_STATUS.md) | Concluída (100%) |
| **167** | HLE PS5 `sceNetCtlGetInfo` | [167_META_INFO](167_META_INFO.md) | [167_META_STATUS](167_META_STATUS.md) | Em Andamento |
| **180** | Destravar análise PS4 CUSA47783 | [180_META_INFO](180_META_INFO.md) | [180_META_STATUS](180_META_STATUS.md) | Parcial — análise e build gerado disponíveis |
| **181** | Lacunas RIP-relative e libc PS4/PS5 | [181_META_INFO](181_META_INFO.md) | [181_META_STATUS](181_META_STATUS.md) | Parcial — PS4 97,83%, PS5 96,19% |
| **182** | POSIX PS4 e categoria iostream PS5 | [182_META_INFO](182_META_INFO.md) | [182_META_STATUS](182_META_STATUS.md) | Concluída — uma lacuna por plataforma |
| **183** | Timer Orbis PS4 e MOV byte-immediate PS5 | [183_META_INFO](183_META_INFO.md) | [183_META_STATUS](183_META_STATUS.md) | Concluída — uma lacuna por plataforma |
| **184** | Trylock POSIX PS4 e destrutor runtime_error PS5 | [184_META_INFO](184_META_INFO.md) | [184_META_STATUS](184_META_STATUS.md) | Concluída — uma lacuna por plataforma |
| **185** | HLE `strcat` compartilhado PS4/PS5 | [185_META_INFO](185_META_INFO.md) | [185_META_STATUS](185_META_STATUS.md) | Concluída — PS4 e PS5 |
| **186** | `sceKernelPread` no VFS PS4/PS5 | [186_META_INFO](186_META_INFO.md) | [186_META_STATUS](186_META_STATUS.md) | Concluída — PS4 e PS5 |
| **187** | HLE `strncat` compartilhado PS4/PS5 | [187_META_INFO](187_META_INFO.md) | [187_META_STATUS](187_META_STATUS.md) | Concluída — PS4 e PS5 |
| **188** | HLE `setenv` PS4/PS5 | [188_META_INFO](188_META_INFO.md) | [188_META_STATUS](188_META_STATUS.md) | Concluída — PS4 e PS5 |
| **189** | HLE `sincos`/`sincosf` PS4/PS5 | [189_META_INFO](189_META_INFO.md) | [189_META_STATUS](189_META_STATUS.md) | Concluída — PS4 e PS5 |
| **190** | HLE `__isfinitef` PS4/PS5 | [190_META_INFO](190_META_INFO.md) | [190_META_STATUS](190_META_STATUS.md) | Concluída — PS4 e PS5 |
| **191** | HLE `__udivti3` PS4/PS5 | [191_META_INFO](191_META_INFO.md) | [191_META_STATUS](191_META_STATUS.md) | Concluída — PS4 e PS5 |
| **192** | HLE `strtoull` PS4/PS5 | [192_META_INFO](192_META_INFO.md) | [192_META_STATUS](192_META_STATUS.md) | Concluída — PS4 e PS5 |
| **193** | HLE `std::locale::facet::_Register` PS4/PS5 | [193_META_INFO](193_META_INFO.md) | [193_META_STATUS](193_META_STATUS.md) | Concluída — PS4 e PS5 |
| **194** | `std::locale` global PS4/PS5 | [194_META_INFO](194_META_INFO.md) | [194_META_STATUS](194_META_STATUS.md) | Concluída — PS4 e PS5 |
| **195** | Mapeamento da imagem gerada PS4/PS5 | [195_META_INFO](195_META_INFO.md) | [195_META_STATUS](195_META_STATUS.md) | Concluída (100%) |
| **196** | CMP relativo a RIP | [196_META_INFO](196_META_INFO.md) | [196_META_STATUS](196_META_STATUS.md) | Concluída (100%) |
| **197** | MOV imediato de 16 bits relativo a RIP | [197_META_INFO](197_META_INFO.md) | [197_META_STATUS](197_META_STATUS.md) | Concluída (100%) |
| **198** | MOV relativo a RIP | [198_META_INFO](198_META_INFO.md) | [198_META_STATUS](198_META_STATUS.md) | Concluída (100%) |
| **199** | Pilha de chamadas convidadas | [199_META_INFO](199_META_INFO.md) | [199_META_STATUS](199_META_STATUS.md) | Concluída (100%) |
| **200** | Argumentos de inicialização convidados | [200_META_INFO](200_META_INFO.md) | [200_META_STATUS](200_META_STATUS.md) | Concluída (100%) |
| **201** | Operações VEX relativas a RIP | [201_META_INFO](201_META_INFO.md) | [201_META_STATUS](201_META_STATUS.md) | Concluída (100%) |
| **202** | MOVZX relativo a RIP | [202_META_INFO](202_META_INFO.md) | [202_META_STATUS](202_META_STATUS.md) | Concluída (100%) |
| **203** | Chamadas diretas a thunks PLT | [203_META_INFO](203_META_INFO.md) | [203_META_STATUS](203_META_STATUS.md) | Concluída (100%) |
| **204** | Decodificação do inicializador | [204_META_INFO](204_META_INFO.md) | [204_META_STATUS](204_META_STATUS.md) | Concluída (100%) |
| **205** | VMOVLPS relativo a RIP | [205_META_INFO](205_META_INFO.md) | [205_META_STATUS](205_META_STATUS.md) | Concluída (100%) |
| **206** | VSHUFPS entre registradores | [206_META_INFO](206_META_INFO.md) | [206_META_STATUS](206_META_STATUS.md) | Concluída (100%) |
| **207** | VDPPS entre registradores | [207_META_INFO](207_META_INFO.md) | [207_META_STATUS](207_META_STATUS.md) | Concluída (100%) |
| **208** | Comparação flutuante relativa a RIP | [208_META_INFO](208_META_INFO.md) | [208_META_STATUS](208_META_STATUS.md) | Concluída (100%) |
| **209** | Aritmética VEX empacotada | [209_META_INFO](209_META_INFO.md) | [209_META_STATUS](209_META_STATUS.md) | Concluída (100%) |
| **210** | Verificação rápida de função | [210_META_INFO](210_META_INFO.md) | [210_META_STATUS](210_META_STATUS.md) | Concluída (100%) |
| **211** | Inserção de pista VEX | [211_META_INFO](211_META_INFO.md) | [211_META_STATUS](211_META_STATUS.md) | Concluída (100%) |
| **212** | VINSERTF128 | [212_META_INFO](212_META_INFO.md) | [212_META_STATUS](212_META_STATUS.md) | Concluída (100%) |
| **213** | VSHUFPD YMM | [213_META_INFO](213_META_INFO.md) | [213_META_STATUS](213_META_STATUS.md) | Concluída (100%) |
| **214** | Movimentos YMM | [214_META_INFO](214_META_INFO.md) | [214_META_STATUS](214_META_STATUS.md) | Concluída (100%) |
| **215** | Registro de saída da libc | [215_META_INFO](215_META_INFO.md) | [215_META_STATUS](215_META_STATUS.md) | Concluída (100%) |
| **216** | Ferramentas de diagnóstico rápido | [216_META_INFO](216_META_INFO.md) | [216_META_STATUS](216_META_STATUS.md) | Concluída (100%) |
| **217** | Encerramento da libc guest | [217_META_INFO](217_META_INFO.md) | [217_META_STATUS](217_META_STATUS.md) | Concluída (100%) |
| **218** | VMOVDQU YMM no PS4 | [218_META_INFO](218_META_INFO.md) | [218_META_STATUS](218_META_STATUS.md) | Concluída (100%) |
| **219** | CMP AL imediato | [219_META_INFO](219_META_INFO.md) | [219_META_STATUS](219_META_STATUS.md) | Concluída (100%) |
| **220** | MOVSX de memória | [220_META_INFO](220_META_INFO.md) | [220_META_STATUS](220_META_STATUS.md) | Concluída (100%) |
| **221** | CMP de registradores de 8 bits | [221_META_INFO](221_META_INFO.md) | [221_META_STATUS](221_META_STATUS.md) | Concluída (100%) |
| **222** | Saltos condicionais curtos | [222_META_INFO](222_META_INFO.md) | [222_META_STATUS](222_META_STATUS.md) | Concluída (100%) |
| **223** | VMOVD e VMOVQ | [223_META_INFO](223_META_INFO.md) | [223_META_STATUS](223_META_STATUS.md) | Concluída (100%) |
| **224** | VPSHUFD | [224_META_INFO](224_META_INFO.md) | [224_META_STATUS](224_META_STATUS.md) | Concluída (100%) |
| **225** | VMOVDQU de memória | [225_META_INFO](225_META_INFO.md) | [225_META_STATUS](225_META_STATUS.md) | Concluída (100%) |
| **226** | VEXTRACTPS e UD2 | [226_META_INFO](226_META_INFO.md) | [226_META_STATUS](226_META_STATUS.md) | Concluída (100%) |
| **227** | Callbacks e VBROADCASTSS | [227_META_INFO](227_META_INFO.md) | [227_META_STATUS](227_META_STATUS.md) | Concluída (100%) |
| **228** | VUNPCKLPS e geração PS4 | [228_META_INFO](228_META_INFO.md) | [228_META_STATUS](228_META_STATUS.md) | Concluída (100%) |
| **229** | Thunks de importação | [229_META_INFO](229_META_INFO.md) | [229_META_STATUS](229_META_STATUS.md) | Concluída (100%) |
| **230** | Atributos de mutex e VMOVLHPS | [230_META_INFO](230_META_INFO.md) | [230_META_STATUS](230_META_STATUS.md) | Concluída (100%) |
| **231** | Protocolo de mutex e VSQRTPS | [231_META_INFO](231_META_INFO.md) | [231_META_STATUS](231_META_STATUS.md) | Concluída (100%) |
| **232** | Semáforos pthread e VANDPS | [232_META_INFO](232_META_INFO.md) | [232_META_STATUS](232_META_STATUS.md) | Concluída (100%) |
| **233** | Canário PS4 e mutex PS5 | [233_META_INFO](233_META_INFO.md) | [233_META_STATUS](233_META_STATUS.md) | Concluída (100%) |
| **234** | Afinidade PS4 e importação PS5 | [234_META_INFO](234_META_INFO.md) | [234_META_STATUS](234_META_STATUS.md) | Concluída (100%) |
| **235** | Prioridade PS4 e consulta virtual PS5 | [235_META_INFO](235_META_INFO.md) | [235_META_STATUS](235_META_STATUS.md) | Concluída (100%) |
| **236** | Pasta de dados PS4 e memória direta PS5 | [236_META_INFO](236_META_INFO.md) | [236_META_STATUS](236_META_STATUS.md) | Concluída (100%) |
| **237** | Metadados SELF e memória direta | [237_META_INFO](237_META_INFO.md) | [237_META_STATUS](237_META_STATUS.md) | Concluída (100%) |
| **238** | Chamadas internas e exports IL2CPP | [238_META_INFO](238_META_INFO.md) | [238_META_STATUS](238_META_STATUS.md) | Concluída (100%) |
| **239** | Ligação estática de módulo e import PS5 | [239_META_INFO](239_META_INFO.md) | [239_META_STATUS](239_META_STATUS.md) | Concluída (100%) |
| **240** | Alocação C++ e memória PS5 | [240_META_INFO](240_META_INFO.md) | [240_META_STATUS](240_META_STATUS.md) | Concluída (100%) |
| **241** | Origem dos ponteiros inválidos | [241_META_INFO](241_META_INFO.md) | [241_META_STATUS](241_META_STATUS.md) | Concluída (100%) |
| **242** | Inicialização pthread e operações de byte | [242_META_INFO](242_META_INFO.md) | [242_META_STATUS](242_META_STATUS.md) | Concluída (100%) |
| **243** | Falha de mutex e ponteiro inválido | [243_META_INFO](243_META_INFO.md) | [243_META_STATUS](243_META_STATUS.md) | Concluída (100%) |
| **244** | Estado de registradores na inicialização | [244_META_INFO](244_META_INFO.md) | [244_META_STATUS](244_META_STATUS.md) | Concluída (100%) |
| **245** | Diagnóstico dos acessos inválidos no runtime | [245_META_INFO](245_META_INFO.md) | [245_META_STATUS](245_META_STATUS.md) | Concluída (100%) |
| **246** | Progresso da inicialização real | [246_META_INFO](246_META_INFO.md) | [246_META_STATUS](246_META_STATUS.md) | Concluída (100%) |
| **247** | Instruções na inicialização dos dois jogos | [247_META_INFO](247_META_INFO.md) | [247_META_STATUS](247_META_STATUS.md) | Concluída (100%) |
| **248** | VBROADCASTF128 nos dois jogos | [248_META_INFO](248_META_INFO.md) | [248_META_STATUS](248_META_STATUS.md) | Concluída (100%) |
| **249** | Import IL2CPP nos dois jogos | [249_META_INFO](249_META_INFO.md) | [249_META_STATUS](249_META_STATUS.md) | Concluída (100%) |
| **250** | JRCXZ e VPEXTRB nos dois jogos | [250_META_INFO](250_META_INFO.md) | [250_META_STATUS](250_META_STATUS.md) | Concluída (100%) |
| **251** | BEXTR no PS4 e no PRX PS5 | [251_META_INFO](251_META_INFO.md) | [251_META_STATUS](251_META_STATUS.md) | Concluída (100%) |
| **252** | LOOP no PS4 e no PRX PS5 | [252_META_INFO](252_META_INFO.md) | [252_META_STATUS](252_META_STATUS.md) | Concluída (100%) |
| **253** | CMPXCHG16B no PS4 e RSP do PRX PS5 | [253_META_INFO](253_META_INFO.md) | [253_META_STATUS](253_META_STATUS.md) | Concluída (100%) |
| **254** | IMUL no PS4 e canário de pilha PS5 | [254_META_INFO](254_META_INFO.md) | [254_META_STATUS](254_META_STATUS.md) | Concluída (100%) |
| **255** | Import PS4 e inicialização de módulo PS5 | [255_META_INFO](255_META_INFO.md) | [255_META_STATUS](255_META_STATUS.md) | Concluída (100%) |
| **256** | VANDPS PS4 e preservação ABI em chamadas PS5 | [256_META_INFO](256_META_INFO.md) | [256_META_STATUS](256_META_STATUS.md) | Concluída (100%) |
| **257** | Import PS4 e comparação RIP-relative PS5 | [257_META_INFO](257_META_INFO.md) | [257_META_STATUS](257_META_STATUS.md) | Concluída (100%) |
| **258** | CMPXCHG16B RIP-relative PS4 e AND RAX, imm32 PS5 | [258_META_INFO](258_META_INFO.md) | [258_META_STATUS](258_META_STATUS.md) | Concluída (100%) |
| **259** | Falha de ponteiro PS4 e escrita inválida PS5 | [259_META_INFO](259_META_INFO.md) | [259_META_STATUS](259_META_STATUS.md) | Em andamento |
| **260** | EKPFS externa para abrir o PKG do Limbo | [260_META_INFO](260_META_INFO.md) | [260_META_STATUS](260_META_STATUS.md) | Concluída (100%) |
| **261** | Descriptografia e extração do PFS real do Limbo | [261_META_INFO](261_META_INFO.md) | [261_META_STATUS](261_META_STATUS.md) | Concluída (100%) |
| **262** | XOR registrador/imediato e inicialização do Limbo | [262_META_INFO](262_META_INFO.md) | [262_META_STATUS](262_META_STATUS.md) | Concluída (100%) |
| **263** | Origem do endereço virtual inválido no Limbo | [263_META_INFO](263_META_INFO.md) | [263_META_STATUS](263_META_STATUS.md) | Concluída (100%) |
| **264** | Import `sceKernelReadTsc` do Limbo | [264_META_INFO](264_META_INFO.md) | [264_META_STATUS](264_META_STATUS.md) | Concluída (100%) |
| **265** | Inicialização de `std::ios_base` no Limbo | [265_META_INFO](265_META_INFO.md) | [265_META_STATUS](265_META_STATUS.md) | Concluída (100%) |
| **266** | Inicialização de `_Winit` no Limbo | [266_META_INFO](266_META_INFO.md) | [266_META_STATUS](266_META_STATUS.md) | Concluída (100%) |
| **267** | `ADD` RIP-relative em `sub_193020` | [267_META_INFO](267_META_INFO.md) | [267_META_STATUS](267_META_STATUS.md) | Concluída (100%) |
| **268** | Leitura correta de `FS:[0]` no bootstrap do Limbo | [268_META_INFO](268_META_INFO.md) | [268_META_STATUS](268_META_STATUS.md) | Concluída (100%) |
| **269** | `MOV AL, [RIP+disp32]` no fallthrough do Limbo | [269_META_INFO](269_META_INFO.md) | [269_META_STATUS](269_META_STATUS.md) | Concluída (100%) |
| **270** | Diagnóstico do ponteiro inválido de Config no Limbo | [270_META_INFO](270_META_INFO.md) | [270_META_STATUS](270_META_STATUS.md) | Concluída (100%) |
| **271** | Extração dos recursos do PFS interno do Limbo | [271_META_INFO](271_META_INFO.md) | [271_META_STATUS](271_META_STATUS.md) | Concluída (100%) |
| **272** | Endereçamento SIB de MOV imediato no Limbo | [272_META_INFO](272_META_INFO.md) | [272_META_STATUS](272_META_STATUS.md) | Concluída (100%) |
| **273** | REX.B em MOV imediato e string Config no Limbo | [273_META_INFO](273_META_INFO.md) | [273_META_STATUS](273_META_STATUS.md) | Concluída (100%) |
| **274** | Import `operator new[]` do Limbo | [274_META_INFO](274_META_INFO.md) | [274_META_STATUS](274_META_STATUS.md) | Concluída (100%) |
| **275** | Ponteiro de string em `strcmp` no bootstrap do Limbo | [275_META_INFO](275_META_INFO.md) | [275_META_STATUS](275_META_STATUS.md) | Em andamento |
| **276** | Progresso do bootstrap do Limbo em `sub_2ed090` | [276_META_INFO](276_META_INFO.md) | [276_META_STATUS](276_META_STATUS.md) | Em andamento |
| **277** | Logs UTF-8 do runtime no console do Limbo | [277_META_INFO](277_META_INFO.md) | [277_META_STATUS](277_META_STATUS.md) | Concluída |
| **278** | Entrada adicional para salto indireto do Limbo | [278_META_INFO](278_META_INFO.md) | [278_META_STATUS](278_META_STATUS.md) | Concluída (100%) |
| **279** | Origem guest dos alvos `Vtable` inválidos | [279_META_INFO](279_META_INFO.md) | [279_META_STATUS](279_META_STATUS.md) | Concluída (100%) |
| **280** | MOV CL, DL e chamada virtual do Limbo | [280_META_INFO](280_META_INFO.md) | [280_META_STATUS](280_META_STATUS.md) | Concluída |
| **281** | OR de memória no alocador do Limbo | [281_META_INFO](281_META_INFO.md) | [281_META_STATUS](281_META_STATUS.md) | Concluída (100%) |
| **282** | Flags de ADD no bootstrap do Limbo | [282_META_INFO](282_META_INFO.md) | [282_META_STATUS](282_META_STATUS.md) | Concluída (100%) |
| **283** | Flags de `TEST r32, r32` no bootstrap do Limbo | [283_META_INFO](283_META_INFO.md) | [283_META_STATUS](283_META_STATUS.md) | Concluída (100%) |
| **284** | Alvos indiretos e leitura inválida no bootstrap do Limbo | [284_META_INFO](284_META_INFO.md) | [284_META_STATUS](284_META_STATUS.md) | Concluída (100%) |
| **285** | `OR EAX, imm32` no bootstrap do Limbo | [285_META_INFO](285_META_INFO.md) | [285_META_STATUS](285_META_STATUS.md) | Concluída (100%) |
| **286** | Ponteiro inválido em `0x362D40` no bootstrap do Limbo | [286_META_INFO](286_META_INFO.md) | [286_META_STATUS](286_META_STATUS.md) | Concluída (100%) |
| **287** | Import `scePthreadAttrInit` no bootstrap do Limbo | [287_META_INFO](287_META_INFO.md) | [287_META_STATUS](287_META_STATUS.md) | Concluída (100%) |
| **288** | Import `scePthreadAttrSetstacksize` no bootstrap do Limbo | [288_META_INFO](288_META_INFO.md) | [288_META_STATUS](288_META_STATUS.md) | Concluída (100%) |
| **289** | Import `scePthreadAttrSetschedparam` no bootstrap do Limbo | [289_META_INFO](289_META_INFO.md) | [289_META_STATUS](289_META_STATUS.md) | Concluída (100%) |
| **290** | Import `scePthreadAttrDestroy` no bootstrap do Limbo | [290_META_INFO](290_META_INFO.md) | [290_META_STATUS](290_META_STATUS.md) | Concluída (100%) |
| **291** | Destinos indiretos e leitura inválida em `0x7f0ce` no Limbo | [291_META_INFO](291_META_INFO.md) | [291_META_STATUS](291_META_STATUS.md) | Concluída (100%) |
| **292** | Leitura inválida em `0x17bf47` no bootstrap do Limbo | [292_META_INFO](292_META_INFO.md) | [292_META_STATUS](292_META_STATUS.md) | Concluída (100%) |
| **293** | Import `vsprintf` no bootstrap do Limbo | [293_META_INFO](293_META_INFO.md) | [293_META_STATUS](293_META_STATUS.md) | Concluída (100%) |
| **294** | Destinos indiretos e leitura inválida em `0x1a8f00` no Limbo | [294_META_INFO](294_META_INFO.md) | [294_META_STATUS](294_META_STATUS.md) | Concluída (100%) |
| **295** | Import `sceKernelCreateEventFlag` no bootstrap do Limbo | [295_META_INFO](295_META_INFO.md) | [295_META_STATUS](295_META_STATUS.md) | Concluída (100%) |
| **296** | Import `sceKernelSetEventFlag` no bootstrap do Limbo | [296_META_INFO](296_META_INFO.md) | [296_META_STATUS](296_META_STATUS.md) | Concluída (100%) |
| **297** | Leitura inválida em `0x1a968c` e destinos indiretos no Limbo | [297_META_INFO](297_META_INFO.md) | [297_META_STATUS](297_META_STATUS.md) | Concluída (100%) |
| **298** | Import `ldiv` no bootstrap do Limbo | [298_META_INFO](298_META_INFO.md) | [298_META_STATUS](298_META_STATUS.md) | Concluída (100%) |
| **299** | Leitura inválida em `0x3bfc0` no bootstrap do Limbo | [299_META_INFO](299_META_INFO.md) | [299_META_STATUS](299_META_STATUS.md) | Concluída (100%) |
| **300** | Leitura inválida em `0x1a62fd` no bootstrap do Limbo | [300_META_INFO](300_META_INFO.md) | [300_META_STATUS](300_META_STATUS.md) | Concluída (100%) |
| **301** | Leitura inválida em `0x1bb133` no bootstrap do Limbo | [301_META_INFO](301_META_INFO.md) | [301_META_STATUS](301_META_STATUS.md) | Em andamento |
| **302** | Resolver recurso `White.gnf` armazenado no pacote do Limbo | [302_META_INFO](302_META_INFO.md) | [302_META_STATUS](302_META_STATUS.md) | Concluída (100%) |
| **303** | Lifter de `ADD AL, imm8` no bootstrap do Limbo | [303_META_INFO](303_META_INFO.md) | [303_META_STATUS](303_META_STATUS.md) | Concluída (100%) |
| **304** | Investigar falha de despacho indireto em `0x2fde3` no Limbo | [304_META_INFO](304_META_INFO.md) | [304_META_STATUS](304_META_STATUS.md) | Concluída (100%) |
| **305** | Leitura inválida em `0x1bb133` após os novos seeds do Limbo | [305_META_INFO](305_META_INFO.md) | [305_META_STATUS](305_META_STATUS.md) | Concluída (100%) |
| **306** | Ponteiro TLS inválido em `0x1932e3` no bootstrap do Limbo | [306_META_INFO](306_META_INFO.md) | [306_META_STATUS](306_META_STATUS.md) | Concluída (100%) |
| **307** | Argumentos de texto no despacho de `0x1bb133` no Limbo | [307_META_INFO](307_META_INFO.md) | [307_META_STATUS](307_META_STATUS.md) | Concluída (100%) |
| **308** | Alvo explícito do Limbo nas ferramentas | [308_META_INFO](308_META_INFO.md) | [308_META_STATUS](308_META_STATUS.md) | Concluída (100%) |
| **309** | Corrigir o trace do Limbo em caminhos com espaços | [309_META_INFO](309_META_INFO.md) | [309_META_STATUS](309_META_STATUS.md) | Concluída (100%) |
| **310** | Atualizar flags de `ADD reg, reg` no Limbo | [310_META_INFO](310_META_INFO.md) | [310_META_STATUS](310_META_STATUS.md) | Concluída (100%) |
| **311** | Preservar seeds no build do Limbo | [311_META_INFO](311_META_INFO.md) | [311_META_STATUS](311_META_STATUS.md) | Concluída (100%) |
| **312** | Recuperar o destino da vtable `0x1936d0` | [312_META_INFO](312_META_INFO.md) | [312_META_STATUS](312_META_STATUS.md) | Concluída (100%) |
| **313** | Persistir seeds validadas do Limbo | [313_META_INFO](313_META_INFO.md) | [313_META_STATUS](313_META_STATUS.md) | Concluída (100%) |
| **314** | Registrar destinos vtable pendentes em `0x2df2ff` | [314_META_INFO](314_META_INFO.md) | [314_META_STATUS](314_META_STATUS.md) | Concluída (100%) |
| **315** | Rastrear salto virtual antes da escrita inválida em `0x7dbe8` | [315_META_INFO](315_META_INFO.md) | [315_META_STATUS](315_META_STATUS.md) | Concluída (100%) |
| **316** | Registrar alvos vtable pendentes após `0x2df2ff` | [316_META_INFO](316_META_INFO.md) | [316_META_STATUS](316_META_STATUS.md) | Concluída (100%) |
| **317** | Rastrear destino vtable inválido em `0x73077` | [317_META_INFO](317_META_INFO.md) | [317_META_STATUS](317_META_STATUS.md) | Concluída (100%) |
| **318** | Resolver wrappers vtable do Limbo | [318_META_INFO](318_META_INFO.md) | [318_META_STATUS](318_META_STATUS.md) | Concluída (100%) |
| **319** | Registrar o método vtable `0x2fb60` | [319_META_INFO](319_META_INFO.md) | [319_META_STATUS](319_META_STATUS.md) | Concluída (100%) |
| **320** | Registrar o alvo vtable `0x30720` | [320_META_INFO](320_META_INFO.md) | [320_META_STATUS](320_META_STATUS.md) | Concluída (100%) |
| **321** | Registrar o alvo vtable `0x197cb0` | [321_META_INFO](321_META_INFO.md) | [321_META_STATUS](321_META_STATUS.md) | Concluída (100%) |
| **322** | Registrar o alvo de salto `0x2c6c0` | [322_META_INFO](322_META_INFO.md) | [322_META_STATUS](322_META_STATUS.md) | Concluída (100%) |
| **323** | Registrar o alvo de salto `0x2c7a0` | [323_META_INFO](323_META_INFO.md) | [323_META_STATUS](323_META_STATUS.md) | Concluída (100%) |
| **324** | Registrar o alvo vtable `0x2c470` | [324_META_INFO](324_META_INFO.md) | [324_META_STATUS](324_META_STATUS.md) | Concluída (100%) |
| **325** | Registrar o destino `0x2c6d0` do salto por registrador | [325_META_INFO](325_META_INFO.md) | [325_META_STATUS](325_META_STATUS.md) | Concluída (100%) |
| **326** | Registrar o destino vtable `0x18d010` | [326_META_INFO](326_META_INFO.md) | [326_META_STATUS](326_META_STATUS.md) | Concluída (100%) |
| **327** | Registrar o alvo vtable `0x18d060` | [327_META_INFO](327_META_INFO.md) | [327_META_STATUS](327_META_STATUS.md) | Concluída (100%) |
| **328** | Registrar o alvo vtable `0x18d080` | [328_META_INFO](328_META_INFO.md) | [328_META_STATUS](328_META_STATUS.md) | Concluída (100%) |
| **329** | Registrar o alvo vtable `0x18cf70` | [329_META_INFO](329_META_INFO.md) | [329_META_STATUS](329_META_STATUS.md) | Concluída (100%) |
| **330** | Emitir destinos da jump table `0x1bafb8` | [330_META_INFO](330_META_INFO.md) | [330_META_STATUS](330_META_STATUS.md) | Concluída (100%) |
| **331** | Registrar o destino `0x1bb678` do salto indireto | [331_META_INFO](331_META_INFO.md) | [331_META_STATUS](331_META_STATUS.md) | Concluída (100%) |
| **332** | Registrar o alvo vtable `0x1bba00` | [332_META_INFO](332_META_INFO.md) | [332_META_STATUS](332_META_STATUS.md) | Concluída (100%) |
| **333** | Registrar o alvo vtable `0x3aca0` | [333_META_INFO](333_META_INFO.md) | [333_META_STATUS](333_META_STATUS.md) | Concluída (100%) |
| **334** | Registrar o destino `0x1b7b60` da chamada por registrador | [334_META_INFO](334_META_INFO.md) | [334_META_STATUS](334_META_STATUS.md) | Concluída (100%) |
| **335** | Registrar o alvo vtable `0x3ebc0` | [335_META_INFO](335_META_INFO.md) | [335_META_STATUS](335_META_STATUS.md) | Concluída (100%) |
| **336** | Registrar o destino `0x1b7920` da chamada por registrador | [336_META_INFO](336_META_INFO.md) | [336_META_STATUS](336_META_STATUS.md) | Concluída (100%) |
| **337** | Registrar o alvo vtable `0x1b94d0` | [337_META_INFO](337_META_INFO.md) | [337_META_STATUS](337_META_STATUS.md) | Concluída (100%) |
| **338** | Registrar o alvo vtable `0x1b8ed0` | [338_META_INFO](338_META_INFO.md) | [338_META_STATUS](338_META_STATUS.md) | Concluída (100%) |
| **339** | Registrar o alvo vtable `0x2d190` | [339_META_INFO](339_META_INFO.md) | [339_META_STATUS](339_META_STATUS.md) | Concluída (100%) |
| **340** | Registrar o alvo vtable `0x18c4f0` | [340_META_INFO](340_META_INFO.md) | [340_META_STATUS](340_META_STATUS.md) | Concluída (100%) |
| **341** | Registrar o alvo vtable `0x2d0f0` | [341_META_INFO](341_META_INFO.md) | [341_META_STATUS](341_META_STATUS.md) | Concluída (100%) |
| **342** | Registrar o alvo vtable `0x197b80` | [342_META_INFO](342_META_INFO.md) | [342_META_STATUS](342_META_STATUS.md) | Concluída (100%) |
| **343** | Registrar o alvo guest `0x1b9810` da chamada em `0x19387E` | [343_META_INFO](343_META_INFO.md) | [343_META_STATUS](343_META_STATUS.md) | Concluída (100%) |
| **344** | Registrar o destino guest `0x1b93f0` do salto em `0x193892` | [344_META_INFO](344_META_INFO.md) | [344_META_STATUS](344_META_STATUS.md) | Concluída (100%) |
| **345** | Registrar o alvo vtable `0x6fd20` da chamada em `0x6a6c5` | [345_META_INFO](345_META_INFO.md) | [345_META_STATUS](345_META_STATUS.md) | Concluída (100%) |
| **346** | Registrar o alvo vtable `0x3ea90` da chamada em `0x6fd86` | [346_META_INFO](346_META_INFO.md) | [346_META_STATUS](346_META_STATUS.md) | Concluída (100%) |
| **347** | Registrar o alvo vtable `0x2f4340` da chamada em `0x6a72c` | [347_META_INFO](347_META_INFO.md) | [347_META_STATUS](347_META_STATUS.md) | Concluída (100%) |
| **348** | Rastrear a leitura inválida em `0x318c5` | [348_META_INFO](348_META_INFO.md) | [348_META_STATUS](348_META_STATUS.md) | Em andamento |
| **349** | Encerrar threads guest antes de destruir o runtime | [349_META_INFO](349_META_INFO.md) | [349_META_STATUS](349_META_STATUS.md) | Concluída (100%) |
| **350** | Validar a publicação reentrante do objeto Limbo | [350_META_INFO](350_META_INFO.md) | [350_META_STATUS](350_META_STATUS.md) | Concluída (100%) |
| **351** | Preservar exports de PRX vinculado na emissão HLE | [351_META_INFO](351_META_INFO.md) | [351_META_STATUS](351_META_STATUS.md) | Concluída (100%) |
| **352** | Priorizar o alvo indireto `0x5cfd10` | [352_META_INFO](352_META_INFO.md) | [352_META_STATUS](352_META_STATUS.md) | Concluída (100%) |
| **353** | Registrar o alvo indireto `0x574950` | [353_META_INFO](353_META_INFO.md) | [353_META_STATUS](353_META_STATUS.md) | Concluída (100%) |
| **354** | Registrar o destino vtable `0x588770` | [354_META_INFO](354_META_INFO.md) | [354_META_STATUS](354_META_STATUS.md) | Concluída (100%) |
| **355** | Registrar o destino indireto `0x574AA0` de libc | [355_META_INFO](355_META_INFO.md) | [355_META_STATUS](355_META_STATUS.md) | Concluída (100%) |
| **356** | Resolver o import TLS `__tls_get_addr` | [356_META_INFO](356_META_INFO.md) | [356_META_STATUS](356_META_STATUS.md) | Concluída (100%) |
| **357** | Implementar `FXSAVE` no contexto x86-64 | [357_META_INFO](357_META_INFO.md) | [357_META_STATUS](357_META_STATUS.md) | Concluída (100%) |
| **358** | Implementar `PUSHFQ` no lifter x86-64 | [358_META_INFO](358_META_INFO.md) | [358_META_STATUS](358_META_STATUS.md) | Concluída (100%) |
| **359** | Emitir `MOV [mem16], Sreg` no lifter x86-64 | [359_META_INFO](359_META_INFO.md) | [359_META_STATUS](359_META_STATUS.md) | Concluída (100%) |
| **360** | Implementar HLE de `sigfillset` | [360_META_INFO](360_META_INFO.md) | [360_META_STATUS](360_META_STATUS.md) | Concluída (100%) |
| **361** | Implementar HLE de `sigprocmask` | [361_META_INFO](361_META_INFO.md) | [361_META_STATUS](361_META_STATUS.md) | Concluída (100%) |
| **362** | Implementar HLE de `getpagesize` | [362_META_INFO](362_META_INFO.md) | [362_META_STATUS](362_META_STATUS.md) | Concluída (100%) |
| **363** | Implementar HLE de `mmap` anônimo | [363_META_INFO](363_META_INFO.md) | [363_META_STATUS](363_META_STATUS.md) | Concluída (100%) |
| **364** | Registrar o destino guest `0x5C87F0` da chamada indireta em `0x5C8B71` | [364_META_INFO](364_META_INFO.md) | [364_META_STATUS](364_META_STATUS.md) | Concluída (100%) |
| **365** | Registrar o destino guest `0x5C8E68` do salto em `0x5C8E2B` | [365_META_INFO](365_META_INFO.md) | [365_META_STATUS](365_META_STATUS.md) | Concluída (100%) |
| **366** | Resolver `sceKernelGetModuleInfoFromAddr` do Limbo | [366_META_INFO](366_META_INFO.md) | [366_META_STATUS](366_META_STATUS.md) | Concluída (100%) |
| **367** | Resolver o import libkernel `_is_signal_return` | [367_META_INFO](367_META_INFO.md) | [367_META_STATUS](367_META_STATUS.md) | Concluída (100%) |
| **368** | Implementar HLE POSIX `msync` para o Limbo | [368_META_INFO](368_META_INFO.md) | [368_META_STATUS](368_META_STATUS.md) | Concluída (100%) |
| **369** | Registrar o destino vtable guest `0x5857E0` do Limbo | [369_META_INFO](369_META_INFO.md) | [369_META_STATUS](369_META_STATUS.md) | Concluída (100%) |
| **370** | Registrar o destino guest `0x5BEAD0` da chamada em `0x5C7902` | [370_META_INFO](370_META_INFO.md) | [370_META_STATUS](370_META_STATUS.md) | Concluída (100%) |
| **371** | Resolver o import `zE-wXIZjLoM` do Limbo | [371_META_INFO](371_META_INFO.md) | [371_META_STATUS](371_META_STATUS.md) | Concluída (100%) |
| **372** | Registrar destino guest `0x5BE6A0` da chamada em `0x5BD571` | [372_META_INFO](372_META_INFO.md) | [372_META_STATUS](372_META_STATUS.md) | Em andamento |
| **373** | Resolver `sceKernelDebugRaiseException` do Limbo | [373_META_INFO](373_META_INFO.md) | [373_META_STATUS](373_META_STATUS.md) | Concluída (100%) |
| **374** | Implementar `SETcc` com destino em memória | [374_META_INFO](374_META_INFO.md) | [374_META_STATUS](374_META_STATUS.md) | Concluída (100%) |
| **375** | Validar hipótese de escrita no startup do Limbo | [375_META_INFO](375_META_INFO.md) | [375_META_STATUS](375_META_STATUS.md) | Substituída |
| **376** | Reconhecer mutexes guest estáticos do Limbo | [376_META_INFO](376_META_INFO.md) | [376_META_STATUS](376_META_STATUS.md) | Concluída (100%) |
| **377** | Vincular `malloc` do Limbo ao HLE | [377_META_INFO](377_META_INFO.md) | [377_META_STATUS](377_META_STATUS.md) | Concluída (100%) |
| **378** | Corrigir reentrada antes da publicação de `0x516e28` | [378_META_INFO](378_META_INFO.md) | [378_META_STATUS](378_META_STATUS.md) | Concluída (100%) |
| **379** | Corrigir a ordem de criação do estado em `0x515260` | [379_META_INFO](379_META_INFO.md) | [379_META_STATUS](379_META_STATUS.md) | Concluída |
| **380** | Registrar o destino virtual `0x2F8F0` do Limbo | [380_META_INFO](380_META_INFO.md) | [380_META_STATUS](380_META_STATUS.md) | Concluída |
| **381** | Registrar o segundo destino virtual da vtable `0x4F0450` | [381_META_INFO](381_META_INFO.md) | [381_META_STATUS](381_META_STATUS.md) | Concluída |
| **382** | Localizar o encerramento antes do primeiro frame | [382_META_INFO](382_META_INFO.md) | [382_META_STATUS](382_META_STATUS.md) | Concluída |
| **383** | Medir a entrega gráfica do Limbo | [383_META_INFO](383_META_INFO.md) | [383_META_STATUS](383_META_STATUS.md) | Concluída |
| **384** | Abrir uma janela nativa no VideoOut do Limbo | [384_META_INFO](384_META_INFO.md) | [384_META_STATUS](384_META_STATUS.md) | Concluída |
| **385** | Registrar os workers do main do Limbo | [385_META_INFO](385_META_INFO.md) | [385_META_STATUS](385_META_STATUS.md) | Concluída (100%) |
| **386** | Corrigir sincronização e pilhas dos workers Limbo | [386_META_INFO](386_META_INFO.md) | [386_META_STATUS](386_META_STATUS.md) | Concluída (100%) |
| **387** | Registrar o destino virtual `0x2F7C0` do worker Limbo | [387_META_INFO](387_META_INFO.md) | [387_META_STATUS](387_META_STATUS.md) | Concluída (100%) |
| **388** | Manter a memória guest viva até o fim das threads do Limbo | [388_META_INFO](388_META_INFO.md) | [388_META_STATUS](388_META_STATUS.md) | Em andamento |
| **389** | Localizar a espera guest que mantém o Limbo ativo | [389_META_INFO](389_META_INFO.md) | [389_META_STATUS](389_META_STATUS.md) | Concluída (100%) |
| **390** | Registrar eventos gráficos durante a sessão ativa do Limbo | [390_META_INFO](390_META_INFO.md) | [390_META_STATUS](390_META_STATUS.md) | Concluída (100%) |
| **391** | Localizar a comparação de tamanho do shader do Limbo | [391_META_INFO](391_META_INFO.md) | [391_META_STATUS](391_META_STATUS.md) | Concluída (100%) |
| **392** | Identificar o registro de shader carregado pelo Limbo | [392_META_INFO](392_META_INFO.md) | [392_META_STATUS](392_META_STATUS.md) | Concluída (100%) |
| **393** | Corrigir a divergência do payload shader do Limbo | [393_META_INFO](393_META_INFO.md) | [393_META_STATUS](393_META_STATUS.md) | Substituída |
| **394** | Carregar o pacote runtime do Limbo pelo VFS | [394_META_INFO](394_META_INFO.md) | [394_META_STATUS](394_META_STATUS.md) | Concluída (100%) |
| **395** | Preservar SIB em leituras MOVZX do Limbo | [395_META_INFO](395_META_INFO.md) | [395_META_STATUS](395_META_STATUS.md) | Concluída (100%) |
| **396** | Registrar o destino indireto `0x1B920F` do Limbo | [396_META_INFO](396_META_INFO.md) | [396_META_STATUS](396_META_STATUS.md) | Concluída (100%) |
| **397** | Registrar o destino vtable `0x1B9580` do Limbo | [397_META_INFO](397_META_INFO.md) | [397_META_STATUS](397_META_STATUS.md) | Concluída (100%) |
| **398** | Registrar o destino guest `0x3B980` da chamada em `0x68471` | [398_META_INFO](398_META_INFO.md) | [398_META_STATUS](398_META_STATUS.md) | Em andamento |
| **398** | Registrar o destino guest `0x3B980` da chamada em `0x68471` | [398_META_INFO](398_META_INFO.md) | [398_META_STATUS](398_META_STATUS.md) | Concluída (100%) |
| **399** | Registrar o destino guest `0x1B7980` da chamada em `0x3B919` | [399_META_INFO](399_META_INFO.md) | [399_META_STATUS](399_META_STATUS.md) | Concluída (100%) |
| **400** | Registrar o destino vtable `0x1B9B50` da chamada em `0x1940A4` | [400_META_INFO](400_META_INFO.md) | [400_META_STATUS](400_META_STATUS.md) | Concluída (100%) |
| **401** | Registrar o destino vtable `0x1B9BF0` da chamada em `0x1B92D0` | [401_META_INFO](401_META_INFO.md) | [401_META_STATUS](401_META_STATUS.md) | Concluída (100%) |
| **402** | Registrar o destino vtable `0x1A6480` da chamada em `0x1A633E` | [402_META_INFO](402_META_INFO.md) | [402_META_STATUS](402_META_STATUS.md) | Concluída (100%) |
| **403** | Registrar o destino vtable `0x1A8590` da chamada em `0x1A64C5` | [403_META_INFO](403_META_INFO.md) | [403_META_STATUS](403_META_STATUS.md) | Concluída (100%) |
| **404** | Registrar o destino vtable `0x1B93E0` da chamada em `0x1A85FB` | [404_META_INFO](404_META_INFO.md) | [404_META_STATUS](404_META_STATUS.md) | Concluída (100%) |
| **405** | Registrar o destino vtable `0x1A8BE0` da chamada em `0x1A8663` | [405_META_INFO](405_META_INFO.md) | [405_META_STATUS](405_META_STATUS.md) | Concluída (100%) |
| **406** | Registrar o destino indireto `0x1BB7BD` da chamada em `0x1BB63E` | [406_META_INFO](406_META_INFO.md) | [406_META_STATUS](406_META_STATUS.md) | Concluída (100%) |
| **407** | Registrar o destino guest `0x1B919E` do salto em `0x1B919C` | [407_META_INFO](407_META_INFO.md) | [407_META_STATUS](407_META_STATUS.md) | Concluída (100%) |
| **408** | Registrar o destino vtable `0x3ADF0` da chamada em `0x395B5` | [408_META_INFO](408_META_INFO.md) | [408_META_STATUS](408_META_STATUS.md) | Concluída (100%) |
| **409** | Registrar o destino vtable `0x48CC0` da chamada em `0x46DF8` | [409_META_INFO](409_META_INFO.md) | [409_META_STATUS](409_META_STATUS.md) | Concluída (100%) |
| **410** | Registrar o destino vtable `0x18AEF0` da chamada em `0x196A82` | [410_META_INFO](410_META_INFO.md) | [410_META_STATUS](410_META_STATUS.md) | Concluída (100%) |
| **411** | Resolver `sceCommonDialogInitialize` no startup do Limbo | [411_META_INFO](411_META_INFO.md) | [411_META_STATUS](411_META_STATUS.md) | Concluída (100%) |
| **412** | Registrar o destino vtable `0x3D8B0` da chamada em `0x6D5C6` | [412_META_INFO](412_META_INFO.md) | [412_META_STATUS](412_META_STATUS.md) | Concluída (100%) |
| **413** | Registrar o destino indireto `0x2140B7` do salto em `0x213B2A` | [413_META_INFO](413_META_INFO.md) | [413_META_STATUS](413_META_STATUS.md) | Concluída (100%) |
| **414** | Decodificar `SHR AL, 1` (`D0 E8`) em `0x23D795` | [414_META_INFO](414_META_INFO.md) | [414_META_STATUS](414_META_STATUS.md) | Concluída (100%) |
| **415** | Registrar o destino vtable `0x3DF90` da chamada em `0x3DAF2` | [415_META_INFO](415_META_INFO.md) | [415_META_STATUS](415_META_STATUS.md) | Concluída (100%) |
| **416** | Registrar o destino vtable `0x2F45F0` da chamada em `0x2A3CA` | [416_META_INFO](416_META_INFO.md) | [416_META_STATUS](416_META_STATUS.md) | Concluída (100%) |
| **417** | Registrar o destino vtable `0x3D360` da chamada em `0x2A3DA` | [417_META_INFO](417_META_INFO.md) | [417_META_STATUS](417_META_STATUS.md) | Concluída (100%) |
| **418** | Registrar o destino vtable `0x3D280` da chamada em `0x2942B` | [418_META_INFO](418_META_INFO.md) | [418_META_STATUS](418_META_STATUS.md) | Concluída (100%) |
| **419** | Decodificar `OR R15, [RBP-0xA0]` em `0x29865` | [419_META_INFO](419_META_INFO.md) | [419_META_STATUS](419_META_STATUS.md) | Concluída (100%) |
| **420** | Registrar o destino vtable `0x3D1A0` da chamada em `0x29987` | [420_META_INFO](420_META_INFO.md) | [420_META_STATUS](420_META_STATUS.md) | Concluída (100%) |
| **421** | Registrar o destino vtable `0x3D0D0` da chamada em `0x29D95` | [421_META_INFO](421_META_INFO.md) | [421_META_STATUS](421_META_STATUS.md) | Concluída (100%) |
| **422** | Registrar o destino vtable `0x1BA6B0` da chamada em `0x3D0EE` | [422_META_INFO](422_META_INFO.md) | [422_META_STATUS](422_META_STATUS.md) | Concluída (100%) |
| **423** | Registrar o destino indireto `0x219289` do salto em `0x21920D` | [423_META_INFO](423_META_INFO.md) | [423_META_STATUS](423_META_STATUS.md) | Concluída (100%) |
| **424** | Registrar o destino vtable `0x37A1F0` da chamada em `0x2166FB` | [424_META_INFO](424_META_INFO.md) | [424_META_STATUS](424_META_STATUS.md) | Concluída (100%) |
| **425** | Decodificar `VPUNPCKHDQ` em `0x37A24C` no Limbo | [425_META_INFO](425_META_INFO.md) | [425_META_STATUS](425_META_STATUS.md) | Concluída (100%) |
| **426** | Registrar o destino vtable `0x2F45D0` da chamada em `0x29DB1` | [426_META_INFO](426_META_INFO.md) | [426_META_STATUS](426_META_STATUS.md) | Concluída (100%) |
| **427** | Respeitar o endereço de retorno após call em blocos sobrepostos | [427_META_INFO](427_META_INFO.md) | [427_META_STATUS](427_META_STATUS.md) | Concluída (100%) |
| **428** | Registrar o alvo indireto `0x2164EC` do salto em `0x2164C7` | [428_META_INFO](428_META_INFO.md) | [428_META_STATUS](428_META_STATUS.md) | Concluída (100%) |
| **429** | Registrar o destino vtable `0x39D20` da chamada em `0x1B0EC` | [429_META_INFO](429_META_INFO.md) | [429_META_STATUS](429_META_STATUS.md) | Concluída (100%) |
| **430** | Registrar o destino vtable `0x1BBEA0` da chamada em `0x1A56C0` | [430_META_INFO](430_META_INFO.md) | [430_META_STATUS](430_META_STATUS.md) | Concluída (100%) |
| **431** | Resolver `sceGnmSetPsShader` no startup do Limbo | [431_META_INFO](431_META_INFO.md) | [431_META_STATUS](431_META_STATUS.md) | Concluída (100%) |
| **432** | Resolver `sceGnmDrawInitDefaultHardwareState175` no startup | [432_META_INFO](432_META_INFO.md) | [432_META_STATUS](432_META_STATUS.md) | Concluída (100%) |
| **433** | Registrar o destino vtable `0x2EA970` da chamada em `0x1A6A30` | [433_META_INFO](433_META_INFO.md) | [433_META_STATUS](433_META_STATUS.md) | Concluída (100%) |
| **434** | Registrar o destino vtable `0x1BD200` da chamada em `0x1A44E0` | [434_META_INFO](434_META_INFO.md) | [434_META_STATUS](434_META_STATUS.md) | Concluída (100%) |
| **435** | Registrar o alvo `0x1BDD70` do salto em `0x1BD28D` | [435_META_INFO](435_META_INFO.md) | [435_META_STATUS](435_META_STATUS.md) | Concluída (100%) |
| **436** | Registrar o alvo `0x1BDBD0` do salto em `0x1BD695` | [436_META_INFO](436_META_INFO.md) | [436_META_STATUS](436_META_STATUS.md) | Concluída (100%) |
| **437** | Registrar o destino vtable `0x1BC960` da chamada em `0x1A44F0` | [437_META_INFO](437_META_INFO.md) | [437_META_STATUS](437_META_STATUS.md) | Concluída (100%) |
| **438** | Registrar o destino vtable `0x1BCA30` da chamada em `0x1A44FD` | [438_META_INFO](438_META_INFO.md) | [438_META_STATUS](438_META_STATUS.md) | Concluída (100%) |
| **439** | Registrar o destino vtable `0x1BCB10` da chamada em `0x1A451A` | [439_META_INFO](439_META_INFO.md) | [439_META_STATUS](439_META_STATUS.md) | Concluída (100%) |
| **440** | Registrar o destino vtable `0x1BD6E0` da chamada em `0x1A452A` | [440_META_INFO](440_META_INFO.md) | [440_META_STATUS](440_META_STATUS.md) | Concluída (100%) |
| **441** | Registrar o destino vtable `0x1BE520` da chamada em `0x1A453D` | [441_META_INFO](441_META_INFO.md) | [441_META_STATUS](441_META_STATUS.md) | Concluída (100%) |
| **442** | Registrar o destino vtable `0x1BDD10` da chamada em `0x1A4563` | [442_META_INFO](442_META_INFO.md) | [442_META_STATUS](442_META_STATUS.md) | Concluída (100%) |
| **443** | Registrar o destino vtable `0x1BCCD0` da chamada em `0x1A4576` | [443_META_INFO](443_META_INFO.md) | [443_META_STATUS](443_META_STATUS.md) | Concluída (100%) |
| **444** | Diagnosticar os destinos da vtable `0x503090` em uma execução | [444_META_INFO](444_META_INFO.md) | [444_META_STATUS](444_META_STATUS.md) | Concluída (100%) |
| **445** | Expor todos os slots legíveis da vtable do Limbo | [445_META_INFO](445_META_INFO.md) | [445_META_STATUS](445_META_STATUS.md) | Concluída (100%) |
| **446** | Diagnosticar a leitura fora da memória em `0x21BAF1` | [446_META_INFO](446_META_INFO.md) | [446_META_STATUS](446_META_STATUS.md) | Concluída (100%) |
| **447** | Implementar `XOR EAX, imm32` em `0x21BB23` | [447_META_INFO](447_META_INFO.md) | [447_META_STATUS](447_META_STATUS.md) | Concluída (100%) |
| **448** | Implementar `VROUNDSS` em `0x223B1B` | [448_META_INFO](448_META_INFO.md) | [448_META_STATUS](448_META_STATUS.md) | Concluída (100%) |
| **449** | Registrar o destino indireto `0x3AB40` do salto em `0x37902` | [449_META_INFO](449_META_INFO.md) | [449_META_STATUS](449_META_STATUS.md) | Em andamento |
| **450** | Registrar o destino indireto `0x3AAE0` do salto em `0x37A24` | [450_META_INFO](450_META_INFO.md) | [450_META_STATUS](450_META_STATUS.md) | Em andamento |
| **451** | Registrar o destino indireto `0x3A880` do salto em `0x37A52` | [451_META_INFO](451_META_INFO.md) | [451_META_STATUS](451_META_STATUS.md) | Concluída (100%) |
| **452** | Registrar o destino indireto `0x3A8C0` do salto em `0x379C6` | [452_META_INFO](452_META_INFO.md) | [452_META_STATUS](452_META_STATUS.md) | Concluída (100%) |
| **453** | Registrar o destino indireto `0x3A900` do salto em `0x379F6` | [453_META_INFO](453_META_INFO.md) | [453_META_STATUS](453_META_STATUS.md) | Concluída (100%) |
| **454** | Diagnosticar os slots da vtable do dispatch `JmpReg` em `0x37992` | [454_META_INFO](454_META_INFO.md) | [454_META_STATUS](454_META_STATUS.md) | Concluída (100%) |
| **455** | Registrar em lote 51 alvos válidos da vtable `0x4F0B40` | [455_META_INFO](455_META_INFO.md) | [455_META_STATUS](455_META_STATUS.md) | Concluída (100%) |
| **456** | Registrar o destino indireto `0x3A5C8` do salto em `0x3A57F` | [456_META_INFO](456_META_INFO.md) | [456_META_STATUS](456_META_STATUS.md) | Concluída (100%) |
| **457** | Registrar o destino indireto `0x3E010` do salto em `0x25042` | [457_META_INFO](457_META_INFO.md) | [457_META_STATUS](457_META_STATUS.md) | Concluída (100%) |
| **458** | Registrar a função chamada pelo ponteiro em `0x244766` | [458_META_INFO](458_META_INFO.md) | [458_META_STATUS](458_META_STATUS.md) | Concluída (100%) |
| **459** | Registrar o destino `0x245DF0` da vtable `0x506E70` | [459_META_INFO](459_META_INFO.md) | [459_META_STATUS](459_META_STATUS.md) | Concluída (100%) |
| **460** | Implementar VEX `VMINSD` em `libc.prx` | [460_META_INFO](460_META_INFO.md) | [460_META_STATUS](460_META_STATUS.md) | Concluída (100%) |
| **461** | Implementar `VROUNDSD` em `0x245FD0` | [461_META_INFO](461_META_INFO.md) | [461_META_STATUS](461_META_STATUS.md) | Concluída (100%) |
| **462** | Suportar o opcode byte-imediato `0x82` | [462_META_INFO](462_META_INFO.md) | [462_META_STATUS](462_META_STATUS.md) | Concluída (100%) |
| **463** | Corrigir o tamanho de `TEST AX, imm16` | [463_META_INFO](463_META_INFO.md) | [463_META_STATUS](463_META_STATUS.md) | Concluída (100%) |
| **464** | Registrar o alvo vtable `0x2E3670` | [464_META_INFO](464_META_INFO.md) | [464_META_STATUS](464_META_STATUS.md) | Concluída (100%) |
| **465** | Registrar o alvo vtable `0x386F70` | [465_META_INFO](465_META_INFO.md) | [465_META_STATUS](465_META_STATUS.md) | Concluída (100%) |
| **466** | Registrar o alvo vtable `0x2DF7C0` | [466_META_INFO](466_META_INFO.md) | [466_META_STATUS](466_META_STATUS.md) | Concluída (100%) |
| **467** | Registrar o destino do salto em `0x21E9D5` | [467_META_INFO](467_META_INFO.md) | [467_META_STATUS](467_META_STATUS.md) | Concluída (100%) |
| **468** | Resolver import `sceGnmSetCsShader` do Limbo | [468_META_INFO](468_META_INFO.md) | [468_META_STATUS](468_META_STATUS.md) | Concluída (100%) |
| **469** | Corrigir TEST `r/m64, r64` no alvo `0x21CA79` | [469_META_INFO](469_META_INFO.md) | [469_META_STATUS](469_META_STATUS.md) | Concluída (100%) |
| **470** | Resolver import `sceGnmIsUserPaEnabled` do Limbo | [470_META_INFO](470_META_INFO.md) | [470_META_STATUS](470_META_STATUS.md) | Concluída (100%) |
| **471** | Diagnosticar CallMemDisp em `0x195A54` na thread Limbo | [471_META_INFO](471_META_INFO.md) | [471_META_STATUS](471_META_STATUS.md) | Em andamento |
| **472** | Recompilar o alvo de vtable `0x1B7DA0` | [472_META_INFO](472_META_INFO.md) | [472_META_STATUS](472_META_STATUS.md) | Concluída (100%) |
| **473** | Resolver `sceGnmSubmitAndFlipCommandBuffers` do Limbo | [473_META_INFO](473_META_INFO.md) | [473_META_STATUS](473_META_STATUS.md) | Concluída (100%) |
| **474** | Resolver `sceGnmSubmitDone` do Limbo | [474_META_INFO](474_META_INFO.md) | [474_META_STATUS](474_META_STATUS.md) | Concluída (100%) |
| **475** | Incluir o alvo de vtable `0x2C6520` | [475_META_INFO](475_META_INFO.md) | [475_META_STATUS](475_META_STATUS.md) | Concluída (100%) |
| **476** | Completar o ciclo de vida de condition attributes | [476_META_INFO](476_META_INFO.md) | [476_META_STATUS](476_META_STATUS.md) | Concluída (100%) |
| **477** | Resolver `scePthreadAttrSetdetachstate` do Limbo | [477_META_INFO](477_META_INFO.md) | [477_META_STATUS](477_META_STATUS.md) | Concluída (100%) |
| **478** | Resolver `scePthreadAttrSetinheritsched` do Limbo | [478_META_INFO](478_META_INFO.md) | [478_META_STATUS](478_META_STATUS.md) | Concluída (100%) |
| **479** | Resolver `scePthreadAttrSetaffinity` do Limbo | [479_META_INFO](479_META_INFO.md) | [479_META_STATUS](479_META_STATUS.md) | Concluída (100%) |
| **480** | Resolver `scePthreadAttrSetschedpolicy` do Limbo | [480_META_INFO](480_META_INFO.md) | [480_META_STATUS](480_META_STATUS.md) | Em andamento |

---
Voltar ao [Índice da Documentação](../docs/README.md).
