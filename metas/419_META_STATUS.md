# Status — Meta 419

## Estado: Em andamento

- [x] Capturar a falha de memória em `0x29878` no runtime.
- [x] Confirmar o endereço inválido `0xFFFFFEF4` e a base corrompida em `RBP`.
- [x] Identificar no preflight a instrução desconhecida `4C 0B BD 60 FF FF FF` em `0x29865`.
- [ ] Adicionar teste e implementar `OR r64, r/m64` (`0B /r`, REX.W).
- [ ] Confirmar que o preflight passa pela instrução sem unknown.
- [ ] Compilar, passar CTest, regenerar e compilar Limbo, e executar para medir o próximo bloqueio.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- Build da Meta 418 terminou com código 0; CTest passou 6/6.
- Runtime: `Virtual address exceeds mapped memory size` em `0x29878`, leitura de 4 bytes no endereço `0xFFFFFEF4`; `alvos indiretos sem registro=0`.
- Preflight em `0x29861`: 1 instrução desconhecida em `0x29865`, bytes `4C 0B BD 60 FF FF FF C5`.
- VideoOut registrou três buffers; ainda sem submit GNM, flip ou primeiro frame.
