# Meta 406 — Registrar o destino indireto `0x1BB7BD` da chamada em `0x1BB63E`

## Objetivo

Registrar e validar o destino guest `0x1BB7BD` observado no salto indireto em `0x1BB63E`, para avançar a inicialização do Limbo.

## Evidências iniciais

- Após a Meta 405, o runtime passou pela chamada vtable em `0x1A8663`, destino `0x1A8BE0`.
- O novo diagnóstico é `Unresolved JmpReg at 0x1BB63E`, destino guest `0x1BB7BD`.
- O preflight do ELF em `0x1BB7BD` decodifica 25 instruções até `0x1BB805`.
- A execução ainda não registrou submit GNM nem flip.

## Critérios

- Confirmar que `0x1BB7BD` é código guest válido no ELF e no contexto do salto em `0x1BB63E`.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a única build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip.
- Atualizar documentação e publicar a meta e o resultado no GitHub.

## Limite

Registrar o destino não comprova primeiro frame; é necessário observar um flip real.
