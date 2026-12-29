# Meta 464 — Registrar o alvo vtable `0x2E3670`

## Objetivo

Resolver a chamada virtual em `guest_pc=0x2E3225`, cujo slot `+0x18` da vtable `0x50ED30` aponta para `0x2E3670`, e avançar o runtime do Limbo até o próximo bloqueio real.

## Medição

- A Meta 463 passou CTest 6/6, tools 14/14, relinkou `ps4recomp` e compilou a build canônica com código 0.
- O runtime passou por `0x21EA45` e parou em `CallMemDisp` em `0x2E3225`: alvo indireto `0x2E3670`, `this=0x165E930`, vtable `0x50ED30`, slot `+0x18`.
- O C++ gerado não registra `sub_2e3670`; o bytecode em `0x2E3670` passa no preflight, que decodifica 618 instruções até `0x2E3894`.
- `ps4recomp --coverage` identificou 10.656 funções e 152/547 NIDs resolvidos.

## Critérios

- Confirmar que `0x2E3670` é o início correto do método chamado pelo slot `+0x18`.
- Adicionar a seed/registro mínimo necessário sem duplicar funções existentes.
- CTest passa 6/6; regenerar e compilar a build canônica; executar o runtime e confirmar avanço além de `0x2E3225`.
- Atualizar docs e publicar no GitHub antes da próxima meta.
