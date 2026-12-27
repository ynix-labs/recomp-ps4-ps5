# Status — Meta 364

## Estado: Concluída (100%)

## Checklist

- [x] Registrar a falha `Unresolved CallMemDisp` em `0x5C8B71` e o alvo guest `0x5C87F0`.
- [x] Confirmar no código gerado que a vtable inicializada em `0x5C8750` contém `0x5C87F0` no slot chamado em `0x5C8B71`.
- [x] Registrar `0x5C87F0` no manifesto cumulativo do Limbo e confirmar que foi emitido como `sub_5c87f0`.
- [x] Adicionar/atualizar teste de encaminhamento do manifesto e executar CTest.
- [x] Gerar e compilar o Limbo; medir o runtime após a chamada.
- [x] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Build canônica com seed `0x5C87F0`: código 0; CTest: 6/6 aprovados.
- A função `sub_5c87f0` está declarada e registrada em `recompiled_functions.hpp`/`recompiled_main.cpp`.
- O runtime passou por `Unresolved CallMemDisp at 0x5C8B71` e parou em `Unresolved JmpReg at 0x5C8E2B`, destino guest `0x5C8E68`.
- Ainda sem primeiro frame.
