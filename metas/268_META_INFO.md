# Meta 268 — Leitura correta de `FS:[0]` no bootstrap do Limbo

## Objetivo
Corrigir a semântica de `MOV r64, qword ptr FS:[0]`, que atualmente copia o endereço base de FS em vez de ler o ponteiro armazenado nesse endereço.

## Evidência
- Meta 267 decodificou e emitiu `ADD RAX, qword ptr [RIP+disp32]` em `0x19303C`.
- O executável Limbo recompilado passa por essa instrução, mas ainda falha na leitura seguinte com o valor inválido `0x6365786562696C3F`.
- O código gerado para `0x193033` mostra `ctx.regs[0] = ctx.fs_base`; para `FS:[0]`, a semântica exige carregar `mem.read64(ctx.fs_base)`.

## Escopo
- Ajustar apenas a emissão de `MovRegFsZero`.
- Atualizar o teste do código gerado e cobrir a leitura de memória na base FS.
- Executar CTest, regenerar/recompilar Limbo e medir o próximo bloqueio real.
