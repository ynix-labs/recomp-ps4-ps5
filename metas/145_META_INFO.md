# Meta 145 — HLE UTC `gmtime`

## Objetivo
Implementar e resolver `gmtime` (`1mecP7RgI2A`) retornando uma estrutura `tm` compatível em memória guest.

## Escopo
1. Converter `time_t` guest para UTC e gravar os nove campos C `tm` no guest.
2. Mapear NID e testar epoch conhecida e ponteiros inválidos/nulos.
3. Fazer build completo, rodar `ctest` e medir NIDs PS5.
