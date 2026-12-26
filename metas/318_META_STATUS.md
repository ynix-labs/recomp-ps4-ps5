# Status — Meta 318

## Estado: Concluída (100%)

## Checklist
- [x] Capturar o caminho dos wrappers e identificar o thunk PLT `0x38af90`.
- [x] Confirmar que a relocação faz `0x38af90` chamar `_ZdlPv`/`scec_free` no C++ gerado.
- [x] Adicionar `0x386c00` e `0x386cc0` ao manifesto cumulativo de seeds.
- [x] CTest 6/6 e testes Python 11/11 aprovados.
- [x] Regenerar e compilar a build única canônica do Limbo (código 0).
- [x] Executar o Limbo: passou por `0x2dea77` e parou em `Unresolved CallMemDisp at 0x2FDB8`, destino `0x2FB60`.
- [x] Registrar o próximo gargalo na Meta 319 e atualizar a documentação.

## Evidência da execução
Build medida em 26/12/2026. A saída `--coverage` do SELF do Limbo indica 10.662 funções, 609.291 instruções decodificadas (99,5989%) e 145/547 NIDs resolvidos. A execução montou `data.pak`, aplicou relocations e entrou no jogo; ultrapassou `0x2dea77` e interrompeu-se em `0x2fdb8`, com `this=0x23e0`, vtable `0x4f0480` e destino `0x2fb60`. O processo terminou com código `3221226505` depois de registrar o resumo. Não houve janela nem primeiro frame.
