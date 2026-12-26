# Meta 282 — Flags de ADD no bootstrap do Limbo

## Objetivo
Corrigir a emissão de `ADD r64, imm` para atualizar as flags x86-64 antes do `JE` em `0x199660`, permitindo que o caminho de alocação em `sub_199610` escolha o ramo correto.

## Evidência
- O rastreamento do Limbo chega a `sub_199610` com a alocação de 24 bytes retornando nulo.
- Em `0x19965C`, `ADD RCX, 32` (`48 83 C1 20`) era emitido somente como incremento do registrador e não atualizava `ZF`, `SF`, `CF`, `OF` nem `PF`.
- A instrução seguinte em `0x199660` é `JE`; ela consumia `ZF` antigo e desviava para o ramo que passa tamanho zero ao alocador.
- O teste direcionado valida o decode e a emissão das flags para essa codificação exata.

## Escopo
Implementar o resultado e as flags de ADD imediato para registradores de 64 e 32 bits, preservando a semântica de largura e o zero-extension de destinos de 32 bits. Validar com teste direcionado, CTest, medição do SELF, geração e build do Limbo; executar e registrar o resumo dos eventos.

## Resultado
- Correção de ADD imediato implementada e testada; CTest passou 6/6.
- Limbo regenerado e compilado com 10.670 funções. O executável atualizado tem 58.973.559 bytes.
- Runtime montou `data.pak`, permaneceu ativo sem janela e terminou o teste com HLE=190, zero syscalls desconhecidas, zero saltos indiretos sem alvo e nenhum problema registrado.
- GDB capturou o caminho em `sub_2ed090`; a Meta 283 acompanha o próximo estado do bootstrap.

## Critérios de conclusão
- O teste de `48 83 C1 20` verifica `RCX`, imediato, tamanho e atualização de flags.
- CTest passa integralmente.
- O Limbo é regenerado e compilado no diretório configurado; execução e cobertura são registradas.
- README principal, progresso e status/catalogo de metas refletem os resultados medidos.
