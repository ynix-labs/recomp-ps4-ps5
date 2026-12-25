# Status — Meta 261

## Estado: Concluída (100%)

## Evidência final
- A passcode de 32 zeros deriva DK1 compatível com o digest do slot 1 de `entry_keys.bin` do PKG Limbo.
- O vetor AES-XTS conhecido independente confere e a decifragem recupera o texto de entrada.
- O parser lê `dinode_s32` nos offsets corretos, aceita preenchimento zero após dirents válidos e resolve mapas de blocos diretos, contíguos e indiretos.
- `--pkg-info` no PKG real lista `/uroot/pfs_image.dat` (146.374.785 bytes).
- O PFSC foi descompactado, o SELF `eboot.bin` foi extraído (5.731.457 bytes), o recompilador identificou 9.789 funções e compilou `games/build/standalone/Limbo/Limbo.exe` (51.679.356 bytes).
- `cmake --build build --parallel 2` concluiu e `ctest --test-dir build --output-on-failure` passou 6/6.
- O executável chegou ao runtime e parou em acesso inválido associado a `XOR r32, imm8`, instrução ainda sem suporte no lifter; esse gargalo segue na Meta 262.

## Checklist
- [x] Validar AES-XTS por vetor conhecido independente.
- [x] Corrigir e testar inodes assinados, padding de diretório, mapas de blocos e PFSC real.
- [x] Extrair o SELF e gerar o executável nativo do Limbo.
- [x] Compilar e passar as seis suítes `ctest`.
- [x] Registrar o novo bloqueio de inicialização na Meta 262.
