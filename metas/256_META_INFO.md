# Meta 256 — Próximos bloqueios de runtime PS4 e PS5

- PS4: rastrear o aviso de vtable não registrada e a leitura fora do mapa em `0xffffffffffffffd5`; identificar o alvo esperado e corrigir o despacho ou estado que produz o ponteiro inválido.
- PS5: implementar `TEST EAX/RAX, imm32` (`A9`) em `sub_1793f70`, evitando que o imediato seja decodificado como instruções e corrompa o ponteiro usado na leitura `0xffffffffffffff8f`.
- Cobrir as causas em testes focados, manter CTest verde e regenerar/compilar/executar PS4 e PS5 um alvo por vez.
