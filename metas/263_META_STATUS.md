# Status — Meta 263

## Estado: Concluída (100%)

## Evidência inicial
- Depois da implementação de `XOR EDX, 0x20` em `0x19925B`, o `Limbo.exe` recompilou com sucesso.
- O binário atualizado é `games/build/standalone/Limbo/build/Limbo.exe`; a cópia obsoleta em `games/build/standalone/Limbo/Limbo.exe` foi removida depois de ser identificada como a causa do diagnóstico antigo continuar aparecendo.
- A execução correta encerra antes da janela ao escrever 8 bytes em `0x3FFFFFF0`; o diagnóstico mostra base `0`, tamanho `22.477.312` e offset `1.073.741.808`.
- O endereço de retorno nativo `0x1C1C51` está em `sub_199180`. A instrução guest `0x199279` escreve em `[RDI + 0x1998]`; nesse ponto `RDI=0x3FFFFFF0`.
- O rastreamento confirmou o pedido de mapeamento direto de 1 GiB. O runtime rejeitava o tamanho porque a memória era apenas um vetor contíguo de 22 MB; o jogo então acessava páginas altas do mapeamento esperado.
- `MemorySpace` agora aceita um mapeamento esparso de 1 GiB sem reservar 1 GiB de RAM. A regressão grava e lê `0x3FFFFFF0` por esse mapeamento.
- `cmake --build build --parallel 2` e `ctest --test-dir build --output-on-failure` passaram; o `Limbo.exe` recompilado avançou além do acesso e parou no import `-2IRUCO--PM#n#l` em `0x511018`, alvo da Meta 264.

## Checklist
- [x] Incluir dados suficientes no diagnóstico para identificar endereço, tamanho e função chamadora.
- [x] Reproduzir e identificar a escrita inválida em `sub_199180`.
- [x] Corrigir o mapeamento de 1 GiB com backing esparso e teste direcionado.
- [x] Rodar as suítes, recompilar e executar o Limbo novamente.
