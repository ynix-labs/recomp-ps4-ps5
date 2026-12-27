# Meta 353 — Registrar o alvo indireto `0x574950`

## Objetivo

Levantar e registrar `0x574950`, alvo da chamada indireta observada em `0x574580` após a Meta 352.

## Evidência

- A Meta 352 adicionou `0x5cfd10` ao manifesto e a execução passou desse destino.
- O runtime agora informa `source=0x574580 guest=0x574950`, com `HLE=0` e sem syscalls desconhecidas.
- `0x574950` ainda não aparece como função registrada no executável gerado.
- `0x574580` é um thunk `jmp [rip+disp32]` para a slot `0x628a68`; o mapa emitido contém `0x628a68 -> 0x574950`.
- `0x574950` é um alvo de código do segmento executável do PRX; o preflight decodifica instruções a partir desse endereço antes de chegar ao primeiro opcode desconhecido.

## Escopo

Adicionar o alvo confirmado ao manifesto cumulativo do Limbo e verificar que a ferramenta encaminha o seed. Regenerar, compilar e executar apenas a build canônica do Limbo.

## Critérios de conclusão

- A origem e a validade do destino ficam demonstradas com bytes/fluxo do ELF ou PRX.
- Um teste cobre o seed ou o mecanismo mínimo necessário.
- CTest e build passam; o runtime confirma que ultrapassou o alvo ou identifica o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
