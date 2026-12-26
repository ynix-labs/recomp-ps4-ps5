# Meta 285 — `OR EAX, imm32` no bootstrap do Limbo

## Objetivo
Decodificar e emitir a forma acumuladora `OR EAX, imm32` (`0D id`) encontrada no caminho de bootstrap do Limbo, evitando desalinhamento do fluxo de instruções e leituras guest inválidas.

## Evidência
- O runtime chegou a `sub_2257A0` e falhou ao ler `0xFFFFFFFFFFFFFF92` em `0x2257E2`.
- A inspeção da memória guest mostrou `0D 00 40 92 00` em `0x2257BF`: `OR EAX, 0x924000`. O mesmo padrão aparece em `0x2257E1`.
- O lifter já tratava `OR` imediato via ModRM, mas não o encoding curto de acumulador `0D`; o byte imediato era interpretado como instrução e corrompia o fluxo.
- O decoder agora mapeia `0D id` a `OrRegImm32`, preservando a semântica de 32 bits e a extensão de imediato para o prefixo REX.W.
- Teste direcionado confirma kind, registrador, imediato e comprimento da instrução.
- CTest passou 6/6. O executável foi regenerado e o runtime passou de `0x2257E2`; depois de incluir `0x2E7830` e `0x1BA0C0`, avançou até `0x362D40`, revelando quatro novos destinos indiretos. O log desta execução está em `games/build/standalone/Limbo/runtime-console.log`.

## Escopo
Validar o decoder e emissor com CTest; regenerar, compilar e executar o Limbo em `games/build/standalone/Limbo/build/Limbo.exe`; registrar o próximo avanço do runtime e publicar código e documentação.

## Critérios de conclusão
- `0D id` é decodificado como uma única instrução de cinco bytes e emitido como OR no acumulador.
- CTest completo passa.
- O executável canônico do Limbo é atualizado e executado.
- O resumo de runtime e o estado de janela/primeiro frame são documentados.
- Meta e documentação consolidada são enviadas ao GitHub.
