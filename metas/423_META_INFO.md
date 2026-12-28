# Meta 423 — Registrar o destino indireto `0x219289` do salto em `0x21920D`

## Objetivo

Registrar e validar o destino guest `0x219289` observado no salto de registrador em `0x21920D`, avançando a rotina principal do Limbo.

## Evidências

- A Meta 422 registrou `0x1BA6B0`; o runtime ultrapassou a chamada em `0x3D0EE`.
- O bloqueio atual é `Unresolved JmpReg at 0x21920D`, destino guest `0x219289`.
- Preflight de `0x219289`: 20 instruções desconhecidas a partir de `0x2192F1`, bytes `FF FF FF 69 FF FF FF 99`.
- VideoOut abriu e registrou três buffers; ainda não há submit GNM, flip ou primeiro frame.

## Critérios

- Adicionar `0x219289` ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

Registrar o destino não comprova primeiro frame. É necessário observar submit, draw e flip reais.
