# Meta 182 — HLEs POSIX PS4 e categoria iostream PS5

## Resultado por plataforma

### PS4 — CUSA47783
- Imports POSIX de mutex resolvidos para HLEs Orbis existentes: `pthread_mutex_init/destroy/lock/unlock` e `pthread_self`.
- Os testes exercitam init, lock, unlock e destroy da mutex guest.
- Coverage: 97,8328% (632/646 instruções), 163/830 NIDs resolvidos.
- `VampireSurvivorsPS4.exe` recompilado com sucesso.

### PS5 — PPSA21703
- `std::iostream_category()` (`V23qt24VPVs`) agora retorna objeto guest estável, com string guest `iostream` e dispatch virtual para `name()` e `message()`.
- Cobertura inclui o NID iostream e os aliases libc compartilhados: 96,1902% (421.568/438.265 instruções), 171/664 NIDs resolvidos.
- `VampireSurvivorsPS5.exe` recompilado com sucesso.

## Verificação
- Build principal concluído.
- `ctest`: 5/5 passaram.
- Os comandos completos e logs ficam em `work/PS4/CUSA47783_Vampire_Survivors/` e `work/PS5/PPSA21703_Vampire_Survivors/` (ignorados pelo Git).

## Próximo passo
A cobertura de instruções PS4 continua acima da PS5. O total de NIDs PS4 (163) ainda está 8 abaixo do PS5 (171); a Meta 183 deve tratar uma lacuna por plataforma e medir os dois alvos.

> Criada antes das alterações e do push, conforme o fluxo combinado.
