# Status — Meta 256

## Estado: Concluída (100%)

### PS4

- [x] Adicionado suporte a `VANDPS` VEX relativo a RIP; teste confirma destino `0x1759810` e comprimento de 8 bytes.
- [x] O emissor preserva `RSP`, `RBX`, `RBP` e `R12`–`R15` ao retornar de chamadas, com cobertura para chamadas diretas e indiretas por memória.
- [x] PS4 regenerado e compilado; o runtime não repetiu as leituras inválidas anteriores (`0xffffffffffffffd5` e `0x3f80000000000000`).
- [x] A execução avançou até o import pendente `WslcK1FQcGI#p#n` em `0x1C60DB8`, registrado para a Meta 257.

### PS5

- [x] `TEST EAX/RAX, imm32` (`A9`) decodificado e testado; o PS5 passou da leitura anterior `0xffffffffffffff8f`.
- [x] Diagnóstico GDB localizou a corrupção de `RSP/RBP` na cadeia `sub_7c3d30` → `sub_1793f70` → `sub_17935d0`.
- [x] Chamadas emitidas preservam `RSP`, `RBX`, `RBP` e `R12`–`R15`.
- [x] PS5 regenerado, compilado e executado; a leitura `0xffffffffffffffc7` não se repetiu.
- [x] A execução avançou até a leitura de 1 byte em `0xffffffffd3ae5aa0`, caller RVA `0x441f32`, no caminho de `sub_7c3f20`; registrada para a Meta 257.

### Validação

- [x] Build principal concluído.
- [x] CTest: 6/6 aprovado.
- [x] PS5 gerado, compilado e executado no diretório existente `work/PS5/PPSA21703_Vampire_Survivors/build`.
- [x] PS4 gerado, compilado e executado no diretório existente `work/PS4/CUSA47783_Vampire_Survivors/build`.
