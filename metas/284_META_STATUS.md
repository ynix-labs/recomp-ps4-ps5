# Status — Meta 284

## Estado: Concluída (100%)

## Checklist
- [x] Registrar os alvos indiretos `0x1B7CA0` e `0x2E7B20`.
- [x] Registrar a leitura inválida em `0x2486C1` do endereço `0xB060C367`.
- [x] Confirmar que `D0OdFMjp46I` é `sceKernelCreateEqueue` e adicionar o mapeamento PS4.
- [x] Adicionar handler mínimo e testes do NID e do handle de saída.
- [x] Executar CTest: 6/6 suítes passaram.
- [x] Confirmar que `HXzjK9yI30k` é `sceVideoOutAddFlipEvent` e adicionar o mapeamento PS4.
- [x] Adicionar handler de sucesso e teste do retorno.
- [x] Confirmar que `i6-sR91Wt-4` é `sceVideoOutSetBufferAttribute`; adicionar mapeamento, gravar os campos da estrutura e testar o layout.
- [x] Reexecutar CTest: 6/6 suítes passaram.
- [x] Confirmar que Limbo chama `sceVideoOutAddFlipEvent`; HLE=502, syscalls desconhecidas=0.
- [x] Gerar e executar `0x2EA400`; registrar os oito destinos vtable e o import de atributo de vídeo.
- [x] Confirmar que Limbo chama `sceVideoOutSetBufferAttribute`; HLE=503.
- [x] Registrar quatro destinos vtable adicionais: `0x1BEC10`, `0x1B79E0`, `0x1A78C0` e `0x1BBB30`.
- [x] Registrar os destinos adicionais `0x1A8D50`, `0x1B9E00` e `0x1BEC78`.
- [x] Confirmar que os destinos vtable anteriores deixaram de gerar avisos; registrar novo salto para `0x2134C1`.
- [x] Registrar leitura inválida em `0x2257E2` após salto ignorado.
- [x] Gerar `0x2134C1`; registrar próximo salto para `0x21352F`.
- [x] Gerar `0x21352F`; registrar próximo salto para `0x21334C`.
- [x] Regenerar Limbo incluindo `0x21334C`; runtime confirmou zero alvos indiretos sem registro na etapa seguinte.
- [x] Confirmar o próximo bloqueio: `0x2257E2` após bytes `0D 00 40 92 00` em `0x2257BF`.
- [x] Registrar em Meta 285 a correção do encoding `OR EAX, imm32`; CTest passou 6/6 e o Limbo passou desse endereço.
- [x] Gerar os destinos `0x2E7830` e `0x1BA0C0`; o runtime avançou e revelou `0x2134EF`, `0x213B2C`, `0x1B9E50` e `0x1B9DC0`.
- [x] Gerar `0x2134EF`, `0x213B2C`, `0x1B9E50` e `0x1B9DC0`; novo resultado revelou `0x21330E` e `0x2E79C0`.
- [x] Gerar `0x21330E` e `0x2E79C0`; runtime confirmou zero alvos indiretos sem registro.
- [x] Consolidar execução: HLE=503, syscalls desconhecidas=0; a leitura inválida permanece em `0x362D40` e segue para a Meta 286.
- [x] Publicar documentação e código no GitHub.

## Resultado atual
Os imports PS4 de equeue e vídeo foram chamados pelo Limbo; syscalls desconhecidas e alvos indiretos sem registro ficaram em zero. O destino de `OR EAX, imm32` está corrigido. A leitura inválida em `0x362D40` segue para a Meta 286.
- [ ] Publicar a documentação e o código no GitHub.
