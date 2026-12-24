# Status — Meta 255

## Estado: Concluída (100%)

### PS4

- [x] Identificado `2Tb92quprl0#p#n` como `libkernel::scePthreadCondInit`.
- [x] Registrado o NID no perfil PS4, implementado o handler e adicionados testes de resolução e criação de condição.
- [x] PS4 regenerado e compilado. A execução passou pelo import e chegou ao aviso de vtable não registrada, seguido do novo acesso inválido `0xffffffffffffffd5`; esse bloqueio segue para a Meta 256.

### PS5

- [x] Confirmado que `Il2cppUserAssemblies.prx` declara `DT_INIT=0x10`, rotina que percorre tabelas de inicialização.
- [x] O linker agora registra `DT_INIT` antes do ponto de entrada do módulo e evita duplicação quando ambos os endereços coincidem.
- [x] PS5 regenerado e compilado. A execução ultrapassou o acesso anterior em `sub_2b9da30`; o novo bloqueio observado é `0xffffffffffffff8f` e segue para a Meta 256.

### Validação compartilhada

- [x] Build raiz concluído.
- [x] CTest: 6/6 aprovado após as mudanças.
- [x] Builds de jogo PS5 e PS4 regenerados e compilados em sequência, sem builds simultâneos.
- [x] Cobertura medida: PS4 44.412/6.291.135 bytes desconhecidos em 13.241 funções; PS5 171.922/9.649.200 em 20.480 funções.
