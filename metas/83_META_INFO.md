# Meta 83 — Smoke Test Cross-Gen: *Vampire Survivors* (PS4 vs. PS5)

## Objetivo
Executar a inspeção e análise de cobertura (`--pkg-info` / `--dir-info` / `--inspect` / `--coverage`) nas duas versões de exemplo de *Vampire Survivors* (`games/examples/ps4/` e `games/examples/ps5/`), mapeando exatamente quais instruções x86-64, NIDs e shaders ainda faltam em cada plataforma antes de iniciar o boot do jogo.

## Escopo
1. **Preparação & Inspeção PS4 (`games/examples/ps4/`)**:
   - Inspecionar o `.pkg` (`CUSA47783`) com `ps4recomp --pkg-info` e verificar acesso ao `eboot.bin`.
2. **Preparação & Inspeção PS5 (`games/examples/ps5/`)**:
   - Extrair/verificar a pasta `PPSA21703` e executar `ps4recomp --dir-info` + `ps4recomp --coverage`.
3. **Relatório Comparativo Cross-Gen (`docs/`)**:
   - Registrar percentual de cobertura, principais opcodes `Unknown`, bibliotecas/NIDs importados e diferenças práticas entre PS4 e PS5 para guiar as metas seguintes.
