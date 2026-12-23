# Status — Meta 86

## Estado: Concluída (100%)

## Checklist
- [x] Levantar os NIDs não resolvidos mais frequentes em `PPSA21703/eboot.bin`.
- [x] Registrar NIDs reais e stubs correspondentes no `NidResolver` (`14/664` resolvidos).
- [x] Usar símbolos e alvos de relocação (`R_X86_64_RELATIVE`) como sementes em `lift_program` (`17.930` funções e `851.270` instruções analisadas em `PPSA21703/eboot.bin`).
- [x] Validar via `ctest` (5/5 suítes aprovadas).
- [x] Atualizar documentação em `docs/`.
