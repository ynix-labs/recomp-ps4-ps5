# Meta 330 — Emitir o bloco de jump table `0x1bafba`

## Objetivo
Registrar e emitir o bloco de caso `0x1bafba` selecionado pelo despacho por tabela em `0x1bafb8`, mantendo a interpretação dos offsets signed da tabela.

## Evidência inicial
- A Meta 329 semeou `0x18cf70`; a execução avançou até `Unresolved JmpReg at 0x1BAFB8`.
- O C++ gerado calcula `RCX = base + sign_extend(read32(base + index*4))`, com base `0x1bb19c`.
- Na execução medida, o destino foi `0x1bafba`; a primeira entrada da tabela é `1e fe ff ff` (`-0x1e2`), que confirma esse destino.
- `0x1bafba` é um bloco de caso dentro da função `0x1baf20`, não uma função independente conhecida no C++ gerado.

## Escopo
Adicionar o destino básico `0x1bafba` ao manifesto para que o despachante registre o bloco, regenerar e compilar uma build única do Limbo, executar e avaliar a passagem pela tabela.

## Critérios de conclusão
- O destino calculado `0x1bafba` é emitido e o runtime passa pelo despacho ou mostra um bloqueio específico posterior.
- CTest, build única e execução são medidos.
- Atualizar documentação e publicar no GitHub; não alegar primeiro frame antes de observá-lo.
