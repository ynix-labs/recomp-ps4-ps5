# Formato PKG & SFO Nativo

> Índice: [Documentação](README.md) | Anterior: [Arquitetura](ARCHITECTURE.md) | Próximo: [Lifter & Emissor](LIFTER_AND_EMITTER.md)

O módulo `pkg` (`ps4::pkg`) implementa suporte nativo a arquivos `.pkg` do PlayStation 4 sem dependências externas.

## Estrutura do PKG (CNT)
* **Magic**: `0x7F434E54` (`\x7FCNT`) em **Big-Endian**.
* **Cabeçalho (`PkgHeader`)**: Contém `content_id` (36 bytes), `content_type`, `drm_type`, `entry_count` e `table_offset`.
* **Tabela de Entradas (`PkgEntry`)**: Cada entrada de 32 bytes armazena `id`, `filename_offset`, `flags1` (incluindo bit de criptografia `0x80000000`), `offset` e `size`.
* **Resolução de Nomes**: Se a entrada `0x0200` (*name table*) estiver presente e descriptografada, os caminhos relativos reais (ex.: `sce_sys/param.sfo`, `eboot.bin`) são resolvidos automaticamente. Caso contrário, utiliza-se mapeamento de IDs conhecidos.

## Parser `param.sfo` (`SfoDocument`)
* **Magic**: `0x46535000` (`\0PSF`) em **Little-Endian**.
* Extrai metadados essenciais do jogo como `TITLE`, `TITLE_ID` e `APP_VER`.

## Comandos na CLI
```powershell
ps4recomp --pkg-info jogo.pkg
ps4recomp --pkg-extract ./saida jogo.pkg
ps4recomp --pfs-extract ./pfs_image.raw ./assets --content-id <id> --passcode <32_chars>
ps4recomp --pkg-recomp jogo.pkg -o ./projeto_nativo
```

Para PFS criptografado, a CLI aceita uma passcode de 32 caracteres ou uma EKPFS fornecida externamente como 64 dígitos hexadecimais:

```powershell
ps4recomp --pkg-info jogo.pkg --passcode <32_chars>
ps4recomp --pkg-extract ./saida jogo.pkg --ekpfs <64_hex>
ps4recomp --pkg-recomp jogo.pkg -o ./projeto_nativo --ekpfs <64_hex> --build-exe
```

A EKPFS informada tem precedência sobre a derivação via passcode. O programa não grava nem imprime o valor da chave; não inclua chaves reais na documentação, no código ou no repositório.

`--pkg-extract` também extrai arquivos do PFS interno quando encontra `uroot/pfs_image.dat` no contêiner PFSC. `--pfs-extract` serve para um PFS já expandido; use o content ID e a passcode para derivar a EKPFS, ou forneça a EKPFS diretamente.

---
Relacionado: [Meta 01 Status](../metas/01_META_STATUS.md) • [Runtime Orbis OS HLE](ORBIS_RUNTIME.md)
