# Status — Meta 307

## Estado: Concluída (100%)

## Checklist
- [x] Reproduzir o erro atual em `0x1bb133` na build canônica do Limbo.
- [x] Confirmar no runtime que a vtable `0x502ef0` aponta para `sub_1baf20` no slot `+0x20`.
- [x] Capturar desde `ps4_entry` as mudanças de vptr do objeto `0x1616850` até o valor final `0x502ef0`; confirmar a cadeia de construção `sub_1a7870` → `sub_1a8f40` → `sub_1baec0`.
- [x] Capturar os argumentos ASCII que formam `textures.gnf` e calcular a leitura inválida `0x1cef734bc`.
- [x] Reproduzir via GDB com o diretório correto e confirmar a cadeia `sub_1a6540 -> sub_1a6630 -> sub_1a9650 -> sub_1baf20`.
- [x] Confirmar no código gerado que `0x1bb133` segue o fluxo interno de `sub_1baf20` e usa o `ESI` textual salvo como índice.
- [x] Capturar o registro em `0x256df70` e confirmar que os fragmentos já existem antes da chamada virtual.
- [x] Confirmar que a execução chega ao dispatcher uma única vez, com contagem 1, antes da falha.
- [x] Confirmar que `sub_1b7a80` aloca o objeto e `sub_1baec0` grava o vptr final `0x502ef0` durante a construção.
- [x] Confirmar zero destinos indiretos sem registro no resumo do runtime.
- [x] Reexecutar CTest: 6/6 passaram; validação atual em 28/12 terminou em 45,74 s.
- [x] Medir a cobertura do SELF: 99,5989% decodificada (609.291/611.745), 145/547 NIDs resolvidos.
- [x] Confirmar em GDB que o buffer-fonte contém `textures/white.gnf` e que seus cinco dwords são copiados para o registro antes do despacho.
- [x] Confirmar que o callback parte do método em `0x1a6540` (slot `+0x98` da vtable `0x502980`) e que `sub_1baf20` usa um dword textual como índice.
- [x] Confirmar no GDB que `sub_1ba500` ocorre antes de `sub_1baf20` e que a origem dos dwords é o campo de nome `textures/white.gnf` do objeto de recurso.
- [x] Seguir o despacho de `sub_1a6630` até a fábrica `sub_1b7a80` e identificar strings de semântica de shader associadas à vtable `0x502ef0`.
- [x] Repetir CTest (6/6), cobertura do SELF (99,5989%; 145/547 NIDs resolvidos) e execução normal do Limbo; a falha em `0x1bb133` persiste.
- [x] Registrar a pilha que o `trace limbo` corrigido captura e manter separada da falha reproduzida no log normal.
- [x] Corrigir a interpretação do throw em `0x3fffff90`: é o caminho interno de fallback esparso de `write_bytes`, sem ligação demonstrada com a falha fatal.
- [x] Confirmar que o slot `+0xf8` da vtable pai escolhe `sub_1b7a80` e que a fábrica constrói o objeto cuja vtable aponta para `sub_1baf20`.
- [x] Inspecionar o retorno da busca `sub_35b310`: o nó retornado tem valor nulo, então `sub_1a6630` segue pelo factory virtual, em vez de reutilizar um objeto já associado.
- [x] Capturar os rótulos estáticos `.gnm`/`.sb`/`.gnf` referenciados pelo pai e os nomes semânticos do objeto criado, sem inferir além do que os dados demonstram.
- [x] Demonstrar por que o registro originado de `Textures/White.dds` chega ao objeto criado: a coleção usa um bloco recém-reutilizado ainda contendo `textures/white.gnf`, porque o `JE` de `0x1a97c2` recebeu ZF obsoleto após `ADD RDX,RAX` em `0x1a97bf`.
- [x] Identificar o contrato do slot `+0x20` da vtable `0x502ef0`: seletor semântico `0..6` e índice de tabela em `this+664`; registrar os sete rótulos observados no GDB.
- [x] Confirmar nas tabelas virtuais e pilha guest os slots pai `+0x98`/`+0xf8`, o slot filho `+0x20` e a cadeia até `sub_1af0d0`.
- [x] Confirmar se as escritas anteriores de vptr são etapas normais de construção do mesmo objeto.
- [x] Corrigir a causa sem ignorar o acesso inválido, recompilar e validar CTest pela Meta 310.
- [x] Executar novamente o Limbo: passou de `0x1bb133`, permaneceu ativo por 15 s e parou no alvo indireto não registrado `0x192d00`; ainda sem evidência de primeiro frame.
- [x] Atualizar a documentação e publicar a meta concluída no GitHub junto da Meta 310.
