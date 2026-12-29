# Meta 475 — Incluir o alvo de vtable `0x2C6520`

## Objetivo

Recompilar o alvo `0x2C6520` usado pela chamada indireta em `0x2C1D77` do Limbo.

## Medição

- A Meta 474 registrou `sceGnmSubmitDone`; o runtime executa submit+flip e avança além de `0x511A10`.
- O novo bloqueio é `Unresolved CallMemDisp at 0x2C1D77`, com `this=0x2815A40`, vtable `0x50C5E0` e slot `+0x28 → 0x2C6520`.
- `ps4recomp --preflight work/limbo/eboot.bin 0x2C6520` decodifica 50 instruções até `0x2C65C5`; o alvo ainda não está registrado.

## Critérios

- Confirmar que o alvo é decodificável e registrá-lo no manifesto de seeds do Limbo.
- Rodar build canônica, CTest e runtime; medir se o fluxo chega a novos submits/flips ou ao primeiro frame.
- Atualizar docs e publicar antes da próxima meta.
