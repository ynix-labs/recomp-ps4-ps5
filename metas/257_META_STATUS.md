# Status — Meta 257

## Estado: Concluída (100%)

### PS4

- [x] Identificado `WslcK1FQcGI` como `libkernel::sceKernelIsNeoMode` e associado ao módulo `libkernel`.
- [x] Adicionado o handler de modo base PS4 e teste de resolução/retorno.
- [x] `list_imports.py --platform ps4 --contains WslcK1FQcGI`: `mapped=1`.
- [x] PS4 regenerado, compilado e executado; ultrapassou o import em `0x1C60DB8`.
- [x] Novo bloqueio observado: leitura de 4 bytes em `0xffffffffffffff8d`, caller host RVA `0x29DFB1`, dentro de `sub_127ae70` após `sub_7a1c40` retornar nulo. Encaminhado à Meta 258.

### PS5

- [x] Identificado `cmp dword ptr [rip+disp32], imm8` sem `REX.W` em `0x7C4345`; o parser anterior perdia o alinhamento do fluxo.
- [x] Lifter/emissor agora decodificam e emitem a comparação de 32 bits; teste confirma destino, tamanho e flags de 32 bits.
- [x] PS5 regenerado e compilado; CTest aprovado antes do build.
- [x] A leitura inválida anterior em `0xffffffffd3ae5aa0` não se repetiu. O runtime avançou para uma escrita inválida em `0xffffffff2c4800c8` dentro de `sub_7c3f20`, encaminhada à Meta 258.

### Validação

- [x] Build principal concluído.
- [x] CTest: 6/6 aprovado.
- [x] PS4 e PS5 regenerados, compilados e executados sequencialmente nos diretórios `work/PS4/.../build` e `work/PS5/.../build` existentes.
- [x] Medição PS4: 13.239 funções; 43.610 instruções desconhecidas; 220/830 imports resolvidos.
- [x] Medição PS5: 20.480 funções; 167.101 instruções desconhecidas; 219/664 imports resolvidos.
