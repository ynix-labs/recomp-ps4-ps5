# Status — Meta 180

## Estado: Parcial — dependência externa para o PKG

- [x] PS4 não tinha `eboot.bin` extraído no checkout; existe somente o PKG CUSA47783.
- [x] Confirmado `PFS Files: 0` com passcode padrão e erro de `eboot.bin not found` no fluxo `--pkg-recomp`.
- [x] Determinar que o PKG contém material compatível com fPKG; extração de referência recuperou 243 arquivos, incluindo `eboot.bin`.
- [x] Descriptografar o SELF em ferramenta de referência local; o ELF resultante é analisável.
- [x] Corrigir o loader para `PT_SCE_DYNLIBDATA`; 830/830 contextos de import parseados.
- [x] Gerar e compilar executável nativo PS4; `ctest` passou 5/5.
- [ ] Integrar extração/decriptação ao fluxo do projeto ou manter documentada a dependência do dump descriptografado.
- [ ] Alcançar paridade de cobertura e NIDs PS4 com o PS5 (continua na Meta 181).

## Medição PS4 atual
- 62 funções; 699 instruções; 657 decodificadas (93,9914%); 42 desconhecidas.
- 117/830 NIDs resolvidos. PS5 de referência: 95,4509% e 132/664.
