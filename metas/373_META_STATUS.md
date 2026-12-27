# Status — Meta 373

## Estado: Concluída (100%)

- [x] Meta criada a partir do bloqueio observado em `0x6285F8`.
- [x] Resolver `OMDRKKAZ8I4` como `sceKernelDebugRaiseException`.
- [x] Handler registra o código e retorna `rax=0`, conforme o fluxo guest não fatal observado.
- [x] CTest passou 6/6; build canônica do Limbo terminou com código 0.
- [x] Runtime ultrapassou o import e revelou a falha de leitura em `0x5D614C`; Meta 374 aberta.

## Medição inicial

- Cobertura do ELF: 609.291/611.745 instruções decodificadas (99,5989%); 10.662 funções.
- CTest: 6/6 aprovados.
- Build canônica: código 0.
- Runtime sem frame: passou por `0x5BE6A0` e pelo import `OMDRKKAZ8I4#A#B` duas vezes; parou em leitura de 4 bytes em `0xFFFFFFFFC8642EA0`, `guest_pc=0x5D614C`.
