# Progresso de execução do Limbo

Objetivo ativo: executar *Limbo* (`CUSA01664`, PS4) nativamente no PC, com vídeo Vulkan/SPIR-V, áudio e controles.

## Progresso geral

**45% — 3 de 7 marcos concluídos**

`████████░░░░░░░░░░` 45%

O percentual representa marcos completos. O marco inicial confirma a identidade e inspeciona as entradas externas do PKG; ele não indica que o jogo já recompilou ou iniciou.

| Marco | Peso | Estado | Evidência |
| --- | ---: | --- | --- |
| Identificar o PKG e inspecionar seus metadados/entradas externas | 15% | Concluído | CUSA01664, LIMBO, v01.00; 25 entradas PKG extraídas. |
| Abrir o PFS e extrair `eboot.bin` e conteúdo do jogo | 15% | Concluído | PFS externo montado, PFSC interno descompactado e SELF extraído. |
| Gerar o projeto C++ nativo e compilar o executável | 15% | Concluído | Build canônica em `games/build/standalone/Limbo/build/Limbo.exe`; `data.pak` monta durante a execução. |
| Inicializar o runtime Orbis e avançar até a camada gráfica | 15% | Em andamento | Metas 286–290 corrigiram `SUB EAX, ESI` e atenderam cinco imports de atributos pthread; Limbo chamou `scePthreadCreate` seis vezes, depois falhou numa leitura inválida em `0x7f0ce` com 12 destinos indiretos pendentes. Meta 291 investiga o estado. Ainda sem janela/primeiro frame. |
| Mostrar o primeiro frame por Vulkan/SPIR-V | 20% | Pendente | Ainda não iniciado. |
| Validar áudio e entrada de controle | 10% | Pendente | Ainda não iniciado. |
| Confirmar uma sessão estável com vídeo, áudio e controles | 10% | Pendente | Ainda não iniciado. |

## Estado medido

