# Lifter x86-64 & Emissor C++20

> Índice: [Documentação](README.md) | Anterior: [Formato PKG & SFO](PKG_AND_SFO.md) | Próximo: [Runtime Orbis OS HLE](ORBIS_RUNTIME.md)

Como o PS4 utiliza arquitetura **x86-64** com a convenção **System V AMD64 ABI**, o código de máquina já é compatível em nível de conjunto de instruções com PCs modernos.

## Lifter (`ps4::lifter::X86Lifter`)
* **Decodificação**: Suporta prefixos `REX` (`REX.W`, `REX.R`, `REX.B`), prefixos legados (`0x66`, `0xF2`, `0xF3`), movimentação de registradores/imediatos (`mov`, `movzx`, `movsx`, `movsxd`, com *zero-extension* automática em 32 bits), operações de pilha (`push`/`pop`), aritmética/lógica (`add`, `sub`, `imul`, `shl`, `shr`, `sar`, `and`, `or`, `xor`, `cmp` com `zf`/`sf`/`cf`, `test`), endereçamento relativo a RIP (`lea r64, [rip+disp32]`) e de pilha (`lea r64, [rsp/rbp+disp]`), acesso a memória com deslocamento (`[rsp/rbp + disp]`), saltos condicionais com e sem sinal (`je`, `jne`, `jl`, `jge`, `jle`, `jg`, `jb`, `jae`, `jbe`, `ja`), saltos/chamadas indiretas (`jmp/call reg`, `call [rip+disp32]`) e instruções SSE/SSE2 (`movaps`, `xorps`, `pxor`, `movss`, `addss`, `subss`, `mulss`, `divss`, `movsd`, `addsd`).
* **Recuperação de Blocos Básicos (`recover_basic_blocks`)**: Realiza busca em largura (*BFS*) intra-função a partir de `start_addr`, seguindo desvios condicionais e incondicionais sem interromper a função em retornos (`ret`) antecipados.
* **Resolução de *Jump Tables* (`resolve_jump_table`)**: Lê tabelas de saltos em `.rodata` e gera despacho `switch/goto` em C++20 no `CppEmitter`.
* **Chamadas Indiretas GOT/PLT (`0xFF 0x15 disp32`) e `call reg`**: Decodifica `call [rip+disp32]` (vinculado ao `NidResolver`) e `call reg` (despacho dinâmico via `SyncManager::find_function` com aviso no `RuntimeLogger` se não registrado).
* **Análise de Cobertura (`analyze_coverage` / `--coverage`)**: Calcula o percentual de instruções x86-64 decodificadas e lista NIDs resolvidos ou pendentes no binário.
* **Descoberta Multi-Função (`lift_program`)**: Executa busca em largura (*BFS*) a partir do `entry_point`, seguindo chamadas `call rel32` que apontam para segmentos executáveis e nomeando automaticamente via tabela de símbolos ELF ou `sub_<endereço>`.

## Emissor C++20 (`ps4::emitter::CppEmitter`)
* Gera `recompiled_main.cpp` com pré-carregamento dos segmentos `PT_LOAD` (`load_segments(mem)`) e tradução de cada função recebendo `(CpuContext& ctx, MemorySpace& mem)`.
* Resolve chamadas externas contra o `NidResolver` para invocar diretamente os stubs HLE em `ps4::runtime::orbis`.
* Gera um `CMakeLists.txt` pronto para compilar o binário nativo final.

---
Relacionado: [Meta 02 Info](../metas/02_META_INFO.md) • [Meta 03 Info](../metas/03_META_INFO.md)
