# Meta 278 — Entrada adicional para salto indireto do Limbo

## Objetivo
Permitir incluir um destino guest observado em um aviso de salto indireto como entrada adicional de lift, eliminando o salto não registrado para `0x192D00` no bootstrap do Limbo sem ampliar a descoberta global de funções.

## Evidência
- O console do Limbo repete `JmpReg` para `guest=0x192D00`.
- `ps4recomp --locate work/limbo/eboot.bin 192d00` retorna `null`; `--preflight` decodifica instruções nesse endereço.
- A relocação no endereço `0x500D30` aponta para `0x192D00`, tipo `R_X86_64_RELATIVE`, com `sce_dynamic=true`.
- Uma tentativa de varrer amplamente os destinos de relocação dinâmica elevou a descoberta para 19.643 funções, baixou a cobertura para 71,8617% e consumiu mais de 1 GiB; essa abordagem foi descartada.

## Escopo
Adicionar `--seed <hex-address>` repetível ao CLI, encaminhar os endereços a `Ps4Binary::additional_entry_points`, testar a inclusão e validar a execução do Limbo com `0x192D00`.

## Critério de conclusão
O CLI aceita o seed guest; o teste confirma que uma entrada adicional se torna função lifted; CTest passa; a cobertura aumenta uma função sem regressão; o Limbo recompila e deixa de emitir o aviso para `0x192D00`.