- O PKG local identifica `UP2054-CUSA01664_00-PLAYDEADD11LIMBO` e contém `entry_keys.bin` e `image_key.bin` cifrados.
- O digest do DK1 derivado da passcode de 32 zeros confere com o slot 1 de `entry_keys.bin`. A CLI aceita EKPFS externa via `--ekpfs <64_hex>`, mas o PFS ainda não monta; zeros como EKPFS bruta não correspondem à chave derivada.
- `cmake --build build --parallel 2` concluiu; `ctest --test-dir build --output-on-failure` passou 6/6 suítes.
- `--pkg-info` lista `/uroot/pfs_image.dat`; a extração/PFSC agora entrega o `eboot.bin` real.
- O teste direcionado de `XOR EDX, 0x20` em `0x19925B` passou. A Meta 263 adicionou backing esparso para o mapeamento direto de 1 GiB; a execução do Limbo avançou além de `0x3FFFFFF0`.
- A cobertura medida do SELF é 98,7277% (594.483/602.144 instruções), com 131/547 NIDs resolvidos. A Meta 269 ampliou a recuperação de funções de 9.787 para 10.366 e decodificou o `MOV AL` do fallthrough.
- A Meta 271 extraiu 35 arquivos do PFS interno (163.750.996 bytes) e gerou `games/build/standalone/Limbo/data.pak` (159.093.770 bytes). Os assets estão presentes; ainda não há primeiro frame.
- A Meta 272 preservou o índice de `C6 04 08 00` em `0x18580B`; testes e build passaram. O runtime ainda não chega ao primeiro frame, então a Meta 273 rastreia o bootstrap de memória direta.
- A Meta 273 também encontrou o `REX.B` perdido em `0x184E01` (`41 C7 47 08 ...`), corrigiu o alvo `[R15+8]` e fez o Limbo avançar além da falha `/libexec`. O próximo bloqueio é `_Znam`, Meta 274.
- A Meta 274 mapeou `hdm0YfMa7TQ#o#n` para `_Znam` usando o alocador existente; CTest ficou 6/6 e o Limbo foi recompilado. O novo bloqueio é um argumento inválido em `strcmp`, sob análise na Meta 275.
- A Meta 275 encontrou que a LEA SIB sem base em `0x352D5E` não consumia o `disp32`, desalinhando as instruções seguintes. O decoder agora consome o deslocamento; o teste dedicado valida 7 bytes e a expressão `RAX*4`. CTest passou 6/6, o Limbo PS4 recompilou e o processo ficou ativo por mais de 100 s de CPU, ainda sem janela gráfica ou primeiro frame. A Meta 276 registrou estado repetido no bootstrap em `sub_2ed090` (`RCX=0x5700A0`, `RDX=0x570090`, chave `0x2800`).
- A Meta 277 concluiu os logs de console do runtime: timestamp, nível, categoria e UTF-8; `YNIX_LOG_LEVEL=TRACE` mostra uma linha por função HLE. Ao terminar normalmente ou receber Ctrl+C, o console resume contadores, até cinco problemas e as HLEs mais frequentes; em sessão interativa aguarda ENTER (`YNIX_PAUSE_ON_EXIT=0` desativa a espera em automações). CTest passou 6/6 e o Limbo foi recompilado. Na execução com `data.pak` montado, UTF-8 foi exibido corretamente; Ctrl+C produziu resumo com 190 chamadas HLE, 0 syscalls desconhecidas e 3 saltos indiretos sem alvo, todos para `0x192D00`, e a janela permaneceu até ENTER. Ainda não há primeiro frame.
- A Meta 278 adicionou `--seed <hex-address>` ao CLI para alimentar alvos dinâmicos observados no runtime. `--seed 0x192D00` elevou o relatório de 10.598 para 10.599 funções, mantendo 98,6614% de cobertura; CTest passou 6/6 e o Limbo foi recompilado. O aviso para `0x192D00` desapareceu; a execução avançou para avisos `Vtable` com alvos `0xBE388B00268C8305`, `0x0` e `0x1`. Ainda sem primeiro frame.
- A Meta 279 concluiu a instrumentação de alvos indiretos: os avisos agora registram `source=0x192D26` junto dos três alvos Vtable inválidos (`0xBE388B00268C8305`, `0x0`, `0x1`). A instrução é `call [rax+0x10]` em `sub_192d00`; CTest passou 6/6 e o Limbo foi regenerado, compilado e executado com `data.pak` montado. O resumo registrou HLE=190, 0 syscalls desconhecidas e 3 alvos indiretos sem registro; ainda sem primeiro frame.
- A Meta 280 encontrou que `MOV CL, DL` em `0x19928C` não era decodificado; o byte seguinte virava `SAR [RBX+1], 1` e alterava o ponteiro de `0x500E00` para `0x280700`, causando os alvos Vtable inválidos em `0x192D26`. O lifter/emissor agora implementa `MOV r8,r8`; também foi corrigida a inicialização do TLS das threads guest. CTest passou 6/6, o Limbo foi regenerado com seeds `0x192D00` e `0x1936D0`, compilado e executado. O resumo registrou zero syscalls desconhecidas e zero alvos indiretos sem registro. O processo permaneceu ativo sem janela/primeiro frame; as Metas 281–283 avançaram a investigação do alocador e da árvore usada no bootstrap.
- A Meta 281 implementou `OR r/m32, r32` nos endereçamentos base, SIB e RIP-relative encontrados no alocador. CTest passou 6/6; a medição atual reporta 10.637 funções, 613.906 instruções decodificadas (98,923%) e 132/547 NIDs. O rastreamento encontrou que `ADD RCX, 32` em `0x19965C` não atualizava flags antes do `JE` em `0x199660`, desviando a alocação de 24 bytes para um ramo com tamanho zero.
- A Meta 282 implementa flags de ADD imediato para 32/64 bits e adiciona um teste com os bytes exatos `48 83 C1 20`. CTest passou 6/6. O Limbo foi regenerado com 10.670 funções e compilado em `games/build/standalone/Limbo/build/Limbo.exe` (58.973.559 bytes). Com `data.pak` montado, permaneceu ativo, ainda sem janela. O resumo após Ctrl+C foi HLE=190, 0 syscalls desconhecidas, 0 alvos indiretos sem registro e nenhum problema; o console aguardou ENTER. GDB mostrou o caminho dentro de `sub_2ed090`, que compara o byte `[node+0x19]` para reconhecer o sentinela.
- A Meta 283 descartou a hipótese de nó sentinela em `sub_2ed090`. A causa foi `TEST r32, r32` calculando `SF` com sinal de 64 bits; em `sub_2e7650`, o índice `0xFFFFFF80` não era reconhecido como negativo e gerava uma escrita em `0xFFFFFFFFFFFFF804`. A correção do emissor tem teste direcionado; CTest passou 6/6 e a build do Limbo avançou além de `0x2E76EB`.
- A Meta 284 adicionou seeds `0x1B7CA0` e `0x2E7B20`, reduzindo alvos indiretos sem registro a zero nessa execução. O NID `D0OdFMjp46I` foi mapeado a `sceKernelCreateEqueue`, e `HXzjK9yI30k` a `sceVideoOutAddFlipEvent`; CTest passou 6/6 após ambos os handlers. O runtime chamou `sceVideoOutAddFlipEvent` e depois apontou um alvo indireto novo `0x2EA400` em `source=0x1B7D58`, seguido por leitura inválida em `0x362D40`. A build atual inclui o seed `0x2EA400`; ainda não houve primeiro frame.
- Com as funções observadas sem registro incluídas, o runtime passou a falhar em `0x2257E2`. GDB capturou `RAX=0` e confirmou os bytes `0D 00 40 92 00` em `0x2257BF`, a instrução `OR EAX, 0x924000`. O opcode `0D` não era decodificado, fazendo o lifter interpretar o imediato como instruções. A Meta 285 adicionou suporte a `OR EAX/RAX, imm32`; CTest passou 6/6. A geração do Limbo com os seeds acumulados está em andamento para verificar o próximo estado.
- A build com a correção de `OR EAX, imm32` passou dessa leitura. Depois de gerar `0x2E7830` e `0x1BA0C0`, o runtime ainda falha em `0x362D40`, mas revela quatro destinos adicionais `0x2134EF`, `0x213B2C`, `0x1B9E50` e `0x1B9DC0`. A execução registra HLE=503, zero syscalls desconhecidas e deixa o resumo em `runtime-console.log`.
- Gerar os quatro destinos seguintes revelou `0x21330E` e `0x2E79C0` e manteve a leitura inválida em `0x362D40`. O bloco está embutido em `sub_362CF4`; o breakpoint de função isolada não capturou o caminho. O GDB também mostrou uma exceção em `sub_199180` chamada por `sub_193770`, que será correlacionada com o endereço guest antes de alterar semântica.
- A geração com `0x21330E` e `0x2E79C0` fechou o relatório de alvos indiretos em zero. A execução permanece sem janela e falha ao ler `0x4800044889E8C030` em `0x362D40`; a Meta 286 investiga a origem do ponteiro.
- GDB capturou `sub_362C60` chamado por `sub_1BBB60`: `SUB EAX, ESI` em `0x362C7A` era emitido sem flags e em largura errada, e o `JGE` em `0x362C7D` usava estado antigo. Isso desviava o crescimento do vetor e a leitura seguinte tratava instruções guest como ponteiro. A Meta 286 corrigiu a emissão de `SubRegReg` e adicionou teste; CTest e nova execução do Limbo estão pendentes.
- Após a correção de `SubRegReg`, CTest passou 6/6 e o Limbo avançou além de `0x362D40`. O próximo bloqueio é o import `nsYoNRywwNg#n#l` em `0x510FD8`, identificado como `scePthreadAttrInit`; a Meta 287 adicionou o mapeamento e handler, aguardando validação.
- A Meta 287 passou em CTest 6/6 e o Limbo passou de `scePthreadAttrInit`; o próximo import é `UTXzJbWhhTE#n#l`, `scePthreadAttrSetstacksize`, em `0x510FE0`. A Meta 288 adicionou mapeamento e handler; validação pendente.
- A Meta 288 passou em CTest 6/6 e o Limbo passou de `scePthreadAttrSetstacksize`; o próximo import é `DzES9hQF4f4#n#l`, `scePthreadAttrSetschedparam`, em `0x510FF0`. A Meta 289 adicionou mapeamento e handler; CTest 6/6 passou e a regeneração/execução está pendente.
- A Meta 289 passou em CTest 6/6 e a execução chamou `scePthreadCreate`, avançando até `62KCwEMmzcM#n#l`, `scePthreadAttrDestroy`, em `0x511000`. O processo encerrou com `terminate called without an active exception` depois do resumo. A Meta 290 adiciona a liberação do atributo.
- A Meta 290 passou em CTest 6/6 e a execução resolveu `scePthreadAttrDestroy`, chamou `scePthreadCreate` seis vezes e avançou até uma leitura inválida (`0xffffffffa87d8e0d`) em `guest_pc=0x7f0ce`, com 12 alvos indiretos ainda não registrados. O processo continua imprimindo `terminate called without an active exception` ao encerrar. Meta 291 investiga instrução, registradores e alvos.
- O único local de saída configurado para um executável nativo é `games/build/standalone/Limbo/build/Limbo.exe`. A extração atual ainda deixou uma cópia histórica na raiz; o CLI foi ajustado para não criar outra cópia em builds futuros.

## Critério de 100%

O progresso chega a 100% quando o jogo recompilado mostra o primeiro frame em Vulkan/SPIR-V, reproduz áudio, aceita controles e permanece estável em uma sessão completa. Build e testes verdes do recompilador, por si só, não concluem esses marcos.
