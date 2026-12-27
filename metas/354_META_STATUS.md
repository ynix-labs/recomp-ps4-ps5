# Status — Meta 354

## Estado: Concluída (100%)

## Checklist

- [x] Capturar o alvo `0x588770` na chamada virtual em `0x58ca7e`.
- [x] Confirmar que o gerador emite `sub_588770` e registra o destino no dispatcher.
- [x] Confirmar seed do manifesto e cobertura no teste de encaminhamento.
- [x] Executar CTest, gerar/compilar e rodar o Limbo.
- [x] Registrar o próximo bloqueio observado, `0x574AA0`, na Meta 355.

## Medição inicial

- Build canônica Limbo: código 0; `recompiled_main.cpp` registra `0x588770` para `sub_588770`.
- CTest: 6/6 suítes passaram.
- Runtime após regenerar: código 1, `HLE=0`; a execução parou antes da vtable, em `source=0x5745A7`, alvo `0x574AA0` sem registro.
- `0x588770` está incluído no executável gerado; ainda não houve frame.
- Ainda sem primeiro frame.
