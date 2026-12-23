# Meta 215 — Registro de saída da libc

## Objetivo
Corrigir o encaminhamento de _init_env, atexit e __cxa_atexit para o despachante de syscalls.

## Evidência
O PS4 chama os thunks 0x1757070 e 0x1757080 durante a entrada. As relocações apontam para _init_env e atexit, atualmente associados a orbis_syscall.

## Critérios
Registrar callbacks guest e executá-los em ordem inversa no retorno do main. Testar callbacks e argumentos, compilar e executar ctest.
