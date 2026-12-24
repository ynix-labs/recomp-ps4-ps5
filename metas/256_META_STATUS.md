# Status — Meta 256

## Estado: Em andamento

### PS4

- [ ] Isolar a leitura em `0xffffffffffffffd5` que ocorre após `[WARN][Vtable] Alvo de vtable não registrado`.
- [ ] Corrigir e validar o alvo da vtable e a execução PS4.

### PS5

- [x] A leitura foi localizada em `sub_1793f70`, guest `0x1793f98`; o opcode anterior `A9` estava sem suporte e os bytes do imediato eram decodificados como instruções.
- [x] Implementado `TEST EAX/RAX, imm32` no lifter com testes para largura de 32 bits, largura de 64 bits e alinhamento da próxima instrução.
- [ ] Regenerar, compilar e executar PS5 para comprovar que a leitura inválida desapareceu.

### Linha de base

- Build PS5 após Meta 255: compilado; runtime carregou `PS5Util.prx` e `Il2CppUserAssemblies.prx`, depois parou em `0xffffffffffffff8f`.
- Build PS4 após Meta 255: compilado; runtime passou pelo import resolvido e parou em `0xffffffffffffffd5`.
- CTest após mudanças de código da Meta 255: 6/6 aprovado.
- CTest após a implementação do opcode `A9` e do diagnóstico do chamador de leitura inválida: 6/6 aprovado.
