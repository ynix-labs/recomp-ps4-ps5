# Status — Meta 263

## Estado: Em andamento

## Evidência inicial
- Depois da implementação de `XOR EDX, 0x20` em `0x19925B`, o `Limbo.exe` recompilou com sucesso.
- O binário atualizado é `games/build/standalone/Limbo/build/Limbo.exe`; a cópia obsoleta em `games/build/standalone/Limbo/Limbo.exe` foi removida depois de ser identificada como a causa do diagnóstico antigo continuar aparecendo.
- A execução correta encerra antes da janela ao escrever 8 bytes em `0x3FFFFFF0`; o diagnóstico mostra base `0`, tamanho `22.477.312` e offset `1.073.741.808`.
- O endereço de retorno nativo `0x1C1C51` está em `sub_199180`. A instrução guest `0x199279` escreve em `[RDI + 0x1998]`; nesse ponto `RDI=0x3FFFFFF0`.
- A causa do ponteiro alto ainda precisa ser rastreada até a inicialização que o fornece; o primeiro frame não foi alcançado.

## Checklist
- [x] Incluir dados suficientes no diagnóstico para identificar endereço, tamanho e função chamadora.
- [x] Reproduzir e identificar a escrita inválida em `sub_199180`.
- [ ] Corrigir a causa raiz com teste direcionado.
- [ ] Rodar as suítes, recompilar e executar o Limbo novamente.
