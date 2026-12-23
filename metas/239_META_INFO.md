# Meta 239 — Ligação estática de módulo e import PS5

## Objetivos

- PS4: integrar o módulo IL2CPP ao espaço de endereços gerado e ligar seus exports ao executável.
- PS5: identificar e resolver o próximo import de inicialização quando houver implementação correspondente.

## Validação

Testar a realocação com imagens sintéticas, executar CTest e gatekeeper, gerar e compilar ambos os jogos e medir a inicialização real.
