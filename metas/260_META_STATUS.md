# Status — Meta 260

## Estado: Concluída (100%)

## Evidência inicial
- `ctest --test-dir build --output-on-failure`: 6/6 suítes passaram.
- `ps4recomp --coverage games/build/standalone/Limbo`: falha antes da cobertura porque `eboot.bin` não existe.
- `ps4recomp --pkg-recomp <Limbo.pkg> --build-exe`: falha com `eboot.bin not found inside PKG PFS image`.
- A CLI já aceita `--passcode`, mas a EKPFS resultante falha na validação do PFS deste PKG.
- O usuário mantém as chaves sob seu controle; esta meta não adicionará valores de chave ao código ou ao Git.

## Checklist
- [x] Implementar `--ekpfs <64_hex>` em `--pkg-info`, `--pkg-extract` e `--pkg-recomp`.
- [x] Validar comprimento e caracteres hexadecimais, e repassar a EKPFS ao parser PFS.
- [x] Adicionar teste de EKPFS explícita e rejeição de chave incorreta na abertura do PKG.
- [x] Compilar e passar as seis suítes do `ctest`.
- [x] Abrir um PKG sintético com PFS criptografado usando EKPFS externa e rejeitar uma EKPFS incorreta.
- [x] Atualizar documentação e registrar a meta no índice.

## Teste da CLI no PKG do Limbo

- `--pkg-info ... --ekpfs <64 zeros>` aceitou e encaminhou a chave, mas retornou `PFS Files: 0`; zeros não são a EKPFS bruta deste PKG.
- A passcode de 32 zeros deriva um DK1 cujo hash XORed com o próprio DK1 coincide com a verificação do slot 1 de `entry_keys.bin` do Limbo. Isso confirma a derivação da passcode e desloca a falha para o caminho de descriptografia/interpretação do PFS.
- `--ekpfs invalid` foi rejeitada com erro de comprimento antes da leitura do PKG.
- `--pkg-recomp ... --ekpfs <64 zeros> --build-exe` continuou sem encontrar `eboot.bin` no PFS; nenhum executável do Limbo foi gerado.
- `--coverage games/build/standalone/Limbo` continua sem entrada ELF, pois `eboot.bin` ainda não foi extraído.
