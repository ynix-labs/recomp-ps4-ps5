# Status — Meta 312

## Estado: Concluída (100%)

## Checklist
- [x] Reproduzir o destino indireto `0x1936d0` ausente em `source=0x192d26`.
- [x] Confirmar que `sub_1936d0` está ausente da geração atual e foi seed usado na Meta 280.
- [x] Regenerar e compilar a build única com seeds `0x192d00` e `0x1936d0`.
- [x] Executar Limbo, identificar o efeito dos destinos `0` e `1` e registrar o próximo bloqueio.
- [x] Rodar CTest e cobertura, atualizar documentação e publicar no GitHub.

## Evidência da execução
- A execução de 15 s da Meta 311 reportou `source=0x192d26`, `vtable=0x500e00` e destinos `0x1936d0`, `0x0`, `0x1` sem registro; nenhum primeiro frame foi confirmado.
- Consulta do código gerado confirmou `sub_1936d0` ausente. A Meta 280 documenta seeds `0x192d00` e `0x1936d0` para o mesmo bootstrap.
- `python tools/ynix_query.py build limbo --generate --seed 0x192d00 --seed 0x1936d0 --jobs 2` terminou com código 0 e registrou 10.695 funções geradas.
- `function limbo 0x1936d0` encontrou a função; depois da execução, os avisos `0x1936d0`, `0` e `1` desapareceram.
- `run limbo --seconds 15` encerrou quase imediatamente com leitura inválida `0xb060c367` em `guest_pc=0x2486c1`, 500 HLEs, zero syscalls desconhecidas e 12 destinos indiretos sem registro.
- CTest passou 6/6 em 45,51 s. Cobertura base: 10.662 funções, 611.745 instruções, 2.454 desconhecidas, 142 NIDs mapeados e 3 placeholders (145/547 resolvidos; 99,5989%).
