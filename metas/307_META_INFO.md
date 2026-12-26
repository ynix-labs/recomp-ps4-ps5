# Meta 307 — Despacho virtual inválido em `0x2df2ff` no Limbo

## Objetivo
Rastrear o ponteiro inválido usado pelo despacho indireto em `guest_pc=0x2df2ff` e avançar o bootstrap do Limbo.

## Evidência
- Após a Meta 306, o runtime passa por `0x1932e3` e falha em `0x2df2ff` ao ler 8 bytes no endereço `0x90909090c3f88970`.
- O código recompilado faz `call [RAX+40]` em `sub_2df2f0`; portanto o endereço inválido é a base usada para buscar a entrada virtual.
- A mesma execução registrou sete despachos sem função: `0x387070`, `0x2e4a00`, `0x386c40` e `0x386940` (alguns repetidos em mais de uma vtable/offset).
- `0x2e4a00` possui corpo decodificado no código gerado, mas os quatro destinos não aparecem registrados no `SyncManager` da build atual.

## Escopo
Identificar a origem do objeto em `0x2df2ff`, validar os métodos virtuais envolvidos e incluir somente os destinos guest comprovados. Adicionar teste direcionado se a causa envolver uma regressão no runtime ou no gerador.

## Critérios de conclusão
- A origem do objeto e do endereço inválido está explicada com evidência de execução.
- O reparo mínimo passa por `0x2df2ff` sem mascarar falhas de memória.
- CTest, build canônica e execução do Limbo são medidos novamente.
- O próximo estado e a ausência/presença de primeiro frame ficam documentados.
