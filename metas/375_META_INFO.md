# Meta 375 — Investigação inicial de escrita durante o startup do Limbo

## Objetivo

Validar a hipótese inicial de que uma escrita guest em `sub_199180` causa o encerramento do Limbo.

## Evidência

- A Meta 374 implementou `SETcc` com destino em memória. CTest passou 6/6 e a build canônica do Limbo terminou com código 0.
- O runtime avançou pelas chamadas `sceKernelDebugRaiseException` e deixou de reportar a leitura inválida em `0x5D614C`.
- `ynix_query.py trace limbo --details` parou em uma exceção de `MemorySpace::translate` durante `write_bytes`; isso, isoladamente, não prova uma falha fatal, pois o runtime também usa exceções para fallback de memória esparsa.
- Uma execução terminou com código `0xC00000FD`, mas esta meta não estabeleceu uma ligação causal com a escrita observada.

## Critérios

- Determinar se a escrita em `sub_199180` é o crash fatal ou um evento normal do fallback.
- Se não for o crash fatal, registrar a hipótese como substituída e continuar a partir do sinal real do processo.
