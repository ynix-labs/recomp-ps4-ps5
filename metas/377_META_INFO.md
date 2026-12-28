# Meta 377 — Vincular malloc do Limbo ao HLE

## Objetivo

Corrigir a chamada de `libc::malloc` do Limbo para usar o HLE disponível quando o módulo libc é ligado estaticamente, evitando que o alocador guest sem estado inicializado retorne nulo durante a inicialização.

## Evidência

- A Meta 376 associou handles de mutex a endereços guest e passou CTest 6/6, mas o Limbo ainda termina com `0xC00000FD`.
- GDB parou na primeira chamada do alocador pelo caminho `sub_48db0` → `sub_193770` → `sub_38afe0` → `sub_5cfd10`; o pedido era de 32 bytes e o resultado em `RAX` foi zero.
- O estado guest do alocador em `0x62EA18` estava zerado; `sub_576590` compara `0x62EA50` com `0x58585858` e retorna zero quando a assinatura não existe.
- `libc.prx` informa `DT_INIT=0` e `Entry Point=0`; o NID `gQX+4GDQjpM` tem mapeamento explícito para `scec_malloc` no HLE.
- A ligação estática atual preserva imports com HLE explícito, mas a primeira geração mostrou que uma chamada direta ainda atravessa uma thunk PLT já levantada e não usa esse binding.

## Critérios

- Preservar o import `libc::malloc` como HLE ao ligar estaticamente um módulo e ao chamar uma thunk PLT levantada.
- Adicionar teste regressivo da chamada direta à thunk, passar CTest 6/6 e regenerar/compilar o Limbo.
- Confirmar no C++ gerado que a chamada do Limbo chega a `scec_malloc` e medir o próximo bloqueio de runtime; não declarar frame sem evidência.
