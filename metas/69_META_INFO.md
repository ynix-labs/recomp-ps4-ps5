# Meta 69 — Auditoria de Cobertura e Recompilação Inicial do Jogo de Exemplo (`Standalone`)

## Objetivo
Executar a primeira passagem real do `ps4recomp` sobre o pacote de exemplo em `games/examples/Limbo.pkg` dentro do diretório único `games/build/standalone/Limbo`, medindo a cobertura real do `eboot.bin` (`--coverage`), identificando os NIDs importados e as instruções x86-64 faltantes mais frequentes para guiar a estabilização do executável standalone.

## Escopo
1. **Inspeção do PKG & PFS**:
   - Verificar estrutura do PKG/PFS e extrair `eboot.bin` + assets para `games/build/standalone/Limbo` (mantendo apenas 1 diretório de build).
2. **Medição de Cobertura (`--inspect` / `--coverage`)**:
   - Levantar percentual de instruções decodificadas vs. `Unknown` e listar os principais opcodes faltantes e módulos/NIDs requeridos.
3. **Geração da Primeira Build C++ (`--pkg-recomp`)**:
   - Gerar o projeto C++ recompilado em `games/build/standalone/Limbo` e registrar os ajustes necessários para compilação e execução.
4. **Documentação**:
   - Registrar o relatório de cobertura e lacunas em `docs/` (em PT-BR, sem prefixos proprietários no código).
