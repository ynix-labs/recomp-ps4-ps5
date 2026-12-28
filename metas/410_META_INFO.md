# Meta 410 — Registrar o destino vtable `0x18AEF0` da chamada em `0x196A82`

## Objetivo

Registrar e validar o destino guest `0x18AEF0` observado na chamada vtable em `0x196A82`, após o primeiro uso de `sceSystemServiceParamGetInt`.

## Evidências iniciais

- Após a Meta 409, o runtime passou pela chamada vtable em `0x46DF8`, destino `0x48CC0`.
- O novo diagnóstico é `Unresolved CallMemDisp at 0x196A82`, com `this=0x165D010`, vtable base `0x500660`, deslocamento da slot `0x10` (endereço `0x500670`) e destino guest `0x18AEF0`.
- `sceSystemServiceParamGetInt` foi chamado pela primeira vez; HLE=511 e syscalls desconhecidas=0.
- O preflight do ELF em `0x18AEF0` decodifica 40 instruções até `0x18AF35`.
- Ainda não houve submit GNM nem flip.

## Critérios

- Confirmar o destino `0x18AEF0` e a leitura da slot `0x500670` no despacho vtable.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
