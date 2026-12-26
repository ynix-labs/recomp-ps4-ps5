# Meta 298 — Import `ldiv` no bootstrap do Limbo

## Objetivo
Resolver o import `gfP0im5Z3g0#o#n` em `0x510dc8`, identificado como `ldiv`, e avançar o bootstrap do Limbo após a leitura inválida da Meta 297 desaparecer.

## Evidência
- A Meta 297 incluiu seeds `0x1ba500` e `0x1b7a80`; o runtime deixou de falhar em `guest_pc=0x1a968c`.
- A nova execução chegou a `Unresolved import gfP0im5Z3g0#o#n at 0x510DC8`.
- A base pública AeroLib resolve `gfP0im5Z3g0` como `ldiv`.
- No ABI x86-64 System V, `ldiv_t` retorna quociente e resto nos registradores `RAX` e `RDX`.

## Escopo
Mapear o NID de `ldiv`, implementar divisão inteira assinada de 64 bits no HLE conforme o ABI guest, testar quociente e resto negativos, executar CTest e uma geração/execução canônica do Limbo e atualizar a documentação antes de publicar.

## Critérios de conclusão
- O NID resolve para `ldiv` e o handler preenche `RAX`/`RDX` corretamente.
- Teste direcionado e CTest passam.
- Limbo passa do import em `0x510dc8` e registra o próximo estado runtime.
- Meta e documentação consolidada são atualizadas e publicadas.
