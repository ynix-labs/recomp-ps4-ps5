# Meta 200 — Argumentos de inicialização convidados

## Objetivo
Fornecer ao ponto de entrada o bloco argc/argv esperado pelos dois jogos.

## Evidência
Os pontos de entrada PS4 e PS5 leem argc de [RDI] e calculam argv em RDI+8. O main gerado deixa RDI zerado. No PS5, o printf recebe um ponteiro inválido ao percorrer argv.

## Critérios
Inicializar um bloco convidado válido, testar seu layout e validar os dois executáveis.
