# Meta 424 — Registrar o destino vtable `0x37A1F0` da chamada em `0x2166FB`

## Objetivo

Registrar e validar o destino guest `0x37A1F0` observado na chamada virtual em `0x2166FB`, avançando a execução do Limbo.

## Evidências

- A Meta 423 registrou `0x219289`; o runtime ultrapassou o salto em `0x21920D`.
- O bloqueio atual é `Unresolved CallMemDisp at 0x2166FB`, com `this=0x2E7900`, vtable base `0x2642590` e destino guest `0x37A1F0`.
- Preflight de `0x37A1F0`: 19 instruções desconhecidas a partir de `0x37A24C`, bytes iniciais `C5 C1 6A C6 C5 F9 7F 47`.
- VideoOut abriu e registrou três buffers; ainda não há submit GNM, flip ou primeiro frame.

## Critérios

- Adicionar `0x37A1F0` ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
