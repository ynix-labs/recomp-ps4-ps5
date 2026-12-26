# Meta 316 — Registrar destinos vtable observados após `0x2df2ff`

## Objetivo
Adicionar ao manifesto os alvos vtable `0x386930` e `0x2e4070`, confirmados pelo runtime após a Meta 315, e avançar até o próximo bloqueio real.

## Evidência inicial
- Com a Meta 315, o runtime encerra explicitamente em `Unresolved JmpMemDisp at 0x2DF3C3`; destino `0x386930` aparece também no salto de `0x2DF3AF`.
- Outro destino pendente visto no mesmo run é `0x2e4070` (origem `0x2E3225`).
- O preflight no SELF decodifica 2 instruções a partir de `0x386930` e 242 a partir de `0x2e4070`.
- `0x386c00` e `0x386cc0` também apareceram, mas o preflight os marcou incompletos; não entram no manifesto sem análise adicional.

## Escopo
Adicionar apenas os dois destinos comprovadamente decodificáveis ao manifesto, validar a lista, regenerar/compilar uma build do Limbo, rodar CTest e executar. Registrar o próximo endereço pendente e não incluir destinos incompletos.

## Critérios de conclusão
- O manifesto inclui os dois destinos validados uma única vez.
- Testes, CTest, build e execução medidos; o Limbo avança além de `0x2df3c3` ou o próximo bloqueio fica identificado.
- Cobertura e estado documentados e publicados no GitHub.
