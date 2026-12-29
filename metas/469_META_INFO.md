# Meta 469 — Corrigir TEST `r/m64, r64` em `0x21CA79`

## Objetivo

Decodificar e emitir a instrução `TEST` iniciada em `0x21CA79` com operando de memória SIB e REX.B, evitando o desalinhamento que leva à leitura inválida em `0x21CA80`.

## Medição

- Após a Meta 468, o runtime chama `sceGnmSetCsShader` em `0x229A50`, com HLE=518 e zero saltos indiretos pendentes.
- O runtime falha ao ler memória em `guest_pc=0x21CA80`.
- O preflight identifica cinco bytes não decodificados em `0x21CA79`: `49 85 8C 34 C8 03 00 00`. A instrução é `TEST` com operando r/m64, ModRM, SIB e disp32.
- A função afetada é `sub_21CA68`; o C++ atual decodifica bytes seguintes separadamente.

## Critérios

- Adicionar decode/emissão de `TEST r/m64, r64` para o modo memória SIB com REX.B, sem regressão nos modos existentes.
- Adicionar teste com os bytes exatos do ELF e conferir comprimento de 8 bytes e registradores/endereço.
- CTest 6/6, build canônica e runtime além de `0x21CA80`; atualizar docs e publicar antes da próxima meta.
