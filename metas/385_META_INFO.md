# Meta 385 — Localizar por que o main do Limbo retorna antes do GNM

## Objetivo

Rastrear a saída normal do `main` guest e identificar a condição que termina a execução antes de qualquer submissão `sceGnmSubmitCommandBuffers`.

## Evidência

- Meta 384 ativa a janela nativa Win32 (`window=1`).
- O resumo registra `submits=0 packets=0 draws=0 flips=0` e `HLE=510`.
- O processo termina em `guest_pc=0x38AF4B` com RAX=0, depois de executar callbacks de saída.
- Ainda não há primeiro frame confirmado.

## Critérios

- Identificar a condição guest que faz `sub_48b80` retornar sem submeter buffers GNM.
- Corrigir uma causa verificável ou registrar o próximo bloqueio com evidência direta.
- Passar CTest, compilar a build canônica uma vez e executar o Limbo; atualizar a documentação.
