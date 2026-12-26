# Meta 292 — Leitura inválida em `0x17BF47` no bootstrap do Limbo

## Objetivo
Investigar e corrigir a leitura guest `0xffffcaff` em `guest_pc=0x17bf47` depois que a Meta 291 eliminou a falha em `0x7f0ce`.

## Evidência
- A Meta 291 adicionou seed em `0x7f0c5` e os destinos indiretos; Limbo passou da falha anterior e reduziu alvos pendentes de 12 para 3.
- A execução atual parou em `guest_pc=0x17bf47` lendo `0xffffcaff`.
- O código gerado contém instruções `db` em `0x17bf43` e `0x17bf44`, antes de uma sequência desalinhada. O opcode efetivo é `XOR r32, r/m32` (`0x33`) com endereçamento SIB e `REX.B`; o lifter ainda não implementava essa forma e o emitter tratava bytes seguintes como instruções separadas.
- A implementação adiciona `XorRegMem`/`XorRegRipMem`, calcula flags lógicas e inclui teste da codificação `41 33 B4 CA 00 18 00 00` (`XOR ESI, [R10+RCX*8+0x1800]`).
- CTest passou 6/6. A execução posterior passou de `0x17bf47`, deixou zero destinos indiretos pendentes e avançou até o import `vsprintf` em `0x510DF0`.

## Escopo
Validar a sequência em `0x17bf40–0x17bf50`, adicionar seed de descoberta se confirmar a divergência, cobrir o decodificador com teste direcionado, executar CTest e a build canônica do Limbo, atualizar documentação e publicar no GitHub.

## Critérios de conclusão
- A leitura inválida em `0x17bf47` tem causa identificada e correção validada.
- CTest passa e Limbo avança além do endereço.
- Meta e documentação consolidada são atualizadas e publicadas.
