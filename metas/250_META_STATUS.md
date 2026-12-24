# Status — Meta 250

## Estado: Em andamento

No PS5, a resolução do import `cJ2Y4E-t258#A#B` avançou para uma leitura inválida durante `sub_2c46050`, chamada a partir do startup `sub_2550000` do PRX ligado. A função contém bytes ainda classificados como `db` em vários offsets.

No PS4, a amostragem encontrou `sub_c7d1f0` executando `MemorySpace::read_bytes`. A execução limitada anterior não registrou exceção. O próximo passo é distinguir acessos válidos do primeiro erro reproduzível.
