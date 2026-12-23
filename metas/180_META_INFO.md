# Meta 180 — Destravar o PFS do PS4 CUSA47783

## Objetivo
Recuperar uma entrada `eboot.bin` legível do pacote CUSA47783 a partir do material de chave que o próprio PKG contém, quando ele for um fPKG, e rodar `--coverage` e build PS4.

## Evidência inicial
- `ps4recomp --pkg-info` identifica `Vampire Survivors`, `CUSA47783`, Content ID `EB0324-CUSA47783_00-0175751090899728`; o PKG tem `entry_keys.bin` (0x800 bytes) e `image_key.bin` (0x100 bytes cifrados).
- PFS externo `mode=0x0d`; passcode de 32 zeros dá `PFS Files: 0` e diagnóstico de EKPFS inválida.
- `ps4recomp --coverage <arquivo.pkg>` falha porque o PKG não é ELF/SELF.
- `ps4recomp --pkg-recomp --coverage <arquivo.pkg>` falha com `eboot.bin not found inside PKG PFS image`.
- PS5 atual: 95,4509% das instruções decodificadas (medição da Meta 172; sem mudanças no Lifter desde então), 132/664 imports resolvidos.

## Escopo
1. Inspecionar `entry_keys.bin`, flags dos entries e `image_key.bin` para determinar fPKG vs retail e o caminho de EKPFS apropriado.
2. Implementar a recuperação de EKPFS fPKG usando o material compatível disponível, sem presumir que um pacote retail seja descriptografável.
3. Validar extração de `eboot.bin`, `--coverage`, build gerado e testes. Se for retail, documentar de forma objetiva a necessidade de dump descriptografado autorizado.

## Referências técnicas
- [PS4 Developer Wiki — PKG files](https://www.psdevwiki.com/ps4/PKG_files)
- [LibOrbisPkg — PKG Information](https://github-wiki-see.page/m/maxton/LibOrbisPkg/wiki/PKG-Information)
