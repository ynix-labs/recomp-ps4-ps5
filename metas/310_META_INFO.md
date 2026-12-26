# Meta 310 — Atualizar flags em `ADD reg, reg` no Limbo

## Objetivo
Corrigir a tradução de `ADD reg, reg` para atualizar as flags x86 consumidas por desvios condicionais; validar o caso `add rdx, rax` em `0x1a97bf` que atualmente pula as escritas do vetor de atributos do Limbo.

## Evidência inicial
- A execução normal do Limbo em 28/12/2026 às 17:49:54 repetiu a leitura inválida em `0x1bb133` e encerrou sem primeiro frame.
- GDB confirmou que `sub_1af0d0` chama `sub_1a9770` com o vetor vazio. O crescimento solicita 20 bytes e o alocador reutiliza `0x160bc00`, região que contém `textures/white.gnf`.
- A lista livre já continha `0x160bc00` com tamanho `0x20`; a liberação observada veio por `scec_free -> sub_38af90 -> sub_2d910 -> sub_2c990 -> sub_2c870 -> sub_18c220 -> sub_197890 -> sub_1ba500`.
- Em `sub_1a9770`, `0x1a97bf` é `ADD RDX,RAX`; a instrução seguinte `0x1a97c2` é `JE`. O emissor atual gera somente `ctx.regs[2] += ctx.regs[0]` para `OpKind::AddRegReg`, sem atualizar `ZF` ou as demais flags, então o `JE` pode consumir o `ZF` antigo do `CMP` e pular as cinco gravações do elemento.
- O bloco reutilizado mantém os dwords de `textures/white.gnf`, que depois chegam ao handler semântico e causam a leitura inválida em `0x1bb133`.
- Após corrigir as flags, a build canônica avançou além de `0x1bb133`; `run limbo --seconds 15` ficou ativo até o timeout e registrou três chamadas indiretas não resolvidas para `0x192d00` em `0x1930bb`. Não houve evidência de primeiro frame nessa execução.

## Escopo
Implementar flags corretas de `ADD reg, reg` para operandos de 32 e 64 bits no emissor C++; incluir regressão que verifica resultado, zero-extension e flags consumidas pelo `JE`; recompilar o Limbo e repetir CTest, cobertura e execução normal.

## Critérios de conclusão
- `AddRegReg` atualiza resultado, CF, ZF, SF, OF e PF segundo a largura do operando.
- Teste de regressão prova que `ADD RDX,RAX` limpa ZF quando o resultado é não zero; caso 32-bit também prova zero-extension.
- CTest e build canônica passam; execução do Limbo avança além de `0x1bb133` sem leitura inválida.
- Cobertura, próximo gargalo e estado de primeiro frame são medidos e registrados; documentação atualizada e commit enviado ao GitHub.
