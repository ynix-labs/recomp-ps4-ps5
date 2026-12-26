# Status — Meta 279

## Estado: Concluída (100%)

## Checklist
- [x] Medir CTest e cobertura do Limbo com o seed `0x192D00`.
- [x] Confirmar os novos alvos inválidos `Vtable`: `0xBE388B00268C8305`, `0x0` e `0x1`.
- [x] Registrar o PC guest de origem em cada aviso de alvo indireto.
- [x] Adicionar teste para origem e alvo no texto UTF-8.
- [x] Rodar CTest 6/6, regenerar e compilar o Limbo.
- [x] Executar o Limbo e registrar o source PC dos próximos avisos: os alvos `0xBE388B00268C8305`, `0x0` e `0x1` vêm de `0x192D26`.
- [x] Atualizar os READMEs/documentação e preparar a meta para publicação.

## Validação
- `cmake --build build --parallel 8`: concluído.
- `ctest --test-dir build --output-on-failure`: 6/6 passaram.
- Limbo regenerado com `--seed 0x192D00` e compilado em `games/build/standalone/Limbo/build/Limbo.exe`.
- Execução com `data.pak` montado: `0x192D26` é `call [rax+0x10]`; resumo: HLE=190, syscalls desconhecidas=0, alvos indiretos sem registro=3. Ainda sem primeiro frame.
