# Status — Meta 425

## Estado: Em andamento

- [x] Identificar `VPUNPCKHDQ` (`C5 C1 6A C6`) em `0x37A24C` como o próximo opcode não tratado do alvo `0x37A1F0`.
- [x] Confirmar que o lifter já tem implementação equivalente para `VPUNPCKLDQ`, mas não para a forma high.
- [x] Implementar decode e emissão de `VPUNPCKHDQ` nas formas register e memória.
- [x] Adicionar testes unitários das formas register e memória e validar semântica VEX.128.
- [x] Passar CTest (6/6).
- [ ] Regenerar e compilar a build canônica do Limbo; o executável está aberto.
- [ ] Executar o Limbo regenerado e registrar próximo bloqueio ou progresso gráfico.
- [x] Atualizar a documentação e publicar o estado atual no GitHub.

## Medição inicial

- O executável antigo repetiu `Unresolved CallMemDisp` em `0x2166FB → 0x37A1F0`.
- O código gerado para `0x37A1F0` chega a `0x37A24C`, onde marca `db`/opcode não tratado.
- A primeira tentativa de `ctest` foi encerrada enquanto o E2E compilava o runtime temporário; a rodada completa seguinte passou 6/6.

## Implementação e validação do recompilador

- `VexUnpackHighDword` decodifica `VEX.128.66.0F 6A /r` e o emissor intercala os dwords altos dos operandos XMM, zerando `ymm_hi` conforme VEX.128.
- `cmake --build build -j3` terminou com sucesso; `recomp_tests` passou.
- CTest completo passou 6/6 em 188,00 s; a suíte E2E levou 160,91 s.
- `build/ps4recomp.exe --preflight work/limbo/eboot.bin 37a1f0` reportou 32 instruções decodificadas até `0x37A284`; o ponto não tratado em `0x37A24C` foi superado.
- O build do executável e o runtime regenerado ainda precisam ser medidos; a instância anterior `Limbo.exe` continua aberta e bloqueia o link canônico.
