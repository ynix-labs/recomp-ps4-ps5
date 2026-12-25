# Status — Meta 41

## Estado: Parcial — extração do PFS interno bloqueada

## Checklist
- [x] Inspecionar o PKG `UP2054-CUSA01664_00-PLAYDEADD11LIMBO` (`LIMBO`, `CUSA01664`, `v01.00`) e extrair suas 25 entradas externas para `games/build/standalone/Limbo/`.
- [x] Corrigir `PFS_MAGIC` (`20130315` decimal / `0x01332A0B`) em `pfs_image.hpp` e leitura de `pfs_image_offset`/`pfs_image_size` (`0x410`) em `PkgArchive`.
- [x] Diagnosticar superbloco PFS real (`offset=0x300000`, `size=0x8C30000`, `mode=0xD` assinado/criptografado com `dinodeS32`), definindo a Meta 42 para descriptografia EKPFS/AES-XTS e extração do `eboot.bin`.
- [x] Validar via `ctest` (`5/5` suítes aprovadas).
- [x] Atualizar documentação em `docs/` e `metas/`.

## Verificação atual do insumo

- O PKG disponível em Downloads foi identificado como `UP2054-CUSA01664_00-PLAYDEADD11LIMBO`, título `LIMBO`, CUSA01664, versão 01.00.
- `ps4recomp --pkg-extract games/build/standalone/Limbo <Limbo.pkg> --passcode 00000000000000000000000000000000` extraiu as 25 entradas externas, mas 0 arquivos do PFS interno.
- `ps4recomp --pkg-recomp <Limbo.pkg> -o games/build/standalone/Limbo --name Limbo --build-exe` falhou com `eboot.bin not found inside PKG PFS image`; não gerou executável do jogo.
- `ps4recomp --dir-info games/build/standalone/Limbo` confirmou `eboot.bin: missing`; o jogo ainda não foi compilado nem executado nesta retomada.
- O histórico do repositório contém somente o teste com passcode de 32 zeros; não foi encontrada uma passcode válida em texto claro.
- [ ] Descriptografar e extrair o PFS interno para obter `eboot.bin`; ainda bloqueado pela abertura de `entry_keys.bin` / `image_key.bin`.
- O PKG inclui `entry_keys.bin` e `image_key.bin`, mas `PkgArchive::read_entry()` retorna os bytes crus e `open_pfs()` só deriva EKPFS a partir da passcode informada. Nenhum dos dois arquivos participa hoje da abertura do PFS.
- A documentação técnica do formato descreve os valores de `entry_keys.bin` como chaves derivadas cifradas com RSA; `image_key.bin` também é cifrado. Portanto, a passcode não está disponível como texto claro nesses arquivos para o caminho atual do projeto.
- Meta 43 marcou como concluída a opção `--passcode` e a montagem de PFS interno, mas não implementou a decodificação de `entry_keys.bin` / `image_key.bin` anunciada no objetivo. Isso precisa ser resolvido antes de extrair `eboot.bin` deste PKG.
