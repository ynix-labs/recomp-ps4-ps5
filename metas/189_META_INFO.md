# Meta 189 — HLE `sincos`/`sincosf` PS4/PS5

## Objetivo
Implementar as variantes double e float de `sincos`, escrevendo seno e cosseno nos ponteiros guest da ABI, e resolver os NIDs `jMB7EFyu30Y` e `pztV4AF18iI` em PS4/PS5.

## Evidência da medição inicial
- PS4: 171/830 NIDs; `jMB7EFyu30Y#q#o` e `pztV4AF18iI#q#o` pendentes.
- PS5: 178/664 NIDs; `jMB7EFyu30Y#j#j` e `pztV4AF18iI#j#j` pendentes.
- Catálogo aerolib: `jMB7EFyu30Y = sincos`, `pztV4AF18iI = sincosf`.
- `ctest`: 5/5 aprovados.

## Critérios
- Ler argumento float/double de XMM0 e gravar seno/cosseno em dois ponteiros guest.
- Testar valores conhecidos e os quatro mapeamentos de NID por plataforma.
- Medir coverage e compilar os builds gerados PS4 e PS5.

> Meta criada antes das alterações e do próximo push.

## Resultado
- HLEs escrevem `sin(x)` e `cos(x)` nos dois ponteiros guest, com argumentos double/float em XMM0.
- NIDs `jMB7EFyu30Y` (`sincos`) e `pztV4AF18iI` (`sincosf`) resolvidos em PS4 e PS5.
- PS4: 173/830 NIDs e 614/627 instruções (97,9266%); PS5: 180/664 NIDs e 420.290/435.231 (96,5671%).
- Build principal, `ctest` 5/5 e builds gerados de ambos os jogos concluídos.
