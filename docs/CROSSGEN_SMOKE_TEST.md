# Relatório de Smoke Test Cross-Gen — *Vampire Survivors* (PS4 vs. PS5)

> Gerado na **Meta 83** do **Ynix Recomp PS4 & PS5**.

## 1. Alvos Avaliados
- **PS4 (Orbis OS)**: `games/examples/ps4/[SuperPSX]-Vampire.Survivors_CUSA47783_v1.00_[11.50]-PS4.pkg` (`388.300.800 bytes`)
- **PS5 (Prospero OS)**: `games/examples/ps5/[SuperPSX]-Vampire.Survivors-PPSA21703-EUR-Game (v01.016.107)-PS5/` (`1.305` arquivos, `eboot.bin` de `37.760.128 bytes`)

## 2. Resultados — PS4 (`CUSA47783`)
Comando: `ps4recomp --pkg-info <arquivo.pkg> --passcode 00000000000000000000000000000000`
- **Content ID**: `EB0324-CUSA47783_00-0175751090899728`
- **Title / Title ID / App Version**: `Vampire Survivors` / `CUSA47783` / `01.00`
- **Entradas CNT**: `60` entradas lidas (`param.sfo`, `playgo-manifest.xml`, `snd0.at9`, troféus, etc.).
- **Superblock PFS (`0x1600000`)**: `mode = 0x0d`, `block_size = 0x10000`, `ndinode = 4`, `superroot = 0`.
- **Meta 90**: o parser valida explicitamente as chaves candidatas pela estrutura da raiz do PFS. O diagnóstico atual é `PFS Files: 0` e `PFS Status: Encrypted (passcode/EKPFS mismatch; provide --passcode <32_chars> or decrypted dump)`.
- A passcode de 32 zeros não descriptografa este PKG. A leitura de `eboot.bin` continua bloqueada até ser fornecida a passcode correta, o `image_key` (EKPFS) apropriado ou um dump descriptografado. Sem uma dessas entradas, não há cobertura PS4 real a reportar.

## 3. Resultados — PS5 (`PPSA21703`)
Comandos: `ps4recomp --dir-info <dir>`, `--inspect <dir>/eboot.bin`, `--coverage <dir>/eboot.bin`
- **Plataforma detectada (`--dir-info`)**: `PS5 (Prospero OS)` via `sce_sys/param.json`
- **Metadados**: `Title = Vampire Survivors`, `Title ID = PPSA21703`, `Content ID = EB0324-PPSA21703_00-VAMPIRESURVIVORS`, `Version = 01.016.107`
- **Binário (`eboot.bin`)**:
  - `Format: ELF64`, `ELF Type: 0xfe10` (`ET_SCE_EXEC`), `Entry Point: 0x70`, `5` segmentos (`vaddr=0x0..0x2549010`).
  - **36 bibliotecas PRX importadas**, destacando:
    - Engine/Jogo: `Il2cppUserAssemblies.prx`, `PS5Util.prx` (Unity IL2CPP)
    - Gráficos/Sistema PS5: `libSceAgcDriver.prx`, `libSceAgc.prx`, `libSceAmpr.prx`, `libSceVideoOut.prx`, `libSceSystemService.prx`
    - Áudio/Rede/Save/Input: `libSceAudioOut.prx`, `libSceAudio3d.prx`, `libScePad.prx`, `libSceSaveData.native.prx`, `libSceNet.prx`, `libSceHttp2.prx`, `libSceAvPlayer.native.prx`, `libSceAjm.native.prx`
- **Cobertura Inicial (`--coverage`)**:
  - `Functions: 7`
  - Resultado inicial da Meta 83: `Total Insns: 203` | `Decoded Insns: 113 (55.665%)` | `Unknown Insns: 90`
  - `Symbols: 0` | `Relocations: 0` | `Imported NIDs: 0/0 resolved`

## 4. Lacunas Prioritárias Mapeadas para Próximas Metas
1. **Descoberta de Funções e Símbolos Dinâmicos (`.dynsym` / `.rela.plt` / `PT_SCE_DYNLIBDATA`)**:
   - No `eboot.bin` de PS5, os símbolos e relocações ficam em `PT_SCE_DYNLIBDATA` (`Symbols: 0` no parser ELF padrão), limitando a descoberta inicial a 7 funções a partir de `0x70`.
2. **Suporte a `.prx` de Engine (`Il2cppUserAssemblies.prx`)**:
   - Jogos Unity IL2CPP concentram grande parte da lógica do jogo em `Il2cppUserAssemblies.prx` além do `eboot.bin`.
3. **Descriptografia de PFS Externo PS4 (`mode = 0x0d`)**:
   - Validar o offset/layout de `dinodeS32` e `XTS` para destravar `eboot.bin` direto de `.pkg` de PS4.
4. **Camada de Descompressão/I/O Plugável (`Kraken`/`Oodle`)** *(Meta 84)*.

## 5. Estado atual após as Metas 87–107
- **PS5 (`PPSA21703/eboot.bin`)**: após a Meta 107, `17.880` funções, `375.827` instruções, `357.461` decodificadas (`95,1132%`), `18.366` desconhecidas e `14/664` NIDs resolvidos. A Meta 100 reduziu desconhecidas em 2.223 cobrindo `Jcc rel32`. A Meta 101 identificou `0x63` após `0x48` (567 ocorrências); a Meta 102 implementou `MOVSXD` e reduziu 2.708; a Meta 103 implementou `CMP r/m64, r64` e reduziu 4.176; a Meta 105 cobriu CMP RIP-relative imediato e reduziu 1.142; a Meta 106 implementou OR byte e reduziu 2.854; a Meta 107 cobriu CMP acumulador/imediato e reduziu 2.163.
- Os bytes líderes desconhecidos são `0xFF` (`2.067`), `0x84` (`1.181`), `0xC0` (`1.025`), `0x80` (`754`) e `0x0F` (`716`). Com cobertura acima de 95%, a próxima prioridade muda para NIDs: somente `14/664` imports estão resolvidos. O mapa comunitário de NIDs será tratado como candidato externo e cada associação será verificada antes de entrar no resolver.
- **PS4 (`CUSA47783`)**: a inspeção do cabeçalho PKG funciona, mas a análise do ELF aguarda uma chave de PFS válida. A tentativa com passcode zero foi rejeitada pelo diagnóstico da Meta 90.
