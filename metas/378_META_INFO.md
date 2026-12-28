# Meta 378 — Corrigir a reentrada antes de publicar `0x516e28`

## Objetivo

Corrigir a leitura inválida em `guest_pc=0x318c5` causada pela consulta ao global guest `0x516e28` durante a reentrada do construtor, antes de `sub_289d0` publicar o objeto.

## Evidência

- A Meta 377 confirmou o binding HLE de `malloc` e a execução ultrapassou a recursão de mutex, chegando às chamadas `sceVideoOutOpen` e `sceVideoOutAddFlipEvent`.
- A execução canônica atual falha em `guest_pc=0x318c5`, lendo o endereço inválido `0x6365786562696c8f`; o aviso independente de shader continua apontando 624 bytes contra 8720.
- O código de `sub_289d0` chama `sub_46d60` em `0x28a0b` e só grava o ponteiro do objeto em `0x516e28` em `0x28a17`, depois do retorno.
- O construtor `sub_46d60` faz despacho virtual antes de retornar. O caminho reentra em `sub_31880`, que lê `0x516e28` e chama através do ponteiro ainda não publicado.
- Experimentos antigos de publicação antecipada foram removidos; não demonstraram primeiro frame e também expuseram estado nulo em `0x515260`.

## Critérios

- Confirmar a cadeia de inicialização e a semântica do objeto que `sub_31880` precisa consultar.
- Corrigir a publicação/reentrada na menor camada apropriada, com teste direcionado quando aplicável.
- Passar CTest, compilar uma vez a build canônica do Limbo, executar o binário e registrar o próximo bloqueio ou primeiro frame.
- Atualizar documentação e publicar a meta validada no GitHub; não alegar frame sem evidência direta.
