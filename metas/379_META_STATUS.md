# Status — Meta 379

## Estado: Concluída (100%)

- [x] Confirmar que a Meta 378 permite passar por `guest_pc=0x318c5`.
- [x] Capturar por GDB o acesso a `sub_47210` com `0x516e28=0x2802520` e `0x515260=0`.
- [x] Amostrar a pilha ativa em `sub_2afe0` dentro do caminho `sub_47210`.
- [x] Identificar `sub_2f970` → `sub_2aea0` como criador do objeto guardado em `0x515260`.
- [x] Localizar a chamada tardia em `0x1b0e1`, depois da reentrada iniciada em `0x28a0b`.
- [x] Mover a chamada para depois da publicação de `0x516e28` e antes da reentrada, sem duplicar a construção.
- [x] Adicionar teste da ordem de emissão e passar CTest, geração e build canônica.
- [x] Executar o Limbo e avançar até o próximo bloqueio reproduzível.
- [x] Atualizar a documentação e publicar a meta no GitHub.

## Medições iniciais

- CTest raiz: 6/6 aprovados.
- Cobertura do SELF: 609.272/611.704 instruções (99,6024%), 10.662 funções e 149/547 imports resolvidos.
- Build canônica Limbo: código 0.
- Runtime: permanece ativo até o limite de 20 segundos (código 124), sem erro registrado e sem frame confirmado.
- GDB: `sub_47210` é chamado por `sub_31880`; `0x515260` está nulo. A pilha amostrada chega a `sub_2afe0`.
- Análise estática do ELF: `sub_2aea0` grava `0x515260`; `sub_2f970` chama `sub_2aea0`. A chamada existente de `sub_2f970` está depois de `sub_289d0`, portanto a construção precisa ser antecipada.
- A geração confirmou a ordem `publica 0x516e28 → sub_2f970 → sub_46d60` em `sub_289d0`; a chamada tardia em `0x1b0e1` foi omitida.
- Build canônica concluída: `games/build/standalone/Limbo/build/Limbo.exe` (447.702.284 bytes).
- Runtime avançou pelo estado nulo e parou em `guest_pc=0x2AF7C`: alvo virtual `0x2F8F0` não registrado. O resumo reportou 510 chamadas HLE e um alvo indireto pendente.
- Primeiro frame: não confirmado.
