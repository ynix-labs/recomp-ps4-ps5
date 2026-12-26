# Status — Meta 317

## Estado: Em andamento

## Checklist
- [ ] Inspecionar bytes e relocação da vtable `0x4f00a0` e objeto `0x4f2920`.
- [ ] Capturar estado de registradores/objeto no salto `0x73077`.
- [ ] Corrigir causa raiz e adicionar teste de regressão.
- [ ] Rodar CTest, build única do Limbo e execução.
- [ ] Atualizar cobertura/documentação e publicar no GitHub.

## Evidência da execução
Meta aberta após execução da Meta 316. O destino vtable observado em `0x73077` é `0x511d4c07da562774`; investigação pendente.
