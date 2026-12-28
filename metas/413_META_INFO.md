# Meta 413 — Registrar o destino indireto `0x2140B7` do salto em `0x213B2A`

## Objetivo

Registrar e validar o destino guest `0x2140B7` observado no `JmpReg` em `0x213B2A`, liberando o caminho dinâmico seguinte do Limbo.

## Evidências

- A Meta 412 adicionou a seed `0x3D8B0`; após build e CTest 6/6, o runtime avançou além da chamada vtable em `0x6D5C6`.
- O novo diagnóstico é `Unresolved JmpReg at 0x213B2A`, destino guest `0x2140B7`; HLE=514 e syscalls desconhecidas=0.
- O preflight do ELF em `0x2140B7` encontra 33 instruções desconhecidas e alcança `0x214768`.
- Ainda não houve submit GNM ou flip.

## Critérios

- Confirmar o destino `0x2140B7` no ELF e no salto observado em `0x213B2A`.
- Adicionar o destino ao manifesto cumulativo e ao teste de encaminhamento de seeds.
- Regenerar e compilar a build canônica do Limbo, passar CTest e executar o runtime.
- Registrar o próximo bloqueio ou evidência real de submit/flip, atualizar docs e publicar no GitHub.

## Limite

O destino registrado não comprova primeiro frame. É necessário observar submit, draw e flip reais.
