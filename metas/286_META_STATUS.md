# Status — Meta 286

## Estado: Concluída

## Checklist
- [x] Confirmar que todos os destinos indiretos observados estão registrados: zero pendentes.
- [x] Registrar a falha atual em `0x362D40`, leitura de `0x4800044889E8C030`.
- [x] Capturar os registradores guest no caminho efetivo de `sub_362C60`.
- [x] Confirmar que `SUB EAX, ESI` sem flags incorretas desviava o `JGE` e introduzia o endereço inválido.
- [x] Corrigir `SubRegReg` para largura de 32/64 bits e atualizar `CF/ZF/SF/OF/PF`; adicionar teste direcionado.
- [x] CTest completo passou: 6/6.
- [x] Regenerar e executar Limbo: passou de `0x362D40`; próximo bloqueio `nsYoNRywwNg#n#l` em `0x510FD8`.
- [x] Registrar o estado após tratar o próximo import: o runtime passou `0x362D40`, `scePthreadAttrInit` e `scePthreadAttrSetstacksize`; o próximo bloqueio é `DzES9hQF4f4` em `0x510FF0`.
- [x] Atualizar documentação e publicar no GitHub.

## Resultado atual
A correção de largura e flags de `SUB EAX, ESI` removeu a origem do ponteiro inválido em `0x362D40`. A execução avançou para imports de atributos pthread, registrados nas Metas 287–289; ainda não há janela nem primeiro frame.
