# Status — Meta 217

## Estado: Concluída (100%)

- [x] Encaminhar exit para o encerramento guest.
- [x] Executar callbacks registrados e preservar o código de saída.
- [x] Testar a sequência e executar ctest, 6/6 suítes.
- [x] Compilar e executar PS4, medir cobertura dos dois ELF.

## Resultados
O PS4 encerra com código 0, sem syscall 0. Ainda há chamadas indiretas e um
callback não registrado. O jogo não iniciou. O PS5 não foi recompilado nesta meta.
