# Meta 375 — Investigar escrita inválida durante o startup do Limbo

## Objetivo

Identificar e corrigir a escrita guest inválida em `sub_199180` que encerra o processo do Limbo com código `0xC00000FD`.

## Evidência

- A Meta 374 implementou `SETcc` com destino em memória. CTest passou 6/6 e a build canônica do Limbo terminou com código 0.
- O runtime avançou pelas chamadas `sceKernelDebugRaiseException` e deixou de reportar a leitura inválida em `0x5D614C`.
- `ynix_query.py trace limbo --details` capturou `MemorySpace::translate` durante `MemorySpace::write_bytes`, chamado por `sub_199180` e `sub_193770`.
- Uma execução terminou com código de processo `0xC00000FD`; ainda não há frame.

## Critérios

- Capturar endereço e `guest_pc` exatos da escrita que falha e determinar se a causa é lifter, memória guest ou alocador.
- Aplicar correção mínima e adicionar teste regressivo.
- CTest 6/6 e build canônica do Limbo com código 0.
- Rodar novamente o Limbo e registrar o próximo bloqueio.
