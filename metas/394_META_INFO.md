# Meta 394 — Carregar o pacote runtime do Limbo pelo VFS

## Objetivo

Adicionar suporte ao layout observado em `limbo_runtime.pkgps4` para que o VFS consiga localizar e ler os assets do pacote runtime.

## Evidências

- `limbo_boot.pkgps4` usa magic `0xDE6E77CB` e contém um registro final sentinela (`path_hash=0x100`).
- `limbo_runtime.pkgps4` usa magic `0x171C28EA`, declara 456 slots e armazena 455 registros; o último slot contado já está na área de dados e começa com conteúdo de asset (`chapter1 = ...`). Os 455 registros passam as verificações de offset e tamanho no layout runtime.
- A tabela runtime aponta `data_offset=0xA4E`; sua primeira entrada aponta para texto de asset legível, `boydir = "1.000000"`.
- `HashedPackage::open` aceita só `0xDE6E77CB`; a tentativa de ler o pacote runtime falha e `VfsDevice::read_internal_package_path` descarta a exceção.

## Critérios

- Aceitar o magic runtime conhecido e respeitar sua contagem de registros sem ler o primeiro bloco de dados como registro.
- Adicionar teste de `HashedPackage` para o layout runtime e teste de resolução runtime via `VfsDevice`.
- Passar CTest e a build canônica do Limbo.
- Rodar o Limbo e registrar se o caminho de shader ou a entrega gráfica avançam.
- Atualizar documentação e publicar no GitHub.

## Limite

Esta meta corrige a leitura do pacote runtime. Não declara resolvido o erro do shader de 624/8.720 bytes nem confirma primeiro frame.
