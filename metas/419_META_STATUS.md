# Status — Meta 419

## Estado: Concluída (100%)

- [x] Capturar a falha de memória em `0x29878` no runtime.
- [x] Confirmar o endereço inválido `0xFFFFFEF4` e a base corrompida em `RBP`.
- [x] Identificar no preflight a instrução desconhecida `4C 0B BD 60 FF FF FF` em `0x29865`.
- [x] Adicionar teste e implementar `OR r64, r/m64` (`0B /r`, REX.W).
- [x] Confirmar que o preflight passa pela instrução sem unknown.
- [x] Compilar, passar CTest (6/6), regenerar e compilar Limbo (código 0), e executar para medir o próximo bloqueio.
- [x] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 418 terminou com código 0; CTest passou 6/6.
- Runtime: `Virtual address exceeds mapped memory size` em `0x29878`, leitura de 4 bytes no endereço `0xFFFFFEF4`; `alvos indiretos sem registro=0`.
- Preflight em `0x29861`: 1 instrução desconhecida em `0x29865`, bytes `4C 0B BD 60 FF FF FF C5`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.

## Validação final

- Implementados e testados os modos registrador/memória e registrador/registrador de `OR r64, r/m64`, incluindo REX.R/REX.W e endereçamento RIP-relative.
- O preflight deixou de marcar `0x29865` como desconhecido.
- Build do recompilador e build canônica do Limbo terminaram com código 0; CTest passou 6/6.
- Runtime ultrapassou a leitura inválida em `0x29878` e parou em chamada vtable `0x29987`, destino `0x3D1A0`, `this=0x280E4A0`, vtable `0x4F0F10`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
