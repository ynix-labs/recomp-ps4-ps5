# Status — Meta 249

## Estado: Em andamento

O linker mantém o filtro pelo nome da biblioteca quando a tabela de nomes está disponível. No PS5, o ELF tinha contexto de importação, mas não a tabela de nomes. A ligação explícita agora aceita o NID único no PRX fornecido. Um teste de regressão cobre o caso.

O PRX de PS4 ligou 26 imports. O PRX de PS5 ligou os NIDs compatíveis. CTest passou em 6/6, gatekeeper aprovado com cobertura de 97,7163% no PS4 e 95,5567% no PS5, e os dois jogos foram gerados e compilados.

Na execução limitada a 30 segundos, PS4 permaneceu ativo até o limite (código 124). PS5 ultrapassou o import `cJ2Y4E-t258#A#B` e encerrou depois por leitura fora da memória mapeada em `sub_2c46050`, chamada durante o startup do PRX. O PS4 foi amostrado em `sub_c7d1f0` dentro de `MemorySpace::read_bytes`, sem exceção registrada. A Meta 250 vai inspecionar esses caminhos e corrigir uma falha verificável de cada plataforma.
