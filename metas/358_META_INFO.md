# Meta 358 — Implementar `PUSHFQ` no lifter x86-64

## Objetivo

Decodificar e emitir `PUSHFQ` (`0x9C`) no bootstrap de Limbo em `guest_pc=0x5C8433`, preservando o alinhamento de instruções e empilhando os bits de flags representados pelo `CpuContext`.

## Evidência

- Após a implementação de `FXSAVE`, o runtime passa por `0x5C8416` e chega a `0x5C8433`.
- O C++ gerado registra `0x5C8433` como `db`; em seguida a decodificação fica desalinhada e produz uma chamada inválida em `0x5C8446`.
- Os bytes de `libc.prx` no offset `0x54433` começam por `9C 8F 87 F0 00 00 00`: `PUSHFQ` seguido de `POP [RDI+0xF0]`.

## Escopo

Adicionar representação, decodificação, emissão e teste direcionado para `PUSHFQ`. Empacotar no valor empilhado os bits de RFLAGS que o estado atual do CPU representa (`CF`, `PF`, `ZF`, `SF`, `OF`), além do bit reservado 1.

## Critérios de conclusão

- O byte `0x9C` decodifica como uma instrução `PUSHFQ` de 64 bits e o emissor usa o caminho de push do runtime.
- Teste unitário valida os bits de flags empilhados e o fluxo do bootstrap.
- CTest, build canônica do Limbo e execução CLI são registrados; o runtime deve avançar além de `0x5C8433` ou apresentar o próximo bloqueio preciso.
- Não declarar primeiro frame sem evidência direta.
