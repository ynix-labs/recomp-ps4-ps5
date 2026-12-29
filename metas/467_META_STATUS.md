# Status — Meta 467

## Estado: Concluída (100%)

- [x] Confirmar salto indireto `0x21E9D5 → 0x21E9E8` e bytes válidos `B9 02 00 00 00 E9 9F 01`.
- [x] Adicionar `0x21E9E8` ao manifesto cumulativo sem duplicar função.
- [x] Build canônica atualizada e concluída com código 0; CTest passou 6/6.
- [x] Executar o binário recém-compilado e confirmar zero alvos indiretos sem registro.
- [x] Atualizar documentação e criar a Meta 468 antes da publicação.

## Resultado medido

- O runtime ultrapassou `0x21E9D5`; `0x21E9E8` consta em `recompiled_main.cpp`.
- Novo bloqueio: importação `KXltnCwEJHQ#f#f` no slot `0x511960`. A cobertura identifica o NID como `sceGnmSetCsShader` (`libSceGnmDriver`), ainda sem resolução no projeto.
- Resumo do runtime: HLE=517, syscalls desconhecidas=0, alvos indiretos sem registro=0. Primeiro frame ainda não confirmado.
