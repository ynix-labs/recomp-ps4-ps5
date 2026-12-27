# Meta 353 — Registrar o alvo indireto `0x574950`

## Objetivo

Levantar e registrar `0x574950`, alvo da chamada indireta observada em `0x574580` após a Meta 352.

## Evidência

- A Meta 352 adicionou `0x5cfd10` ao manifesto e a execução passou desse destino.
- O runtime agora informa `source=0x574580 guest=0x574950`, com `HLE=0` e sem syscalls desconhecidas.
- `0x574950` ainda não aparece como função registrada no executável gerado.

## Escopo

Inspecionar o wrapper e o slot que fornece `0x574950`, determinar se é uma função guest válida e adicioná-la como seed explícita quando confirmado. Regenerar, compilar e executar apenas a build canônica do Limbo.

## Critérios de conclusão

- A origem e a validade do destino ficam demonstradas com bytes/fluxo do ELF ou PRX.
- Um teste cobre o seed ou o mecanismo mínimo necessário.
- CTest e build passam; o runtime confirma que ultrapassou o alvo ou identifica o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
