# Meta 306 — Ponteiro TLS inválido em `0x1932e3` no Limbo

## Objetivo
Identificar a origem do endereço `0xffffffffffffffe0` carregado em `guest_pc=0x1932e3` e avançar o bootstrap do Limbo.

## Evidência
- A Meta 305 adicionou seeds para métodos virtuais não registrados; o runtime passou de `0x1bb133`.
- A execução canônica falha ao ler `0xffffffffffffffe0` (8 bytes) em `0x1932e3`.
- O código gerado em `sub_1932c0` lê `FS:[0]`, soma o valor global em `0x510AE0` e tenta ler `[RAX]` em `0x1932e3`.
- O resumo reporta oito alvos indiretos sem registro; ainda não foi confirmado se algum deles causa o estado TLS inválido.
- Um watchpoint no backing store capturou o zeramento: `scec_memcpy` em `sub_38afc0` copia `0x501250` bytes de `0x3bfd040` para `0xa04b60`, faixa que cobre `FS_BASE=0xd70800`. O runtime inicializa corretamente `FS:[0]` com `0xd70800`, mas a cópia do jogo o sobrescreve.
- A configuração anterior colocava heap/TLS/dynamic maps no intervalo `0x570000–0x146fa00`, que intersecta a cópia. A correção reserva 32 MiB e coloca o heap do runtime a partir de `image_end+16 MiB`, acima da faixa copiada pelo bootstrap do Limbo.
- Com essa separação, o runtime deixa de falhar em `0x1932e3`. Os três destinos virtuais observados foram incluídos; a nova execução passou também desse ponto e agora falha em `0x2df2ff`, lendo `0x90909090c3f88970`. Os avisos restantes apontam destinos `0x387070`, `0x2e4a00`, `0x386c40` e `0x386940`, que não estão registrados no dispatcher.

## Escopo
Manter heap, TLS e dynamic maps do runtime fora da faixa copiada pelo bootstrap; adicionar teste da configuração gerada; validar CTest, build e execução do Limbo.

## Critérios de conclusão
- A causa do valor inválido em `0x1932e3` está identificada e tratada.
- CTest passa e a build canônica conclui.
- O Limbo avança além de `0x1932e3`; o próximo estado fica documentado.
- Documentação e GitHub são atualizados.
