# Status — Meta 464

## Estado: Concluída (100%)

- [x] Confirmar chamada vtable em `0x2E3225`, slot `+0x18` de `0x50ED30`, alvo `0x2E3670`.
- [x] Confirmar prólogo em `0x2E3670` e 618 instruções decodificáveis pelo preflight.
- [x] Adicionar a seed `0x2E3670` sem duplicar funções existentes.
- [x] CTest passou 6/6 e tools passou 14/14.
- [x] Regenerar e compilar a build canônica com código 0.
- [x] Executar o runtime e confirmar avanço além de `0x2E3225`.
- [x] Atualizar documentação e criar a Meta 465 antes de publicar.

## Resultado medido

- `0x2E3670` foi registrado no `SyncManager`; a chamada em `0x2E3225` passou.
- O runtime agora para em `guest_pc=0x2E3C76`, com chamada vtable sem alvo registrado `0x386F70`, vtable `0x50F110`, slot `+0x8`.
- Ainda sem submit GNM, flip ou primeiro frame confirmado.
