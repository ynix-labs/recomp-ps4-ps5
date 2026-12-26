# Status — Meta 298

## Estado: Em andamento

## Checklist
- [x] Identificar `gfP0im5Z3g0` como `ldiv`.
- [x] Adicionar o mapeamento do NID e o handler com retorno `RAX`/`RDX`.
- [x] Adicionar teste direcionado para -17 dividido por 5.
- [x] Executar CTest: 6/6 suítes aprovadas.
- [x] Regenerar e executar o Limbo; `ldiv` foi resolvido e o runtime avançou até leitura inválida em `guest_pc=0x3bfc0` (`0xffffffffddddde25`).
- [x] Atualizar documentação e abrir a Meta 299.
