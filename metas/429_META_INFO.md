# Meta 429 — Registrar o destino vtable `0x39D20` da chamada em `0x1B0EC`

## Objetivo

Registrar o destino vtable observado no runtime do Limbo e medir o avanço da inicialização.

## Evidências

- A Meta 428 registrou o alvo `0x2164EC`; a build regenerada não repetiu o `JmpReg` em `0x2164C7`.
- O runtime parou em `Unresolved CallMemDisp at 0x1B0EC`, com `this=0x2804670`, vtable `0x4F0B40` e destino `0x39D20`.
- Preflight do ELF real decodifica 107 instruções desde `0x39D20`, alcançando `0x39D8A`.

## Critérios

- Registrar `0x39D20` no manifesto cumulativo e atualizar o teste de encaminhamento.
- Validar o destino por preflight e teste direcionado.
- Regenerar/compilar a build canônica, executar Limbo e registrar o próximo bloqueio ou evidência gráfica.
- Atualizar docs e publicar a meta no GitHub.

## Limite

O preflight não garante que o caminho execute integralmente nem comprova primeiro frame.
