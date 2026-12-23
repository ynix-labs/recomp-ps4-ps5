# Meta 179 — Resolver `std::iostream_category()`

## Objetivo
Implementar o NID libc pendente `V23qt24VPVs` (`_ZSt17iostream_categoryv`) e disponibilizar a categoria iostream pelo endereço/estado guest apropriado.

## Medição inicial
- PPSA21703 após Meta 178: 132/664 NIDs resolvidos e 532 pendentes.
- Primeiro pendente listado: `V23qt24VPVs#j#j`.
- O `libc.prx` do jogo exporta a função em `0x16180`; seu corpo retorna o endereço estático `0x198a10`.
- O catálogo identifica a vtable `_ZTVSt24_Iostream_error_category`; a implementação precisa manter um endereço guest estável e chamadas virtuais compatíveis.

## Escopo
1. Inspecionar o objeto estático e vtable no módulo do jogo.
2. Mapear getter e métodos virtuais mínimos usados pelo jogo sem devolver ponteiro host ao guest.
3. Testar endereço estável e dispatch; medir PPSA21703.
