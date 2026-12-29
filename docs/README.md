# Documentação — Ynix Recomp PS4 & PS5

Índice central da documentação do **Ynix Recomp PS4 & PS5**. O foco ativo é executar *Limbo* (`CUSA01664`) no PC, desde a extração do PKG até o primeiro frame e a validação de vídeo, áudio e controles; o estado atual está em [Progresso do Limbo](PROGRESS.md).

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

## Metas do Projeto

O catálogo de metas tem uma única fonte em [metas/README.md](../metas/README.md), com os links INFO/STATUS e o estado atual de cada meta.

A [Meta 260](../metas/260_META_INFO.md) concluiu a entrada de EKPFS externa. A [Meta 261](../metas/261_META_INFO.md) registra a extração do PFS real do Limbo. A [Meta 278](../metas/278_META_INFO.md) adicionou `--seed` ao CLI. As Metas 279–301 corrigiram caminhos do lifter, imports HLE, destinos indiretos e falhas do bootstrap. A [Meta 302](../metas/302_META_INFO.md) corrigiu a base de offsets do pacote interno e confirmou o GNF real de `White.gnf`. A Meta 303 implementou `ADD AL, imm8`; as Metas 304–305 adicionaram seeds virtuais.

A [Meta 306](../metas/306_META_INFO.md) corrigiu a colisão da TLS com cópia de memória. A [Meta 307](../metas/307_META_INFO.md) rastreou a leitura inválida em `0x1bb133`, e a Meta 310 corrigiu flags ausentes em `ADD reg, reg`. A [Meta 309](../metas/309_META_INFO.md) corrigiu o `trace limbo` em caminhos com espaços.

As Metas 311–347 preservaram seeds validadas; a Meta 348 localizou a reentrada em `0x318c5`. As Metas 351–370 corrigiram exports, destinos indiretos, instruções e HLEs de inicialização. As Metas 371–374 resolveram HLEs e instruções usados no startup. A Meta 375 foi substituída após GDB mostrar que a exceção de `translate` não era prova de crash. A Meta 376 corrigiu mutexes guest estáticos e removeu a recursão. A Meta 377 preservou o binding HLE de `malloc` através de thunks PLT. A Meta 378 publicou `0x516e28` antes da reentrada. A Meta 379 antecipou a construção do objeto em `0x515260`. As Metas 380–381 registraram `0x2F8F0` e `0x2F930`. A Meta 382 confirmou a saída normal em `guest_pc=0x38AF4B`, RAX=0. A Meta 383 mediu `window=0 submits=0 packets=0 draws=0 flips=0`; a Meta 384 abriu a janela nativa. As Metas 385–389 corrigiram e rastrearam threads e semáforos do Limbo. A Meta 390 confirmou três buffers registrados sem submissão GNM ou flip. A Meta 391 localizou a comparação `624` vs. `8720` em `sub_219BE0`. A Meta 392 identificou o registro 1352 de `limbo_boot.pkgps4`, hash `0x479D7518`, offset `0x12472CE` e tamanho `624`. A Meta 393 investiga por que os campos do payload fazem o parser esperar 8.720 bytes. A execução de 10 segundos após reinício repetiu o erro e não produziu submit nem flip. Veja [Progresso do Limbo](PROGRESS.md) e o [índice de metas](../metas/README.md).

A Meta 394 corrigiu a leitura de `limbo_runtime.pkgps4` pelo VFS. A Meta 395 corrigiu a perda do índice SIB em três MOVZX; o erro 624/8720 desapareceu. As Metas 396–447 avançaram o runtime até `XOR EAX, imm32`; a Meta 448 implementou `VROUNDSS`; as Metas 449–453 passaram por destinos do mesmo objeto; a Meta 454 dumpou a vtable `0x4F0B40`; e a Meta 455 registrou 51 alvos em lote. As Metas 456–459 adicionaram destinos indiretos. A Meta 460 implementou `VMINSD`, a Meta 461 `VROUNDSD`, a Meta 462 suporte geral a `0x82` e a Meta 463 corrigiu `TEST AX, imm16` em `0x21EA3C`. CTest passou 6/6, tools passou 14/14 e a build canônica compilou. As Metas 464–466 registraram `0x2E3670`, `0x386F70` e `0x2DF7C0`. O runtime avançou além de `0x2DEA77` e agora para no salto indireto `0x21E9D5 → 0x21E9E8` (Meta 467). Ainda não há submit GNM, flip ou primeiro frame confirmado. Consulte [Progresso do Limbo](PROGRESS.md).

As Metas 467–470 resolveram o destino `0x21E9E8`, `sceGnmSetCsShader`, o `TEST` em `0x21CA79` e `sceGnmIsUserPaEnabled`. A Meta 471 corrigiu a semáforo com contador inicial inválido e a Meta 472 incluiu a função `0x1B7DA0`; CTest passou 6/6 e o runtime reporta zero alvos indiretos pendentes. As Metas 473–474 implementaram submit+flip e `sceGnmSubmitDone`, ambos chamados em runtime. O bloqueio atual é o alvo vtable `0x2C6520` em `0x2C1D77` (Meta 475). Sem primeiro frame confirmado; consulte [Progresso do Limbo](PROGRESS.md) e [metas 471–475](../metas/README.md).

As Metas 467 registraram 0x21E9E8 e removeram o salto indireto pendente. O runtime avançou até o NID KXltnCwEJHQ (sceGnmSetCsShader) no slot 0x511960, atual Meta 468. Ainda não há submit GNM, flip ou primeiro frame confirmado. Consulte [Progresso do Limbo](PROGRESS.md).

Meta 468 resolveu e executou sceGnmSetCsShader. O runtime avançou até a leitura inválida em 0x21CA80, causada pelo decode pendente em 0x21CA79 (Meta 469). Ainda não há primeiro frame confirmado.

Meta 469 implementou TEST r/m64, r64 e removeu o crash em 0x21CA80. O runtime avançou até sceGnmIsUserPaEnabled sem resolução no slot 0x511A88 (Meta 470). Ainda não há primeiro frame confirmado.

Meta 470 resolveu sceGnmIsUserPaEnabled no perfil PS4 e passou CTest 6/6 com build limpa do Limbo. O runtime avançou até Unresolved CallMemDisp em 0x195A54 na thread 0x195820 (Meta 471). Ainda sem primeiro frame.
