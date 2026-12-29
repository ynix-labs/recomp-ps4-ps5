# Meta 428 — Registrar o alvo indireto `0x2164EC` do salto em `0x2164C7`

## Objetivo

Registrar o destino guest observado no `JmpReg` atual do Limbo e medir o próximo avanço do runtime.

## Evidências

- A Meta 427 corrigiu o fallthrough após call em blocos sobrepostos; a execução passou por `guest_pc=0x216469`.
- O runtime seguinte parou em `Unresolved JmpReg at 0x2164C7`, com `source=0x2164C7` e alvo guest `0x2164EC`.
- Preflight de `0x2164EC` encontra 34 instruções incompletas; primeiro endereço `0x216771`.

## Critérios

- Registrar `0x2164EC` no manifesto cumulativo do Limbo e no teste de encaminhamento.
- Passar teste direcionado das ferramentas e preflight do alvo no ELF real.
- Regenerar/compilar uma build canônica e medir o runtime até o próximo bloqueio, sem alegar primeiro frame sem evidência.
- Atualizar documentação e publicar no GitHub.
