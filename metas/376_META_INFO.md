# Meta 376 — Reconhecer mutexes guest estáticos do Limbo

## Objetivo

Corrigir o HLE de `scePthreadMutexLock` e `scePthreadMutexTrylock` quando o campo guest contém um inicializador estático (`0xF`) em vez de um handle criado pelo runtime.

## Evidência

- O GDB parou em `scePthreadMutexLock` com endereço guest `0x8`, palavra `0xF`, a partir de `sub_192d00`.
- `guest_mutex_handle()` atualmente interpreta qualquer palavra não zero como handle nativo; `SyncManager::lock_mutex()` rejeita um handle ausente.
- A chamada segue para a recursão `sub_192d00` → `sub_192d00`, e o processo termina com `0xC00000FD`.
- CTest raiz passou 6/6 antes desta mudança; ainda sem primeiro frame.

## Critérios

- Distinguir handles nativos válidos de estados guest estáticos antes do lock/trylock.
- Adicionar teste regressivo com `MemorySpace` baseado em zero e mutex guest em `0x8` inicializado com `0xF`.
- Rodar CTest 6/6, compilar e executar a build canônica do Limbo.
- Registrar com GDB se a recursão avançou e atualizar o próximo gargalo sem declarar frame sem evidência.
