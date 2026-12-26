# Status — Meta 278

## Estado: Concluída (100%)

## Checklist
- [x] Medir baseline: CTest 6/6 e cobertura do `eboot.bin` do Limbo.
- [x] Confirmar o maior bloqueio runtime em `0x192D00` e localizar a relocação dinâmica que o aponta.
- [x] Rejeitar a varredura ampla após ela reduzir cobertura e exceder 1 GiB; usar seed explícito do log runtime.
- [x] Adicionar `--seed <hex-address>` repetível e encaminhá-lo a `additional_entry_points`.
- [x] Testar que uma entrada adicional vira função lifted.
- [x] Rodar CTest 6/6, regenerar e compilar o Limbo.
- [x] Confirmar que a cobertura com seed cresce uma função e que o aviso `0x192D00` desaparece no executável real.
- [x] Atualizar documentação e publicar a meta no GitHub.

## Baseline
- `ctest --test-dir build --output-on-failure`: 6/6 aprovados.
- Baseline `--coverage work/limbo/eboot.bin`: 10.598 funções, 611.748/620.048 instruções (98,6614%), 132/547 NIDs resolvidos.
- A relocação `0x500D30 -> 0x192D00` é relativa dinâmica (`sce_dynamic=true`); `--seed 0x192D00` aumenta a descoberta para 10.599 funções e 611.769 instruções, mantendo 98,6614%.
- O Limbo recompilado deixou de emitir o aviso para `0x192D00`; avançou até os avisos `Vtable` para `0xBE388B00268C8305`, `0x0` e `0x1`. Sem primeiro frame ainda.
