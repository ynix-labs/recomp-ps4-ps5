# Meta 228 — VUNPCKLPS e geração PS4

## Objetivo
Traduzir VUNPCKLPS entre registradores no PS5 e regenerar e executar o PS4 com os callbacks descobertos.

## Evidência
PS5 para em 0x13A910F. O executável PS4 anterior antecede a descoberta de callbacks.

## Critérios
Testar intercalação e sobreposição, executar ctest, regenerar e compilar o PS4 no build existente e registrar a saída.
