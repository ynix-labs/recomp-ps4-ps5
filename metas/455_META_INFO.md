# Meta 455 — Registrar em lote 51 alvos válidos da vtable `0x4F0B40`

## Objetivo

Adicionar ao manifesto cumulativo os 51 destinos novos da vtable `0x4F0B40` cujo preflight decodifica sem encontrar opcode desconhecido.

## Evidência

- A Meta 454 capturou 62 slots não nulos da vtable `0x4F0B40` até `+0x200` em uma execução.
- Nove endereços já estavam no manifesto; 51 destinos novos decodificam ou terminam em borda de fluxo incompleta sem opcode desconhecido.
- `0x3A950` começa com instrução desconhecida; `0x3B2B0` encontra instrução desconhecida após 84 instruções e fica fora deste lote.

## Critérios

- Registrar os 51 destinos validados em `tools/seeds/limbo.txt` e cobrir o encaminhamento no teste do manifesto.
- Rodar CTest, regenerar e compilar a build canônica e executar Limbo.
- Registrar o novo estado do runtime, atualizar documentação e publicar a meta no GitHub.
