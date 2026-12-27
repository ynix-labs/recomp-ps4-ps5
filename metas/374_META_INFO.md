# Meta 374 — Implementar `SETcc` com destino em memória

## Objetivo

Implementar as formas de `SETcc` com destino em memória, desbloqueando a instrução `SETZ` em `0x5D614A`.

## Evidência

- Meta 373 resolveu `OMDRKKAZ8I4` como `sceKernelDebugRaiseException`, registra o código e retorna zero.
- CTest passou 6/6 e a build canônica do Limbo terminou com código 0.
- Uma execução falhou lendo `0xFFFFFFFFC8642EA0` em `guest_pc=0x5D614C`.
- O C++ emitido mostra byte desconhecido em `0x5D614A`; a instrução `0x0F 0x94` (SETZ/SETE) tem destino em memória, forma que o decoder não consome. Os bytes seguintes são então interpretados como instruções independentes e causam o endereço inválido.
- O decoder já reconhece `SETcc` para registradores; falta decodificar e emitir destinos de memória, incluindo RIP-relative.

## Critérios

- Decodificar `SETcc` para operandos de memória base+deslocamento e RIP-relative.
- Emitir a escrita de um byte e adicionar testes de decodificação/emissão.
- CTest 6/6 e build canônica do Limbo com código 0.
- Rodar o Limbo de novo e registrar o próximo bloqueio, sem declarar primeiro frame sem evidência direta.
