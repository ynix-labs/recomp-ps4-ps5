# Meta 419 — Decodificar `OR R15, [RBP-0xA0]` em `0x29865`

## Objetivo

Implementar o opcode `0B /r` para a forma `OR r64, r/m64` com prefixo REX.W, corrigindo a perda de alinhamento observada em `0x29865`.

## Evidências

- Após a Meta 418, o runtime passou pelos dispatches vtable (`alvos indiretos sem registro=0`) e falhou em `0x29878` ao ler `0xFFFFFEF4`.
- Preflight a partir de `0x29861` identifica `4C 0B BD 60 FF FF FF C5` e aponta uma instrução desconhecida em `0x29865`.
- A sequência válida é `OR R15, qword ptr [RBP-0xA0]`; a decodificação atual trata bytes internos como `mov ebp, imm32`, corrompendo o ponteiro-base usado em `0x29878`.

## Critérios

- Adicionar teste unitário para `4C 0B BD 60 FF FF FF` e implementar a semântica de OR de 64 bits no Lifter/emissor.
- Confirmar que o preflight de `0x29861` atravessa `0x29865` sem instrução desconhecida.
- Compilar, passar CTest, regenerar e compilar Limbo, e executar o runtime para medir o próximo bloqueio e eventos gráficos.
- Atualizar docs e publicar no GitHub.

## Limite

Corrigir a instrução não comprova primeiro frame. É necessário observar submit, draw e flip reais.
