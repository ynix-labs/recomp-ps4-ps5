# Status — Meta 261

## Estado: Em andamento

## Evidência atual
- A passcode de 32 zeros deriva DK1 compatível com o digest do slot 1 de `entry_keys.bin` do PKG Limbo.
- O vetor AES-XTS conhecido independente foi adicionado ao teste de `test_pkg`; a cifragem confere com os bytes esperados e a decifragem recupera o texto de entrada.
- `cmake --build build --parallel 2` concluiu e `ctest --test-dir build --output-on-failure` passou 6/6.
- No PKG real, `--pkg-info` ainda mostra `PFS Files: 0`. O diagnóstico dos inodes candidatos retorna `standard: superroot=0 mode=0x416d size=65536 blocks=0 root=invalid` e `newCrypt: superroot=0 mode=0xa14d size=12558410003495425536 blocks=12 root=invalid`.
- `--pkg-recomp ... --build-exe` termina com `eboot.bin not found inside PKG PFS image`. Não existe executável do Limbo em `games/build/standalone/Limbo`, então ainda não foi possível iniciar o jogo nem tentar obter o primeiro frame.

## Checklist
- [x] Adicionar vetor de teste AES-XTS conhecido para validar a primitiva independentemente do código de criptografia do projeto.
- [ ] Isolar por que os inodes assinados do PFS real não são válidos, apesar do vetor XTS passar e do digest DK1 conferir.
- [ ] Corrigir o ponto divergente com teste sintético direcionado.
- [x] Compilar, passar `ctest` e medir novamente o PKG real do Limbo; a medição continua bloqueada antes do `eboot.bin`.
- [ ] Atualizar o progresso do primeiro frame e enviar a meta ao GitHub.
