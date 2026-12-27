# Meta 368 — Implementar HLE POSIX `msync` para o Limbo

## Objetivo

Implementar `msync` (`tZY4+SZNFhA`) para os mapeamentos de memória guest usados pelo Limbo.

## Evidência

- A Meta 367 resolveu `_is_signal_return`; CTest passou 6/6, a build canônica terminou com código 0 e o runtime avançou.
- O runtime parou em `Unresolved import tZY4+SZNFhA#A#B` no slot `0x6287F8`.
- Argumentos observados: endereço `0x5C7000`, comprimento `4096`, flags `1` (`MS_ASYNC`).
- Referências PS4 identificam o NID como `msync`; o caminho guest usa memória anônima gerida pelo runtime.
- O NID e a semântica POSIX sobre memória mapeada são corroborados pelo [catálogo de bibliotecas PS4](https://github.com/HayatoG/ps4_core/blob/main/docs/LIBRARIES.md) e pela análise de `msync` em [shadPS4](https://github.com/shadps4-emu/shadPS4/issues/306).

## Escopo

Implementar a semântica POSIX compatível com os mapeamentos guest: validar endereço, comprimento, flags e cobertura integral por regiões mapeadas; sincronização de memória anônima residente não precisa gravar em arquivo. Retornar os erros guest apropriados e cobrir os casos válidos e inválidos com teste.

## Critérios de conclusão

- O NID `tZY4+SZNFhA` resolve como `msync` no perfil PS4.
- `MS_ASYNC` em região mapeada retorna sucesso; combinações de flags inválidas, intervalos não mapeados e argumentos inválidos retornam erros cobertos por teste.
- CTest passa 6/6, a build canônica termina com código 0 e o runtime ultrapassa o import ou revela o próximo bloqueio.
- Não declarar primeiro frame sem evidência direta.
