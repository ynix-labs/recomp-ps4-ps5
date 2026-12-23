# Status — Meta 127

## Estado: Concluída (100%)

## Checklist
- [x] Implementar leitor de `va_list` guest System V e HLE `vsnprintf`.
- [x] Mapear o NID no resolver.
- [x] Testar argumentos em `reg_save_area` e truncamento.
- [x] Build completo e `ctest`: 5/5 suítes aprovadas.
- [x] Medir `PPSA21703/eboot.bin`: NIDs resolvidos subiram de 85/664 para 86/664; cobertura de instruções permaneceu em 95,1132%.
