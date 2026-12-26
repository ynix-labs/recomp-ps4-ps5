# Status — Meta 299

## Estado: Concluída (100%)

## Checklist
- [x] Capturar o novo estado após resolver `ldiv`.
- [x] Localizar a leitura inválida na chamada indireta de `0x3bfc0`.
- [x] Confirmar a chamada indireta em `0x3bfc0` e inspecionar os destinos candidatos pelo preflight.
- [x] Semear os destinos decodificáveis; destinos sem registro caíram de 48 para 34.
- [x] A falha em `0x3bfc0` desapareceu. O novo erro é leitura inválida em `guest_pc=0x1a62fd`, dentro do alvo `0x1a62f0`.
- [x] Atualizar a documentação e abrir a Meta 300.
