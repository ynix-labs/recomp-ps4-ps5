# Meta 253 — CMPXCHG16B no PS4 e RSP do PRX PS5

- PS4: implementar `LOCK CMPXCHG16B [r/m]`, observado em `0x93d673` e responsável pelo grupo desconhecido `0F.C7`.
- PS5: corrigir o desalinhamento do decoder nas instruções AVX do inicializador do PRX que levava a `0xCCCCCCCCCCCCCCCC` no `pop64` de `sub_2c46050`.
- Validar CTest, gate, geração e compilação serial dos dois alvos, depois executar cada um separadamente.
