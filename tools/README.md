# Ferramentas de diagnóstico

Execute na raiz do projeto depois de compilar a ferramenta ps4recomp em build.
Os caminhos padrão apontam para os ELF de CUSA47783 e PPSA21703.

## Triagem

    python tools/scan_missing_ops.py --platform both --top 15 --mnemonics
    python tools/inspect_addr.py <elf> 0x13A924D --size 24 --function
    python tools/extract_func_test.py <elf> 0x13A924D --size 7
    python tools/list_imports.py <elf> --status missing

A opção --mnemonics mostra o mnemônico de uma amostra quando capstone ou objdump está disponível.\nA opção --function faz uma varredura completa e pode não encontrar funções fora do limite de descoberta.\nO ranking usa grupos de bytes de instruções desconhecidas nas funções descobertas pelo lifter.
A descoberta tem limites e bytes de preenchimento podem aparecer no ranking. Os grupos
não representam uma contagem exata de instruções reais no ELF inteiro.
A inspeção usa capstone quando disponível ou objdump como alternativa. Sem ambos,
mostra os bytes. Se a tabela de seções estiver ausente, o nome da seção fica desconhecido.
A extração imprime bytes para um teste. Confira os limites das instruções.

## Comparação e gate

    python tools/scan_missing_ops.py --platform ps4 --save tools/reports/coverage_ps4.json
    python tools/diff_coverage.py antes.json depois.json
    python tools/gatekeeper.py --target ps5:0x13A924D

Os snapshots de referência ficam em tools/reports. Atualize-os deliberadamente após
revisar os resultados. O gate verifica primeiro o endereço solicitado. Se ele ainda
for desconhecido, termina sem varrer os jogos. Caso contrário, compara a cobertura
dos dois relatórios. A varredura completa pode levar dezenas de segundos.
Um gate aprovado confirma decodificação, não execução correta ou jogo funcional.
O gate é uma ferramenta opcional e não dispara builds.

## Imports e logs

    python tools/list_imports.py <elf> --status placeholder
    python tools/gen_stub.py sceExample
    python tools/watch_build_errors.py <log> --limit 3

Mapped significa que há um nome de handler no resolvedor. A implementação precisa
ser validada separadamente. Placeholder indica encaminhamento ao despachante genérico.
O gerador imprime um esqueleto com erro explícito e não modifica arquivos.

## Comparação de registradores

O verificador opcional exige o pacote Python unicorn. Ele emula os bytes originais e
compara com um snapshot JSON produzido separadamente pelo teste C++.

    python tools/verify_regs_unicorn.py <elf> 0x1000 --size 7 --steps 1 --state estado.json

Exemplo de estado

    {
      "registers": {"RAX": "0x10"},
      "memory": [{"address": "0x2000", "hex": "01020304"}],
      "expected": {"registers": {"RAX": "0x11"}, "memory": []}
    }

Os valores e endereços devem corresponder à instrução testada. O suporte de instruções
vetoriais depende da versão de Unicorn. Falhas de emulação retornam código 2.
O script não executa automaticamente o C++ gerado.

## Testes

    python -m unittest discover -s tools/tests -v

## Ligacao de modulos

Para inspecionar candidatos e ligar um PRX fornecido explicitamente,

    ps4recomp --module-report <eboot.elf> <modulo.prx>
    ps4recomp <eboot.elf> --module <modulo.prx> -o <build> --name <App>

O PRX e carregado na imagem gerada. Imports de outros modulos continuam
dependendo do HLE. A ligacao estatica ainda nao substitui o ciclo dinamico
de carregamento e descarregamento de modulos.

## Consultas rápidas do projeto

```text
python tools/ynix_query.py paths
python tools/ynix_query.py status limbo
python tools/ynix_query.py inspect limbo 0x1bb133 --lines 32
python tools/ynix_query.py function limbo 0x1baf20 --lines 80
python tools/ynix_query.py run limbo --seconds 15
python tools/list_imports.py --platform ps5 --contains cJ2Y4E-t258
python tools/ynix_query.py search "guard_acquire" --area source --limit 10
python tools/ynix_query.py search "Meta 246" --area docs
python tools/ynix_query.py function ps4 0x82dfd0 --lines 40
python tools/ynix_query.py edges ps5 0x10
python tools/ynix_query.py inspect ps4 0xacd733 --lines 32
```

