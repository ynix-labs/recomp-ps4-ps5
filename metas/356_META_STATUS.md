# Status — Meta 356

## Estado: Concluída (100%)

## Checklist

- [x] Identificar `vNe1w4diLCs` como `__tls_get_addr`.
- [x] Capturar o slot guest `0x6286B0` no resumo do runtime.
- [x] Capturar o índice TLS recebido: `{module=0, offset=496}`.
- [x] Registrar `vNe1w4diLCs` no perfil PS4 e implementar o caso de módulo principal via `fs_base + offset`.
- [x] Adicionar teste do cálculo e rejeitar explicitamente módulos secundários não mapeados.
- [x] Build do recompilador e CTest: 6/6.
- [x] Regenerar e compilar Limbo: código 0; execução ultrapassou o import TLS.
- [x] Registrar a próxima falha de decodificação em `0x5C8416` na Meta 357.

## Medição inicial

- Índice TLS observado no argumento de `__tls_get_addr`: módulo 0, offset 496.
- Build canônica: código 0; CTest: 6/6.
- Runtime: o import foi resolvido e a execução avançou; parou em `guest_pc=0x5c8418` ao ler endereço inválido após bytes não decodificados em `0x5c8416` e `0x5c8417`.
- Preflight de `libc.prx`, offset `0x54416` (guest `0x5c8416`): bytes `0f ae 87 20 01 00 00`; indica `FXSAVE [RDI+0x120]`.
- Ainda sem primeiro frame.
