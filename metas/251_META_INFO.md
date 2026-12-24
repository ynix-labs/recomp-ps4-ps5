# Meta 251 — BEXTR no PS4 e startup do PRX PS5

- PS4: implementar e testar `BEXTR r32/r64, r/m32/r/m64, r/m8`, que aparece 254 vezes no relatório de instruções desconhecidas.
- PS5: localizar a origem do RSP inválido em `sub_2c46050` durante a chamada inicial do PRX e corrigir a causa.
- Validar CTest, gate, geração, compilação e execução dos dois jogos.
