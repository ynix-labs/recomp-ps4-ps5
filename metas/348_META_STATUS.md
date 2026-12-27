# Status — Meta 348

## Estado: Em andamento

## Checklist
- [x] Confirmar que `sub_31880` lê zero do global guest `0x516e28` antes da chamada virtual.
- [x] Confirmar que a leitura em `0x0` fornece os bytes `"/libexec"`, causando alvo inválido no slot de vtable `+0x60`.
- [ ] Localizar o caminho de inicialização que deveria escrever em `0x516e28` e demonstrar por que ele não ocorre.
- [ ] Corrigir a causa mínima e adicionar teste direcionado quando aplicável.
- [x] Rodar build, CTest e cobertura; registrar que a execução ainda não chega à janela.
- [ ] Reexecutar Limbo após a correção, atualizar documentação e publicar no GitHub.

## Medições

- Build raiz: concluída.
- Build canônica `games/build/standalone/Limbo/build/Limbo.exe`: concluída.
- CTest: 6/6 aprovado.
- Cobertura do SELF: 609.291/611.745 instruções (99,5989%); NIDs resolvidos: 148/547.
- Runtime: falha em `guest_pc=0x318c5`; nenhum primeiro frame.
- Aviso paralelo: shaderBinarySize 624 versus Program size 8720.
