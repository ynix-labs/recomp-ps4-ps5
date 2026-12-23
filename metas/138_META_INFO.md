# Meta 138 — HLE `modff` com saída float guest

## Objetivo
Implementar e resolver `modff` (`3+UPM-9E6xY`), gravando parte integral float em memória guest e retornando fração em XMM0.

## Escopo
1. Preservar sinal e precisão float segundo ABI guest.
2. Mapear o NID e testar fracionário e inteiro.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
