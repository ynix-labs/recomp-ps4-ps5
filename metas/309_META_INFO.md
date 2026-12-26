# Meta 309 — Corrigir o trace do Limbo em caminhos com espaços

## Objetivo
Fazer `python tools/ynix_query.py trace limbo` abrir o executável e o script GDB usando o caminho real do projeto, mesmo quando a raiz contém espaços, e reportar falha do GDB sem retornar sucesso.

## Evidência atual
- `python tools/ynix_query.py trace limbo` falhou ao interpretar `V:\Projetos\C++\Ynix Recomp PS4\build\PS4buildtmp...gdb` e `V:\Projetos\C++\Ynix Recomp PS4` como comandos separados.
- A ferramenta terminou com código 0 apesar das mensagens `Recomp: No such file or directory` e `warning: V:\Projetos\C++: No such file or directory`.
- O rastreamento manual em GDB funciona quando o script usa caminhos corretamente citados e o diretório de trabalho do Limbo.
- A falha impede usar a consulta curta existente para obter a pilha do erro de inicialização do Limbo.
- Corrigida a chamada de GDB para passar o script temporário como caminho relativo com `/`, mantendo `cwd` no diretório do Limbo; o caminho do executável permanece citado dentro do script.
- `python tools/ynix_query.py trace limbo` concluiu com código 0 e imprimiu uma pilha GDB real. A primeira exceção observada nessa captura foi uma escrita inválida em `sub_199180`, chamada por `sub_193770`.
- Os testes de ferramentas passaram 10/10 e CTest passou 6/6.

## Escopo
Corrigir o caminho do script temporário e o diretório de trabalho na execução do GDB do alvo `limbo`; propagar falha de execução do GDB à CLI. Adicionar testes unitários para a montagem dos argumentos e para o código de saída. Manter o fluxo PS4/PS5 atual.

## Critérios de conclusão
- Caminhos com espaços são passados sem divisão ou remoção de barras.
- O GDB abre o script temporário e o `Limbo.exe` no diretório de jogo.
- Falhas do GDB produzem diagnóstico e código de saída diferente de zero.
- Testes de ferramentas e CTest passam; `trace limbo` não mostra erro de caminho.
- Meta concluída e documentação publicada no GitHub.
