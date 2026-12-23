# Status — Meta 215

## Estado: Concluída (100%)

- [x] Encaminhar _init_env e atexit para a libc.
- [x] Registrar callbacks e executá-los na ordem inversa no retorno do main.
- [x] Testar argumentos e ordem, compilar a ferramenta e executar ctest, 5/5 suítes.
- [x] Compilar e executar o PS4 e medir cobertura dos dois ELF.

## Resultados
O PS4 ainda encerra com código 1. O aviso inicial de syscall 0 foi eliminado, restando o encaminhamento de exit ao despachante de syscalls. Cobertura PS4 95,1237%, PS5 95,3069%. O PS5 não foi recompilado nesta meta.
