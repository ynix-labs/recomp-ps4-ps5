# Meta 307 — Despacho virtual inválido em `0x2df2ff` no Limbo

## Objetivo
Rastrear o ponteiro inválido usado pelo despacho indireto em `guest_pc=0x2df2ff` e avançar o bootstrap do Limbo.

## Evidência
- Após a Meta 306, o runtime passa por `0x1932e3` e falha em `0x2df2ff` ao ler 8 bytes no endereço `0x90909090c3f88970`.
- O código recompilado faz `call [RAX+40]` em `sub_2df2f0`; portanto o endereço inválido é a base usada para buscar a entrada virtual.
- A mesma execução registrou sete despachos sem função: `0x387070`, `0x2e4a00`, `0x386c40` e `0x386940` (alguns repetidos em mais de uma vtable/offset).
- `0x2e4a00` possui corpo decodificado no código gerado, mas os quatro destinos não aparecem registrados no `SyncManager` da build atual.
- Experimento de geração com as quatro seeds adicionadas: o runtime voltou a falhar antes, em `0x1bb133`. Uma nova geração sem esses quatro endereços, usando apenas endereços extraídos das metas, também falhou em `0x1bb133`; portanto essa lista reconstruída não reproduz a geração anterior que passou por esse ponto.
- GDB confirmou novamente o caminho `sub_1a6540 -> sub_1a6630 -> sub_1a9650 -> sub_1baf20`. No acesso de `0x1bb133`, `RCX=0x5245204c` (bytes ASCII `L ER`) é usado como índice e o endereço calculado é `0x14a749878`. A origem dos argumentos e a configuração de seeds que permitia passar desse ponto ainda precisam ser esclarecidas.

## Escopo
Identificar por que a geração atual retorna à leitura inválida em `0x1bb133`, recuperar uma lista de seeds reproduzível e então retomar o despacho virtual em `0x2df2ff`. Adicionar teste direcionado se a causa envolver uma regressão no runtime ou no gerador.

## Critérios de conclusão
- A origem dos argumentos textuais em `sub_1baf20` está explicada com evidência de execução.
- A geração reproduzível passa por `0x1bb133` e `0x2df2ff` sem mascarar falhas de memória.
- CTest, build canônica e execução do Limbo são medidos novamente.
- O próximo estado e a ausência/presença de primeiro frame ficam documentados.
