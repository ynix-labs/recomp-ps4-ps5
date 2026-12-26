# Meta 319 — Resolver a chamada vtable em `0x2fdb8`

## Objetivo
Registrar o método virtual `0x2fb60`, destino da chamada em `0x2fdb8`, e identificar o próximo bloqueio de runtime do Limbo sem deixar chamadas ou saltos não resolvidos continuarem silenciosamente.

## Evidência inicial
- A Meta 318 registrou `0x386c00` e `0x386cc0`; a execução passou do bloqueio em `0x2dea77`.
- O runtime foi medido parando em `Unresolved CallMemDisp at 0x2FDB8`, com `this=0x23e0`, vtable `0x4f0480` e alvo `0x2fb60`.
- Os bytes de `0x2fb60` são `mov rdi,[rdi+0x38]; mov rax,[rdi]; jmp [rax+0x20]`. A chamada termina em despacho virtual indireto; o preflight isolado marca `0x2fb67` incompleto por não ter contexto dinâmico.
- Após adicionar `0x2fb60` ao manifesto e regenerar, o runtime não parou no salto de `0x2fb67`; avançou e parou em `Unresolved CallMemDisp at 0x2D0C7`, alvo `0x30720`.

## Escopo
Adicionar `0x2fb60` às seeds para emitir o wrapper, executar novamente e capturar o alvo efetivo do salto virtual. Resolver somente a causa comprovada, mantendo o diagnóstico explícito para destinos ainda sem registro.

## Critérios de conclusão
- O despacho em `0x2fb60` é emitido com diagnóstico explícito e a execução avança até o próximo alvo `0x30720`.
- CTest, build única do Limbo e execução são medidos.
- Cobertura e documentação são atualizadas e publicadas; não alegar primeiro frame antes de observá-lo.
