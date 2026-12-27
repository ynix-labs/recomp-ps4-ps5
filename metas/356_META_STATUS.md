# Status — Meta 356

## Estado: Em andamento

## Checklist

- [x] Identificar `vNe1w4diLCs` como `__tls_get_addr`.
- [x] Capturar o slot guest `0x6286B0` no resumo do runtime.
- [ ] Inspecionar o índice TLS e o estado de `fs_base` na chamada.
- [ ] Adicionar resolução do NID e handler HLE com teste direcionado.
- [ ] Rodar CTest, gerar/compilar e executar Limbo.
- [ ] Atualizar documentação e publicar a meta validada no GitHub.

## Medição inicial

- Build canônica: código 0; CTest 6/6.
- Runtime: código 1; `HLE=0`, zero syscalls desconhecidas, zero alvos indiretos sem registro.
- Bloqueio: import `vNe1w4diLCs#A#B` (`__tls_get_addr`) no slot `0x6286B0`.
- Ainda sem primeiro frame.
