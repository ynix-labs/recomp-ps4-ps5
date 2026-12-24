# Meta 256 — Próximos bloqueios de runtime PS4 e PS5

- PS4: rastrear o aviso de vtable não registrada e a leitura fora do mapa em `0xffffffffffffffd5`; identificar o alvo esperado e corrigir o despacho ou estado que produz o ponteiro inválido.
- PS5: rastrear a leitura fora do mapa em `0xffffffffffffff8f` depois da execução de `DT_INIT`; localizar a função e corrigir a origem do endereço de pilha inválido.
- Cobrir as causas em testes focados, manter CTest verde e regenerar/compilar/executar PS4 e PS5 um alvo por vez.
