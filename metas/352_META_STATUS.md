# Status — Meta 352

## Estado: Concluída (100%)

## Checklist

- [x] Registrar `0x5cfd10` como o alvo indireto atual após a Meta 351.
- [x] Confirmar o limite fixo de 20.480 seeds em `X86Lifter::lift_program` e a contagem idêntica no log de geração.
- [x] Confirmar que ampliar o limite para 32.768 descobriu 27.433 funções mas não registrou `0x5cfd10`; reverter a expansão.
- [x] Adicionar `0x5cfd10` ao manifesto e teste de prioridade de seeds explícitas sobre seeds genéricas.
- [x] Passar o CTest completo (6/6).
- [x] Regenerar e compilar o Limbo canônico (código 0).
- [x] Executar o Limbo e registrar o próximo alvo indireto.
- [x] Atualizar documentação e enviar a meta ao GitHub.

## Medição inicial

- CTest após a Meta 351: 6/6 aprovados.
- Execução Limbo: código 1; `HLE=0`; alvo não registrado em `source=0x5cfac0`, `guest=0x5cfd10`, slot `0x62bef8`.
- A expansão temporária para 32.768 seeds chegou a 27.433 funções, mas não registrou `0x5cfd10`; a expansão foi revertida.
- O seed explícito `0x5cfd10` foi priorizado e aparece registrado em `recompiled_main.cpp`.
- Geração canônica com PRX: 20.480 funções.
- Execução após a correção: código 1; ultrapassa `0x5cfd10` e para em `source=0x574580`, `guest=0x574950`, ainda com `HLE=0`.
- Ainda sem primeiro frame.
