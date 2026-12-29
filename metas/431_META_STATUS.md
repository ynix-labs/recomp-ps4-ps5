# Status — Meta 431

## Estado: Concluída (100%)

- [x] Identificar `bQVd5YzCal0#f#f` como `libSceGnmDriver::sceGnmSetPsShader`.
- [x] Registrar o NID no perfil PS4.
- [x] Implementar/testar o handler HLE para os argumentos observados.
- [x] Passar CTest, regenerar/compilar a build canônica e executar Limbo.
- [x] Atualizar docs e publicar o resultado no GitHub.

## Medição inicial

- A Meta 430 compilou e o runtime passou pelo destino `0x1BBEA0`.
- A execução termina no import em `0x511938`; ainda sem submit GNM, flip ou primeiro frame.

## Validação final

- `tools/list_imports.py` agora reporta `bQVd5YzCal0#f#f` como mapeado para `sceGnmSetPsShader` no perfil PS4.
- O handler aceita como no-op explícito a chamada observada com command buffer não nulo, 40 dwords e `psregs=0`; payloads não nulos retornam erro e ficam registrados como não suportados.
- Testes de resolver/HLE e CTest passaram 6/6.
- A build canônica foi regenerada e compilada. O runtime executou o handler e avançou para o próximo import em `0x511930`, NID `QhnyReteJ1M#f#f`.
- Ainda não há submit GNM, flip ou primeiro frame.
