# Status — Meta 466

## Estado: Concluída (100%)

- [x] Confirmar chamada vtable em `0x2DEA77`, slot `+0x8` de `0x50ED30`, alvo `0x2DF7C0`.
- [x] Confirmar prólogo e preflight decodificável a partir de `0x2DF7C0`.
- [x] Adicionar a seed `0x2DF7C0` sem duplicar função.
- [x] CTest passou 6/6 e tools passou 14/14.
- [x] Regenerar e compilar a build canônica com código 0.
- [x] Executar o runtime; a chamada vtable deixou de ser o erro atual.
- [x] Atualizar documentação e criar a Meta 467 antes de publicar.

## Resultado medido

- `0x2DF7C0` foi registrado e o runtime avançou além de `0x2DEA77`.
- O próximo bloqueio é `JmpReg` em `guest_pc=0x21E9D5`, alvo `0x21E9E8`. O preflight a partir do alvo decodifica 40 instruções até `0x21EAA6`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
