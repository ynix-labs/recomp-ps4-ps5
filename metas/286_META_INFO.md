# Meta 286 — Ponteiro inválido em `0x362D40` no bootstrap do Limbo

## Objetivo
Rastrear a origem do ponteiro guest `0x4800044889E8C030` lido em `0x362D40` depois que os alvos indiretos observados foram gerados.

## Evidência
- A Meta 285 corrigiu `OR EAX, imm32`; CTest passou 6/6 e a execução avançou além de `0x2257E2`.
- Com os seeds observados até `0x21330E` e `0x2E79C0`, a execução registrou `HLE=503`, zero syscalls desconhecidas e zero alvos indiretos sem registro.
- A falha restante é uma leitura de 8 bytes em `0x4800044889E8C030`, atribuída a `guest_pc=0x362D40`.
- O código gerado em `sub_362CF4` lê um ponteiro de `R15` em `0x362D40`; é necessário capturar o estado do bloco executado e confirmar se esse ponteiro veio do nó lido em `[RBX+0xC618]`.
- GDB capturou o caminho efetivo em `sub_362C60` → `sub_1BBB60`. Na entrada, `RDI=0x5D0350` e `RSI=3`; a subtração em `0x362C7A` é `SUB EAX, ESI`, seguida de `JGE` em `0x362C7D`.
- O emissor implementava `SubRegReg` com subtração de 64 bits e sem atualizar `CF/ZF/SF/OF/PF`. Isso deixou flags antigas, tomou o ramo de 64 bits incorreto e fez a leitura posterior usar como vetor um endereço derivado de `0x25278` dentro do código guest.
- `SubRegReg` agora usa a largura do operando, zera a parte alta para 32 bits e atualiza as cinco flags. Um teste direcionado valida a emissão de `SUB EAX, ESI` antes de `JGE`.
- CTest passou 6/6. A build gerada passou da leitura em `0x362D40` e chegou ao import `nsYoNRywwNg#n#l` em `0x510FD8`, comprovando o avanço do ramo de realocação.
- Um catchpoint GDB também parou em `sub_199180` durante `write_bytes`; essa captura ainda não foi correlacionada à falha final e não justifica uma alteração semântica.

## Escopo
Capturar o acesso exato em `MemorySpace::read_bytes` e o estado de `sub_362CF4`; identificar a instrução ou a entrada de estrutura que cria o ponteiro; corrigir somente após confirmar a causa; executar CTest e Limbo no caminho canônico; atualizar documentação e publicar.

## Critérios de conclusão
- A origem de `0x4800044889E8C030` é demonstrada com endereço guest, instrução e registradores.
- A correção possui teste direcionado e CTest completo.
- Limbo é regenerado e executado; o próximo estado e a presença de janela/primeiro frame ficam registrados.
- README, progresso e meta refletem o resultado e são publicados no GitHub.
