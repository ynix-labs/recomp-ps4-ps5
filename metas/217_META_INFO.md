# Meta 217 — Encerramento da libc guest

## Objetivo
Encaminhar exit para um encerramento controlado do processo guest.

## Evidência
No PS4 o thunk 0x17550F0 resolve exit para orbis_syscall. O binário ainda emite syscall 0 e termina com código 1.

## Critérios
Executar os callbacks registrados, preservar o código de saída e capturar o encerramento no executável gerado. Testar a sequência.
