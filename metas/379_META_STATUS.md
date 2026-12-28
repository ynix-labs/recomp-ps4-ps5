# Status — Meta 379

## Estado: Em andamento

- [x] Confirmar que a Meta 378 permite passar por `guest_pc=0x318c5`.
- [x] Capturar por GDB o acesso a `sub_47210` com `0x516e28=0x2802520` e `0x515260=0`.
- [x] Amostrar a pilha ativa em `sub_2afe0` dentro do caminho `sub_47210`.
- [ ] Determinar o papel e o ciclo de vida do estado em `0x515260`.
- [ ] Corrigir e testar a inicialização; validar CTest, cobertura, build canônica e runtime.
- [ ] Atualizar a documentação, publicar no GitHub e registrar se houve primeiro frame.

## Medições iniciais

- CTest raiz: 6/6 aprovados.
- Cobertura do SELF: 609.272/611.704 instruções (99,6024%), 10.662 funções e 149/547 imports resolvidos.
- Build canônica Limbo: código 0.
- Runtime: permanece ativo até o limite de 20 segundos (código 124), sem erro registrado e sem frame confirmado.
- GDB: `sub_47210` é chamado por `sub_31880`; `0x515260` está nulo. A pilha amostrada chega a `sub_2afe0`.
