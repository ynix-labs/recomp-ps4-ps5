# Meta 463 — Corrigir o tamanho de `TEST AX, imm16`

## Objetivo

Decodificar corretamente `66 A9 imm16` em `0x21EA3C`, preservar o alinhamento do `JNE` em `0x21EA40` e eliminar o acesso inválido artificial em `0x21EA45`.

## Evidência

- `ps4recomp --relocations-at work/limbo/eboot.bin 21ea3c` mostra bytes `66 A9 C0 01 0F 85 82 01 00 00`.
- `66 A9 C0 01` é `TEST AX, 0x01C0`, comprimento 4. O `JNE` começa em `0x21EA40`, mede 6 bytes e salta para `0x21EBC8`.
- O decoder ignorava `66` na forma acumuladora `A9`, consumia um imediato de 32 bits e passava a tratar o byte `0x82` do deslocamento do `JNE` como opcode. Isso gerava instruções falsas em `0x21EA42` e o acesso inválido em `0x21EA45`.
- Instrumentação temporária capturou RAX=`0x8000000000000000` no acesso falso. Ela também confirmou que o runtime escreveu o padrão da tabela em `0x2E79E0` antes da chamada; o valor `0x7F` não era evidência de falha de carregamento.

## Critérios

- Decodificar `TEST AX, imm16` com prefixo `66`, comprimento 4 e sem alterar a semântica de `TEST EAX, imm32` ou `TEST RAX, imm32`.
- Cobrir o alinhamento do `JNE` real em `0x21EA40` e seu destino `0x21EBC8` com teste de regressão.
- CTest completo passa 6/6; regenerar/compilar o Limbo e executar o runtime, confirmando avanço além do falso acesso em `0x21EA45`.
- Atualizar documentação e publicar no GitHub.
