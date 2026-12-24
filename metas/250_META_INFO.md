# Meta 250 — Startup do PRX e acesso à memória

- PS5: investigar a falha de leitura em `sub_2c46050` após a ligação do PRX e corrigir a tradução ou estado de chamada que leva ao endereço inválido.
- PS4: inspecionar o caminho ativo em `sub_c7d1f0`, validar os acessos de memória observados e corrigir a primeira falha concreta se houver uma.
- Repetir CTest, gate, geração, compilação e execução limitada nos dois alvos.
