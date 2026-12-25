# Meta 260 — Chave EKPFS externa para abrir o PKG do Limbo

## Objetivo
Permitir que o usuário forneça a chave EKPFS de 32 bytes diretamente à CLI do `ps4recomp`, sem embuti-la no código ou gravá-la no repositório, para abrir, extrair e recompilar um PKG cujo passcode não esteja disponível.

## Escopo técnico
- Adicionar `--ekpfs <64_hex>` em `--pkg-info`, `--pkg-extract` e `--pkg-recomp`.
- Validar o formato hexadecimal e encaminhar os 32 bytes para `PkgArchive::open_pfs`.
- Preservar `--passcode <32_chars>` como alternativa; `--ekpfs` explícita tem precedência quando ambas forem passadas.
- Cobrir a abertura de PFS com EKPFS explícita e rejeição de entrada malformada.
- Atualizar a documentação de uso e validar a build e o `ctest`.

## Critério de conclusão
Os três comandos aceitam uma EKPFS externa de 32 bytes, rejeitam entrada inválida, abrem um PKG de teste com PFS criptografado usando essa chave e passam na build e nos testes, sem armazenar a chave no projeto.
