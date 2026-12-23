# Status — Meta 90

## Estado: Concluída (100%)

## Checklist
- [x] Diagnosticar `PfsImage::parse_impl` / `PfsCrypto` no `CUSA47783-PS4.pkg`: o superbloco é válido, `mode = 0x0d`, `block_size = 0x10000`, `ndinode = 4`, `superroot = 0` e seed em `0x370`.
- [x] Validar a detecção de EKPFS incorreta usando um PFS sintético válido criptografado com chave diferente; a validação agora confere entradas reais da raiz, evitando falso positivo por campos aleatórios.
- [x] Documentar o requisito de uma passcode correta ou `image_key`/dump descriptografado. A passcode zero foi testada no pacote real, mas não abre o PFS; portanto não foi possível medir cobertura PS4.
- [x] Validar via `ctest`: 5/5 suítes aprovadas.
