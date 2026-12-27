# Status — Meta 353

## Estado: Concluída (100%)

## Checklist

- [x] Capturar a falha atual: `source=0x574580`, alvo `0x574950`.
- [x] Confirmar que `0x574580` salta pela slot `0x628a68` para `0x574950`.
- [x] Confirmar que `0x574950` é código executável decodificável no PRX.
- [x] Adicionar o seed ao manifesto e cobrir o encaminhamento com teste.
- [x] Rodar CTest completo (6/6).
- [x] Regenerar e compilar a build canônica do Limbo (código 0).
- [x] Executar o Limbo e medir o próximo bloqueio.
- [x] Atualizar documentação e enviar a meta ao GitHub.

## Medição inicial

- Limbo build: código 0 após a Meta 352.
- Execução: código 1, `HLE=0`, alvo indireto não registrado `0x574950`.
- Seed explícito `0x574950` gerado e registrado em `recompiled_main.cpp`.
- Execução após a correção: ultrapassa `0x574950` e para em `source=0x58ca7e`, chamada virtual com `this=0x2642d80`, vtable `0x2642cc0` e alvo `0x588770`.
- Ainda sem primeiro frame.
