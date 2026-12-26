# Status — Meta 259

## Estado: Em andamento

### Medições atuais

- PS4: 17.215 funções descobertas; 88.522 instruções desconhecidas de 8.926.130 (medição de 25/12/2026; 0,99%). O executável atual ainda encerra com código 1 lendo `0x312E6F19` em `sub_239a5b0`, guest `0x239A64F`.
- PS5: 20.480 funções descobertas; 180.342 instruções desconhecidas de 10.510.560 (medição de 25/12/2026; 1,71%). O executável atual ainda encerra com código 1 ao escrever em `0xC9634804C183083A` dentro de `sub_489e60`.

### PS4

- [ ] Corrigir a origem do ponteiro nulo em `sub_239a5b0`: no trace, `scec_strcmp` recebe `RDI=0x533A160` e `RSI=0`. Rastrear por que o objeto/campo de origem está nulo antes da leitura em `0x10`; não mascarar o acesso inválido.

### PS5

- [x] Corrigir o fallthrough de Jcc quando o endereço sequencial decodificado está sobreposto; a geração passou a emitir `goto loc_7c55b9` após o Jcc em `0x7C55B3`.
- [x] Adicionar teste sintético que cobre os limites de instrução e o caminho condicional do Jcc sobreposto.
- [x] Corrigir `FS:[0]`: o código gerado agora lê `ctx.fs_base`; o `main` aloca um bloco TLS guest e preserva a base ao inicializar funções de startup. CTest cobre a emissão.
- [x] Revalidar o runtime após as correções; a falha anterior em `FS:[0]-24` não é mais o bloqueio atual.
- [x] Implementar `OR AL, imm8` (`0x0C`) no lifter/emissor; o teste sintético cobre `OR AL, 0x40`, que faltava em `0x489F4B`.
- [x] Implementar CMOVcc com fonte em memória, endereçamento base/SIB e RIP-relative; teste cobre `cmovne rax, [rbp-0x340]` e `cmove eax, [rip+0x10]`. A função de alocação `sub_7c1f40` tinha essa instrução não tratada em `0x7C20E8`.
- [ ] Corrigir a escrita inválida em `sub_489e60` para `0xC9634804C183083A`. O código gerado chega a `scec_memcpy` (`sub_1c32140`) antes da escrita; rastrear a origem do destino retornado pelo helper de string `sub_7c2990`.

### Validação atual

- `cmake --build build -j2` e `ctest --test-dir build --output-on-failure`: passaram; 6/6 testes verdes após adicionar `OR AL, imm8`.
- Os executáveis PS4 e PS5 foram regenerados e recompilados em sequência com o gerador atualizado; as duas execuções terminaram com código 1. Nenhuma chegou ao primeiro frame.
- PS4: a recompilação após `OR AL, imm8` ainda falha lendo `0x312E6F19` em `0x239A64F`. GDB mostra `scec_strcmp(0x533A160, 0)` no caminho; a origem do campo nulo ainda precisa ser corrigida.
- PS4: o build regenerado em 25/12/2026 concluiu; o executável foi iniciado e terminou com código 1. O log confirmou a leitura inválida em `0x312E6F19`; o campo que fornece `RSI=0` ainda não está identificado.
- PS5: o executável recém-recompilado emite `OR AL, 0x40` em `0x489F4B`, mas a execução continua falhando ao escrever em `0xC9634804C183083A`. O trace ainda passa por `sub_489e60`, `sub_c09880` e `sub_7c3d30`.
- PS5: a geração de 25/12/2026 emite CMOVNE corretamente em `0x7C20E8`, com leitura de `[rbp-0x340]`; a compilação e a execução deste binário ainda estão pendentes.
- PS5: no trace anterior, a sétima chamada a `sub_7c2990` solicitou tamanho `0x7C0001` a `sub_7c1f40` e retornou `0xC9634804C183083A`. A instrução `OR AL, 0x40` foi implementada e testada, mas não foi suficiente para remover a falha; continuar rastreando a origem do tamanho/destino.
- Scanner em 25/12/2026 (`python tools/scan_missing_ops.py --platform both --top 5 --mnemonics`): PS4 88.522/8.926.130 desconhecidas; PS5 180.342/10.510.560. A diferença em relação à medição anterior inclui a nova instrução `OR AL, imm8`; as contagens de funções são estáveis.
- CTest em `build/` passou em 25/12/2026: 6/6 testes verdes.
- `tools/ynix_query.py build both` agora executa as plataformas em sequência para limitar a pressão de memória.
