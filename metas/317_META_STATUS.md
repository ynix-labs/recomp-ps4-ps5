# Status — Meta 317

## Estado: Concluída (100%)

## Checklist
- [x] Inspecionar os bytes relocados e a gravação que sobrescreveu a vtable `0x4f00a0`.
- [x] Capturar registradores e cadeia de chamadas do `sceKernelRead` que corrompia a vtable.
- [x] Fazer `CALL` indireto sem destino registrado lançar exceção e adicionar regressões para `CallReg`/`CallMemDisp`.
- [x] Rodar CTest, build única do Limbo e execução.
- [x] Atualizar cobertura/documentação e publicar no GitHub.

## Evidência da execução
- A Meta 316 fez o Limbo chegar a `0x73077`, com `this=0x4f2920`, vtable `0x4f00a0` e destino `0x511d4c07da562774`. As relocações iniciais do slot `0x4f0100` estavam corretas (`0x2c6c0`).
- GDB observou a mudança do slot durante `sceKernelRead`: fd `101`, destino `0x2470`, tamanho `0x4f0480`. A pilha era `sceKernelRead <- sub_38ba30 <- sub_197c00 <- sub_2fb80`. A escrita de cerca de 5 MB a partir de `0x2470` cobria e corrompia as vtables da imagem.
- O PC guest antes de `sub_197c00` era `0x2fde3`; o chamador em `sub_2fb80` usava o campo de tamanho após uma `CALL [vtable+32]` em `0x2fdb8` cujo destino `0x2fb60` estava sem registro. Essa chamada deixava RAX antigo (`0x4f0480`), que virava o tamanho do read.
- Correção: `CallReg` e `CallMemDisp` não resolvidos agora registram e lançam exceção, evitando continuar com RAX antigo. Testes cobrem os dois casos; CTest passou 6/6 em 45,94 s. A build canônica de Limbo passou.
- Na execução posterior, o primeiro bloqueio explícito é `Unresolved CallMemDisp at 0x2DEA77`, destino `0x386c00`; o resumo reportou um alvo sem registro. Isso ocorre antes da escrita destrutiva. Sem primeiro frame.
