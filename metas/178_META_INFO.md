# Meta 178 — Destrutor guest de `std::ios_base::failure`

## Objetivo
Implementar a destruição guest de `std::ios_base::failure` para os NIDs D1/D2 de PPSA21703, seguindo o código do `sce_module/libc.prx` incluído no pacote.

## Evidência do módulo do jogo
- `libc.prx` é ELF64 (1.911.850 bytes); `N2f485TmJms#D#A` e `fjG5plxblj8#D#A` exportam D1/D2 no endereço `0xb42a0`.
- O corpo D1/D2 chama `system_errorD2`; este encaminha para `runtime_errorD2`.
- `runtime_errorD2` usa `data +0x10`, `size +0x20`, `capacity +0x28`; libera o buffer heap quando não está em SSO e normaliza o string para vazio. A classe base `exception` tem destrutor vazio neste módulo.

## Escopo
1. Mapear os NIDs D1/D2 para a HLE de destruição.
2. Liberar apenas buffer que o HeapAllocator guest reconhece; registrar erro explícito quando o buffer pertence a outro alocador.
3. Testar SSO, string heap normal e alocação grande com ponteiro-base no cabeçalho.
4. Validar `ctest`, medir PPSA21703 e compilar o projeto nativo gerado.
