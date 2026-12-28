# Status — Meta 392

## Estado: Concluída (100%)

- [x] Identificar o parser `sub_219BE0`, o chamador `0x1B8F89` e o carregador anterior `sub_18CD70`.
- [x] Correlacionar buffer `0x171E2A0`, tamanho `0x270` e owner `0x171DB50`.
- [x] Capturar o caminho `derived/ps4/data/shaders/fixedfunction.fxFixedFunction2DUVVS.d`.
- [x] Encontrar o registro 1352 de `limbo_boot.pkgps4` pelo CRC32 case-folded `0x479D7518`; offset lógico `0x12472CE`, tamanho `0x270`.
- [x] Confirmar que os primeiros 32 bytes do registro coincidem com o buffer observado no runtime.

## Medições

- `ctest --test-dir build --output-on-failure`: 6/6 passaram.
- `ps4recomp --coverage work/limbo/eboot.bin`: 10.662 funções; ~99,6% das instruções decodificadas.
- Limbo por 10 segundos: o parser registrou `shaderBinarySize 624` e `Program size 8720`; a sessão ficou ativa até o limite do harness, sem primeiro frame.
- A Meta 393 trata a divergência comprovada entre o tamanho do registro e o tamanho calculado pelo parser.
