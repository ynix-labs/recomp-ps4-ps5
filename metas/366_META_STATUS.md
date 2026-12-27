# Status — Meta 366

## Estado: Concluída (100%)

## Checklist

- [x] Identificar `libkernel` e o símbolo `sceKernelGetModuleInfoFromAddr` para `f7KBOafysXo`.
- [x] Confirmar a assinatura (endereço, flags, `OrbisKernelModuleInfoEx*`) e o layout da estrutura.
- [x] Implementar o NID resolver e HLE para os segmentos ELF do módulo principal.
- [x] Adicionar teste de layout/segmentos/erros e teste do NID; CTest passou 6/6.
- [x] Regenerar/compilar a build canônica do Limbo (código 0) e executar o runtime.
- [x] Registrar o novo import e abrir a Meta 367 antes de publicar.

## Medição inicial

- Meta 365: CTest 6/6; build canônica terminou com código 0.
- Runtime passou `Unresolved JmpReg` em `0x5C8E2B`, destino `0x5C8E68`.
- Novo bloqueio: `Unresolved import f7KBOafysXo#A#B` no slot `0x628790`.
- Args observados: endereço guest `0x5C7F9A`, flags `1`, ponteiro de saída `0x263FF98`.
- O HLE preenche `OrbisKernelModuleInfoEx` a partir dos segmentos ELF registrados com a flag `0x10`; os casos válidos e erros de flags, ponteiro e endereço têm teste.
- Runtime passou pelo import e parou em `crb5j7mkk1c#A#B` (`0x628808`), próximo bloqueio descrito na Meta 367.
- Ainda sem primeiro frame.