As consultas usam caminhos conhecidos e limitam a saída. O índice de funções
é armazenado em build/ynix_function_index.json e invalidado quando as partes
ativas mudam. Partes antigas fora do CMake são ignoradas. A busca de função
aceita o endereço inicial exato. A consulta edges mostra saltos para trás e
opcodes não reconhecidos no código gerado.

### Builds e execução

```text
python tools/ynix_query.py build both --generate --jobs 3
python tools/ynix_query.py build limbo --generate --seed 0x192d00 --jobs 2
python tools/ynix_query.py build ps4
python tools/ynix_query.py run both --seconds 90
python tools/ynix_query.py status both
python tools/ynix_query.py sample ps5 --seconds 3
python tools/ynix_query.py function ps4 0x82dfd0 --from-address 0x82f076 --to-address 0x82f0ee --summary
python tools/ynix_query.py relocations limbo 0x515260
```

O alvo `ps4` neste conjunto de comandos é Vampire Survivors (`CUSA47783`). Use
`limbo` para `CUSA01664`; `both` continua selecionando apenas `ps4` e `ps5`.
O build Limbo usa o CMake em `games/build/standalone/Limbo/build` e `run limbo`
executa o binário com o diretório de assets do Limbo como working directory.
Como `work/limbo/eboot.bin` é SELF, `inspect limbo` mostra as instruções do C++
gerado em vez de tentar ler o arquivo como ELF plano.

Builds usam apenas cmake-mingw e sobrescrevem build.log de cada jogo. Quando
`both` é selecionado, geração e compilação de cada jogo ocorrem em sequência;
o script mantém apenas um build de jogo ativo por vez. `--jobs` controla os
compiladores dentro desse único build.
Seeds do Limbo em `tools/seeds/limbo.txt` entram automaticamente em toda
regeneração. Seeds extras repetidas podem ser passadas com `--seed 0x...`; a
opção requer `--generate` e valores duplicados do manifesto são enviados uma vez.
A publicação antecipada de globals em construtores reentrantes é declarada em
`tools/seeds/limbo_early_publications.txt` como `callsite target global reg` em
hexadecimal. Cada linha vira uma opção `--publish-before-call` na geração; a
regra só é aplicada quando callsite e destino correspondem ao binário.
Chamadas cujo construtor precisa executar após essa publicação ficam em
`tools/seeds/limbo_call_moves.txt` como `callsite_original alvo callsite_destino`.
A chamada original é omitida e executada uma vez no ponto de destino, preservando
o contexto de registradores do jogo.
A geração usa automaticamente o ELF e o PRX de referência de cada plataforma.
A execução limita o tempo e encerra somente os processos iniciados pela ferramenta.
O código 124 indica que o processo continuava ativo no limite de tempo.
Isso não comprova que o jogo esteja jogável. A geração é opcional.
O comando `sample` inicia o jogo por alguns segundos e tenta capturar uma pilha
com GDB sem anexar a processos que já estavam em execução.

```text
python tools/ynix_query.py trace both
python tools/ynix_query.py trace limbo --details
```

O rastreamento usa GDB e mostra até 12 quadros ao lançar uma exceção.
No alvo Limbo, o script GDB é passado por caminho relativo e o executável é
aberto com caminho citado, para suportar raízes do projeto com espaços. Se o
GDB falhar, a consulta retorna código diferente de zero.

## Limpeza dos artefatos antigos do Limbo

O script `tools/cleanup_limbo_builds.ps1` compara os arquivos gerados com a
lista ativa em `games/build/standalone/Limbo/CMakeLists.txt`. Remove somente
partes `.cpp` e objetos não usados, além de executáveis Limbo fora da saída
canônica. Ele interrompe a limpeza se encontrar build/runtime ativo e preserva
`games/build/standalone/Limbo/build/Limbo.exe` e seus logs. O atalho
`Ynix_Limpar_Builds_Antigas.bat` na Área de Trabalho executa esse script.
