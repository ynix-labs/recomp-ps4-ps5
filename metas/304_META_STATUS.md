# Status — Meta 304

## Estado: Concluída (100%)

## Checklist
- [x] Confirmar que o runtime passou de `0x7f0ce` após decodificar `ADD AL, imm8`.
- [x] Registrar a leitura inválida `0x56415741e58948b5` em `0x2fde3` e 12 destinos indiretos sem registro.
- [x] Capturar registradores no `call` indireto: `RDI=0x18c220`, `RDX=0x4f0480`, `RBX=0x23e0`; a leitura que falhava era `ctx.regs[1]+0x60`.
- [x] Confirmar por preflight os destinos decodificáveis `0x18ba50`, `0x18c3b0`, `0x18c220` e `0x18aee0` e adicioná-los como seeds.
- [x] Executar CTest 6/6 e compilar a build canônica do Limbo.
- [x] Executar o Limbo: passou da leitura fatal em `0x2fde3`; novo estado em `0x1bb133`.
- [x] Atualizar documentação e incluir a próxima meta antes de publicar.
