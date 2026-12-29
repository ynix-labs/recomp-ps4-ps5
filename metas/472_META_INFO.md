# Meta 472 — Recompilar o alvo de vtable `0x1B7DA0`

## Objetivo

Determinar a fronteira e o fluxo de controle do alvo `0x1B7DA0` e registrá-lo na build canônica do Limbo para resolver o salto indireto em `0x1A6A61`.

## Medição

- A Meta 471 corrigiu o contador inicial inválido da semáforo e o runtime passou por `0x195A54`.
- A sessão atual termina em `Unresolved JmpMemDisp at 0x1A6A61`.
- A vtable `0x502AC0`, slot `+0x20`, aponta para `0x1B7DA0`; o endereço não está registrado no `SyncManager`.
- `ps4recomp --preflight work/limbo/eboot.bin 0x1B7DA0` decodifica 37 instruções até `0x1B7DFD`.

## Critérios

- Confirmar no ELF se `0x1B7DA0` é entry point válido e entender por que não foi descoberto.
- Incluir o alvo no grafo/manifesto de seeds ou corrigir a descoberta de funções conforme a evidência.
- Rodar build canônica, CTest e runtime do Limbo; registrar o próximo gargalo e se houve janela/submit/flip.
- Atualizar docs e publicar antes da próxima meta.

## Resultado

- A seed `0x1B7DA0` foi adicionada a `tools/seeds/limbo.txt`; o preflight confirmou decodificação até `0x1B7DFD`.
- A build canônica foi regenerada e compilada (`limbo: 0`). O runtime não reporta mais alvo indireto pendente e avançou até o import `xbxNatawohc#f#f` em `0x5119B8`.
- `xbxNatawohc` corresponde a `sceGnmSubmitAndFlipCommandBuffers`; Meta 473 cobre o handler.
