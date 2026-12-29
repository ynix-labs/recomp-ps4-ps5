# Status — Meta 468

## Estado: Concluída (100%)

- [x] Confirmar o NID ausente `KXltnCwEJHQ#f#f` no slot `0x511960`.
- [x] Confirmar nome `sceGnmSetCsShader` e argumentos recebidos.
- [x] Registrar a função no resolver Orbis PS4 e adicionar handler com diagnóstico.
- [x] Testar resolução, handler e as seis suítes CTest (6/6).
- [x] Regerar e compilar a build canônica com código 0; runtime chamou o handler.
- [x] Atualizar documentação e criar a Meta 469 antes da publicação.

## Resultado medido

- Runtime registrou `sceGnmSetCsShader` em `guest_pc=0x229A50`; alvos indiretos sem registro=0.
- Novo crash: leitura inválida em `guest_pc=0x21CA80`. O preflight indica cinco bytes não decodificados a partir de `0x21CA79`: `49 85 8C 34 C8 03 00 00`.
- A função gerada `sub_21CA68` decodifica bytes depois de `0x21CA79` como instruções independentes, causando o acesso inválido. Primeiro frame ainda não confirmado.
