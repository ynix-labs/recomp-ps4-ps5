# Meta 303 — Lifter de `ADD AL, imm8` no bootstrap do Limbo

## Objetivo
Decodificar e emitir corretamente o opcode accumulator `ADD AL, imm8` encontrado em `0x7f0c5` no ELF real do Limbo, eliminando o desalinhamento que leva à leitura inválida em `0x7f0ce`.

## Evidência
- O runtime falha lendo um endereço inválido em `guest_pc=0x7f0ce`.
- A sequência original inclui `04 BF` em `0x7f0c5`, que representa `ADD AL, 0xBF`.
- O código gerado atualmente marca `0x7f0c5` como `db`; as instruções seguintes ficam desalinhadas.
- A nova medição `--coverage` do SELF reportou 10.662 funções e 609.291 instruções decodificadas (99,5989%).

## Escopo
Adicionar decodificação/emissão para `ADD AL, imm8`, preservar os outros bits de RAX e atualizar flags; incluir teste direcionado, executar CTest, rebuild e executar o Limbo para medir o próximo estado.

## Critérios de conclusão
- `ADD AL, imm8` é decodificado e emitido com resultado e flags corretos.
- Teste direcionado e CTest passam.
- A build canônica do Limbo conclui e a execução real não falha mais em `0x7f0ce` por desalinhamento.
- Documentação consolidada e GitHub atualizados.
