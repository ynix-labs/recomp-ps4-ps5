# Status — Meta 414

## Estado: Concluída (100%)

- [x] Confirmar o erro `Unresolved call` como consequência da instrução desconhecida em `0x23D795`.
- [x] Confirmar os bytes `D0 E8` no preflight do ELF real.
- [x] Implementar e testar decode/emissão de `SHR AL, 1`.
- [x] Compilar o recompilador, passar CTest, regenerar e compilar Limbo.
- [x] Executar Limbo e medir o próximo bloqueio ou eventos gráficos.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Runtime: `Unresolved call 0xFFFFFFFF8442E75E`; caminho gerado em `0x23D795` mostra opcode desconhecido `D0` seguido do byte `E8` interpretado incorretamente.
- Preflight de `0x23D790`: 2 instruções desconhecidas, primeira em `0x23D795`, bytes `D0 E8 C3 0F 1F 84 00 00`.
- Após a correção: preflight decodifica 4 instruções até `0x23D797`; build canônica terminou com código 0 e CTest passou 6/6. O runtime ultrapassou a chamada inválida e avançou até `Unresolved CallMemDisp` em `0x3DAF2`, destino `0x3DF90`.
- Ainda sem submit GNM, flip ou primeiro frame.
