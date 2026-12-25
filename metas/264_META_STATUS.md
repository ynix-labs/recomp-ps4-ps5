# Status — Meta 264

## Estado: Concluída (100%)

## Evidência inicial
- Após a Meta 263, a execução do Limbo avançou além da escrita esparsa em `0x3FFFFFF0`.
- O runtime agora encerra com `Unresolved import -2IRUCO--PM#n#l at 0x511018`.
- A cobertura do SELF é 98,9359% (557.597 de 563.594 instruções); os NIDs estão com 128/547 resolvidos. O NID foi identificado como `libkernel::sceKernelReadTsc`.
- O NID foi registrado no `NidResolver` e ligado a `sceKernelReadTsc`, que lê o contador TSC do host x86.
- O teste do handler confirmou contagens não nulas e não decrescentes; o teste do resolver confirmou módulo, símbolo e stub.
- `ctest --test-dir build --output-on-failure` passou 6/6; o SELF agora registra 129/547 NIDs resolvidos.
- O projeto C++ do Limbo foi regenerado e compilado. A execução avançou além de `0x511018` e parou no import `sqWytnhYdEg#o#n` em `0x510BE8`, alvo da Meta 265.

## Checklist
- [x] Registrar o NID e handler `sceKernelReadTsc` no runtime.
- [x] Adicionar teste direcionado.
- [x] Compilar e passar `ctest --test-dir build --output-on-failure`.
- [x] Regenerar e compilar o Limbo; confirmar avanço ao próximo gargalo.
