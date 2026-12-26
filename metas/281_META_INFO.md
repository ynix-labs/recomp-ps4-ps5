# Meta 281 — OR de memória no alocador do Limbo

## Objetivo
Implementar `OR r/m32, r32` (opcode `0x09`) para os modos base/SIB usados pelo alocador em `0x199805` e `0x199809`, preservando a decodificação do fluxo e avançando o bootstrap PS4.

## Estado inicial
- Após a Meta 280, o processo continua ativo e consome CPU, mas `MainWindowHandle=0`.
- O resumo do runtime registra `HLE=190`, zero syscalls desconhecidas e zero alvos indiretos sem registro.
- A geração usa os seeds `0x192D00` e `0x1936D0`; há 10.674 funções e cobertura de instruções decodificadas de 98,8425%.
- Ainda não há primeiro frame.
- A Meta 281 confirmou que `sub_199610` contém operações `OR` com destino em memória. Em `0x199805` (`41 09 5E 28`) e `0x199809` (`43 09 7C 86 2C`), o lifter emitia bytes desconhecidos e interpretava bytes do ModRM como instruções independentes. O decoder e emissor agora cobrem os modos base, SIB e RIP-relative, com atualização de flags e testes direcionados.
- CTest passou 6/6 nesta medição. `--coverage work/limbo/eboot.bin` reporta 10.640 funções, 98,8768% (614.984 instruções decodificadas) e 132/547 NIDs resolvidos.

## Escopo
 Corrigir o OR de memória base/SIB e seu endereço RIP-relative, com teste de comprimento, registradores, deslocamento, emissão e flags. Manter um único diretório de build do Limbo.

## Critérios de conclusão
- O alocador decodifica `0x199805`/`0x199809` sem desalinhamento.
- Correção implementada e coberta por testes de modos base, SIB e RIP-relative.
- CTest passou 6/6. A execução ainda não abre janela; o rastreamento isolou um bloqueio seguinte em `ADD RCX, 32`, registrado na Meta 282.
- README principal, progresso e índice atualizados; commit e push registrados junto da meta seguinte.
