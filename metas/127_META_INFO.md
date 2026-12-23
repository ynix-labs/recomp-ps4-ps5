# Meta 127 — HLE `vsnprintf` com `va_list` guest

## Objetivo
Resolver o import real `vsnprintf` (`Q2V+iqvjgC0`) usando os argumentos da `va_list` guest para gerar formatação limitada.

## Escopo
1. Ler os campos da `va_list` System V AMD64 guest e reutilizar o formatador para formatos já suportados.
2. Mapear NID e testar argumentos em registradores/pilha, truncamento e retorno do comprimento requerido.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
