# Meta 360 — Implementar HLE de `sigfillset`

## Objetivo

Resolver o import de libkernel `VkTAsrZDcJ0#A#B` identificado como `sigfillset`, observado em `guest_pc=0x6287E8`, e preencher o `sigset_t` guest com todos os bits válidos.

## Evidência

- Após a implementação de FXSAVE, PUSHFQ e `MOV [mem16], Sreg`, a execução avança até `0x6287E8`.
- O runtime registra `Unresolved import VkTAsrZDcJ0#A#B at 0x6287E8`.
- O slot dinâmico `0x6287E8` no C++ gerado corresponde ao NID `VkTAsrZDcJ0`.
- O catálogo público de NIDs associa `VkTAsrZDcJ0` a `sigfillset` em `libkernel`.

## Escopo

Registrar o NID no `NidResolver`, implementar o HLE com a ABI guest, preencher os 128 bits do `sigset_t` PS4 com `0xFF` e retornar sucesso. Tratar ponteiro nulo com erro `EINVAL` (`22`).

## Critérios de conclusão

- O HLE de `sigfillset` escreve 16 bytes `0xFF` e retorna zero para ponteiro válido.
- O teste cobre a memória escrita e o retorno; a resolução do NID é confirmada no runtime.
- CTest, build canônica e runtime CLI do Limbo são registrados; deve avançar além do import ou revelar o próximo bloqueio exato.
- Não declarar primeiro frame sem evidência direta.
