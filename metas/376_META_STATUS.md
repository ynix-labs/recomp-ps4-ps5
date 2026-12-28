# Status — Meta 376

## Estado: Concluída (100%)

- [x] Medir CTest raiz: 6/6 aprovados.
- [x] Capturar o mutex guest em `0x8` com conteúdo `0xF` no caminho `sub_193020` → `sub_192d00`.
- [x] Associar handles de mutex ao endereço guest e cobrir colisão entre estado `0xF` e ID nativo.
- [x] CTest raiz passou 6/6; build canônica terminou com código 0.
- [x] Confirmar que o runtime ultrapassa a recursão de mutex e avança até inicialização de vídeo; sem primeiro frame.
- [x] Encaminhar o gargalo seguinte (binding de `malloc`) à Meta 377.

## Medição inicial

- `python tools/ynix_query.py run limbo --seconds 15`: inicializa VFS/ELF, entra no código guest e encerra com `3221225725` (`0xC00000FD`).
- GDB: `scePthreadMutexLock` recebe `rdi=0x8`; `mem[0x8]=0xF`; a pilha contém `sub_192d00` e `sub_193020`.
- GDB: a chamada virtual no objeto guest de endereço `0` seleciona `sub_192d00` novamente, causando recursão até overflow de pilha.
- A alteração por endereço corrige a classificação de estado estático em testes. A recursão e o `0xC00000FD` deixaram de aparecer nas execuções posteriores; Limbo avançou até as chamadas de vídeo e, depois da Meta 377, à leitura guest inválida em `0x318c5`.
- Ainda sem janela ou primeiro frame. A leitura inválida foi encaminhada à Meta 378.
