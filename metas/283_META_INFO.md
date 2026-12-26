# Meta 283 — Nó sentinela da árvore no bootstrap do Limbo

## Objetivo
Identificar por que `sub_2ed090` não reconhece o nó sentinela ao consultar o campo guest `[node+0x19]` e corrigir a inicialização ou a leitura desse campo.

## Evidência
- Após a Meta 282, o Limbo é regenerado e compilado, monta `data.pak` e permanece ativo, ainda sem janela.
- O resumo registra 190 chamadas HLE, zero syscalls desconhecidas, zero saltos indiretos sem alvo e nenhum problema de runtime.
- GDB capturou a pilha `sub_2ed090` → `sub_2ecf00` → `sub_1654b0`.
- `sub_2ed090` executa `cmp byte ptr [RDX+0x19], 0` e só trata o nó como sentinela quando o byte é diferente de zero.
- Na captura, o endereço guest `0x800` contém os links da árvore apontando para a raiz `0x5700C0`, mas o byte em `0x819` vale zero. A busca então percorre o nó sentinela como se fosse um nó normal.

## Escopo
Rastrear a criação e todas as escritas do campo `[0x800+0x19]`, confirmar o layout esperado pela rotina e localizar se a divergência nasce no lifter, na alocação ou na inicialização da árvore. Só então implementar a correção mínima, com teste direcionado.

## Critérios de conclusão
- Causa do valor incorreto em `[0x800+0x19]` identificada com endereço/instrução e caminho reproduzível.
- Correção mínima com teste direcionado e CTest completo.
- SELF medido novamente; Limbo regenerado, compilado e executado com `data.pak`.
- Resumo do runtime, estado da janela/primeiro frame e documentação registrados.
