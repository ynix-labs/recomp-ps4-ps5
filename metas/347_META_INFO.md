# Meta 347 — Registrar o alvo vtable `0x2f4340`

## Objetivo
Investigar e registrar o alvo vtable `0x2f4340` chamado em `0x6a72c`, avançando o runtime do Limbo.

## Evidência inicial
- A Meta 346 adicionou `0x3ea90`; a função está presente na saída recompilada.
- Na execução mais recente, o runtime parou em `Unresolved CallMemDisp at 0x6A72C`, com `this=0x4F40`, vtable `0x4F34C0` e destino guest `0x2F4340`.
- HLE=509 e syscalls desconhecidas=0. Há vários caminhos concorrentes no runtime; a ordem entre despachos ainda não foi estabelecida.
- Depois da seed `0x2f4340`, o erro de chamada indireta deixou de aparecer e a execução revelou uma leitura inválida em `guest_pc=0x318c5`.
- A leitura calculada é `0xffffffffddddde3d`; em `sub_31880`, o código tenta acessar o slot `+0x60` do ponteiro guest carregado. A origem do ponteiro `0xffffffffdddddddd` ainda precisa ser localizada.

## Escopo
Adicionar `0x2f4340` ao manifesto cumulativo, regenerar e compilar a build canônica única do Limbo, executar e registrar o próximo estado.

## Critérios de conclusão
- `0x2f4340` está presente na saída recompilada e a execução avança ou revela o próximo bloqueio observável.
- Build única concluída, CTest 6/6 e cobertura do ELF medidas.
- Atualizar documentação e publicar no GitHub sem alegar primeiro frame sem observação direta.
