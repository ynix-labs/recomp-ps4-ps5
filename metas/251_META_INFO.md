# Meta 251 — BEXTR no PS4 e no PRX PS5

- PS4: implementar e testar `BEXTR r32/r64, r/m32/r/m64, r/m8`, que aparece 254 vezes no relatório do ELF principal.
- PS5: implementar a mesma instrução no caminho do PRX IL2CPP, onde o scanner encontrou 329 ocorrências desconhecidas.
- Registrar se a cobertura ampliada muda o ponto atual de falha do startup do PRX.
- Validar CTest, gate, geração, compilação e execução dos dois jogos.
