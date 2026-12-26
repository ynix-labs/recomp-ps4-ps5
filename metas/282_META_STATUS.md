# Status — Meta 282

## Estado: Concluída (100%)

## Checklist
- [x] Reproduzir a falha das flags em `0x19965C` antes do `JE` em `0x199660`.
- [x] Implementar flags de ADD imediato para destinos de 64 e 32 bits.
- [x] Adicionar teste direcionado com os bytes `48 83 C1 20`.
- [x] CTest passou 6/6 após a mudança.
- [x] Regenerar 10.670 funções e compilar `games/build/standalone/Limbo/build/Limbo.exe` (58.973.559 bytes).
- [x] Executar pela pasta com `data.pak`: o runtime inicia e permanece ativo, sem janela/primeiro frame.
- [x] Registrar resumo: HLE=190, syscalls desconhecidas=0, alvos indiretos sem registro=0; nenhum problema registrado; pausa por ENTER após Ctrl+C.
- [x] A captura GDB mostrou a busca em `sub_2ed090` dentro do bootstrap. O próximo bloqueio observado é a identificação do nó sentinela em `+0x19`, Meta 283.
- [x] Atualizar documentação e abrir a Meta 283.
