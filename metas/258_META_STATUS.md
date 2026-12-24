# Status — Meta 258

## Estado: Concluída (100%)

### Linha de base medida após a Meta 257

- PS4: 13.239 funções; 43.610 instruções desconhecidas; 220/830 imports resolvidos. Runtime passou do import `WslcK1FQcGI#p#n` e parou numa leitura de 4 bytes em `0xffffffffffffff8d`, caller host RVA `0x29DFB1`.
- PS5: 20.480 funções; 167.101 instruções desconhecidas; 219/664 imports resolvidos. Runtime passou da leitura anterior em `0xffffffffd3ae5aa0` e parou numa escrita em `0xffffffff2c4800c8`.

### PS4

- [x] Implementado `lock cmpxchg16b` RIP-relative em `0x127B144`, com teste de decodificação/emissão.
- [x] Build PS4 passou e o runtime avançou além do erro anterior associado ao desvio em `sub_127ae70`.
- [x] O novo bloqueio foi isolado em `sub_239a5b0`; leitura inválida `0x3129D799` no caminho `sub_2393560` será tratada na Meta 259.

### PS5

- [x] Origem da escrita inválida em `0x7C5154` identificada: `AND RAX, imm32` (opcode `0x25`) não era decodificado e deslocava o fluxo, criando uma falsa instrução `pop rax`.
- [x] Implementada a forma acumuladora `AND EAX/RAX, imm32`, com teste que verifica a máscara e os limites das instruções seguintes.
- [x] O runtime PS5 passou da escrita inválida `0xffffffff2c4800c8`; o novo bloqueio em `0x497C55BB` dentro de `sub_7c3f20` será tratado na Meta 259.

### Validação parcial

- `ctest --test-dir build --output-on-failure`: 6/6 testes passaram.
- Build PS4: concluído; runtime avançou para o erro de leitura em `sub_239a5b0`.
- Build PS5: concluído sem falha; runtime avançou para nova leitura inválida em `sub_7c3f20`.
- O executável PS5 foi compilado com sucesso em `work/PS5/PPSA21703_Vampire_Survivors/build/cmake-mingw/VampireSurvivorsPS5.exe`.

### Próxima meta

- [Meta 259](259_META_INFO.md) — leitura por ponteiro inválido no PS4 e fluxo/instruções sobrepostos no PS5.
