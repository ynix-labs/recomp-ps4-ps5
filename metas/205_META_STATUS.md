# Status — Meta 205

## Estado: Concluída (100%)

- [x] Decodificar VMOVLPS relativo a RIP.
- [x] Testar endereço e gravação de oito bytes.
- [x] Validar ctest 5/5 e builds PS4 e PS5.
- [x] Executar ambos os jogos.

## Resultados

- Coverage PS4 95,1237%, 178/830 NIDs. PS5 95,2905%, 185/664 NIDs.
- PS4 ainda encerra com código 1.
- PS5 avançou além do erro de argv e agora tenta ler um endereço negativo durante a inicialização em sub_10.
