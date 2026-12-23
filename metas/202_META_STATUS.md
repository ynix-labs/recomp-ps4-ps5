# Status — Meta 202

## Estado: Concluída (100%)

- [x] Decodificar MOVZX byte e palavra relativos a RIP.
- [x] Testar endereços e emissão.
- [x] Validar ctest 5/5 e builds PS4 e PS5.
- [x] Executar os dois binários reais.

## Resultados

- Coverage PS4 95,1237%, 178/830 NIDs. PS5 95,2892%, 185/664 NIDs.
- PS4 encerra com código 1 após chamadas indiretas não registradas.
- PS5 permaneceu ativo por 15 segundos com uso de CPU e sem saída. O processo de teste foi encerrado após o limite. A execução estável ainda não foi comprovada.
