# Meta 280 — Estado do objeto na chamada virtual `0x192D26` do Limbo

## Objetivo
Corrigir a causa dos alvos inválidos em `call [rax+0x10]` (`0x192D26`) e avançar o bootstrap do Limbo.

## Evidência inicial
- O aviso da Meta 279 identifica `source=0x192D26` para os três alvos.
- Antes da chamada, o código recompilado lê `RAX = mem.read64(RDI)` e depois `target = mem.read64(RAX + 16)`.
- A instrução desconhecida `MOV CL, DL` em `0x19928C` desalinhava a decodificação; o byte seguinte era emitido como `SAR [RBX+1], 1`, alterando a vtable de `0x500E00` para `0x280700`.
- A execução atual registra HLE=190, 0 syscalls desconhecidas e 3 alvos indiretos sem registro; ainda não há primeiro frame.

## Escopo
Adicionar suporte a `MOV r8,r8` no lifter/emissor e inicializar TLS exclusivo nas threads guest criadas pelo HLE. Manter um build do Limbo.

## Critério de conclusão
Teste direcionado de decodificação/emissão, CTest 6/6, regeneração e compilação do Limbo, execução real com avanço além dos bloqueios `0x192D26` e `0x19928C`, atualização da documentação e publicação no GitHub.

## Resultado
CTest passou 6/6. O Limbo foi regenerado com `--seed 0x192D00 --seed 0x1936D0`, compilado no diretório único configurado e executado a partir de `games/build/standalone/Limbo` para montar `data.pak`. O resumo final registrou `HLE=190`, `syscalls desconhecidas=0` e `alvos indiretos sem registro=0`. O processo continua ativo, mas ainda não abriu janela nem apresentou primeiro frame; essa investigação segue na Meta 281.
