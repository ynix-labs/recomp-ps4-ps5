# Meta 356 — Resolver o import TLS `__tls_get_addr`

## Objetivo

Identificar e implementar o comportamento necessário para o import `vNe1w4diLCs#A#B` (`__tls_get_addr`) observado no slot guest `0x6286B0` durante o bootstrap do Limbo.

## Evidência

- A Meta 355 registrou `0x574AA0`; a execução avançou pelo salto indireto anterior.
- O runtime agora encerra com `Unresolved import vNe1w4diLCs#A#B at 0x6286B0`.
- O NID `vNe1w4diLCs` corresponde a `__tls_get_addr`; o caminho atual já configura `CpuContext::fs_base`, mas não registra esse import.

## Escopo

Rastrear o índice TLS recebido e o bloco associado no runtime existente, adicionar a resolução do NID e implementar somente os casos necessários com teste direcionado.

## Critérios de conclusão

- A identidade e a forma dos argumentos TLS usados pelo Limbo são demonstradas.
- O NID resolve para um handler HLE com teste que verifica módulo, offset e resultado.
- CTest, build canônica e runtime passam pelo import ou deixam um novo bloqueio explícito.
- Não declarar primeiro frame sem evidência direta.
