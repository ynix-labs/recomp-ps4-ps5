# Meta 432 — Resolver `sceGnmDrawInitDefaultHardwareState175` no startup

## Objetivo

Resolver o import GNM sem mapeamento que agora interrompe o startup do Limbo, usando o NID observado no ELF e o contrato da variante PS4.

## Evidências

- A Meta 431 mapeou `sceGnmSetPsShader`; o runtime passou por `0x511938` e chegou ao próximo import não resolvido em `0x511930`.
- O NID é `QhnyReteJ1M#f#f`; a base local de imports ainda o reporta como missing.
- A declaração pública do OpenOrbis lista `sceGnmDrawInitDefaultHardwareState175` sem parâmetros na família `libSceGnmDriver`.

## Critérios

- Registrar o NID exato no perfil PS4.
- Implementar handler HLE explícito e testar seu retorno/registro.
- Passar CTest, regenerar e compilar a build canônica, executar Limbo e anotar o próximo bloqueio.
- Atualizar a documentação e publicar no GitHub.
