# Meta 243 — Falha de mutex e ponteiro inválido

## Objetivos

- PS4: investigar e corrigir a causa da falha de canário após scePthreadMutexUnlock.
- PS5: rastrear o acesso 0xCCCCCCCCCCCCCC10 e corrigir a operação que produz o ponteiro inválido.

## Validação

Testes de regressão, CTest, gatekeeper, builds e execução dos dois jogos.
