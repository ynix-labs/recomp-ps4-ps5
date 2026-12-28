# Status — Meta 396

## Estado: Em andamento

- [x] Capturar `Unresolved JmpReg` em `0x1B919C` com destino `0x1B920F` após a correção do parser.
- [ ] Confirmar que `0x1B920F` é um destino guest válido no ELF e no fluxo recompilado.
- [ ] Adicionar o destino ao manifesto cumulativo de seeds e à cobertura de teste.
- [ ] Regenerar e compilar a build canônica do Limbo.
- [ ] Passar CTest e executar Limbo para medir o próximo gargalo, submits e flips.
- [ ] Atualizar docs e publicar no GitHub.

## Medição inicial

- CTest: 6/6 passaram antes desta meta.
- Cobertura: 10.662 funções, 611.704 instruções, 2.432 desconhecidas.
- Runtime 30 s: erro do shader eliminado; um alvo indireto não registrado; zero submits e flips.
