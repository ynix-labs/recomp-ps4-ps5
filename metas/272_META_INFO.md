# Meta 272 — Endereçamento SIB de `MOV` imediato no Limbo

## Objetivo
Preservar base e índice SIB ao emitir `MOV r/m8, imm8`, para que o terminador de `Config` seja gravado no fim da string.

## Evidência
- Com `data.pak` presente, o Limbo ainda falha com `/libexec`.
- GDB mostra que `sub_1857c0` copia `Config`, mas a sequência de bytes em `0x18580B` é `C6 04 08 00`, isto é, `mov byte ptr [rax+rcx], 0`.
- O lifter emitia esse endereço como `[rax]`, apagando o `C` inicial em vez de gravar NUL no fim; o parser de `Config` então produzia uma sequência vazia.
- A chamada posterior a `sub_189720` com índice zero transforma a base nula em `/libexec` e causa a leitura inválida.

## Escopo
- Preservar o índice SIB no decoder e no emissor de `MOV r/m, imm`.
- Adicionar teste regressivo para `C6 04 08 00` e validar a forma emitida.
- Regenerar e compilar o Limbo, executar com `data.pak`, e registrar o próximo bloqueio ou o primeiro frame.

## Resultado e critério de conclusão
A regressão passa, o build do Limbo recompila com os assets e o código gerado preserva o índice SIB. O teste de inicialização foi executado; ele revelou um bloqueio posterior no bootstrap de memória direta, registrado para a Meta 273. O primeiro frame segue pendente.
