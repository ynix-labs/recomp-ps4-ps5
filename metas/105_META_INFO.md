# Meta 105 — `CMP [RIP+disp32], imm8` (`REX.W + 0x83 /7`)

## Objetivo
Lifter `CMP qword ptr [RIP+disp32], imm8` para cobrir a forma `48 83 /7` que domina os desconhecidos após REX.W (217 candidatos observados na Meta 104).

## Escopo
1. Decodificar corretamente ModRM `mod=00, r/m=101` e calcular endereço efetivo RIP-relative.
2. Emitir comparação sem escrever memória e atualizar flags de comparação.
3. Testar alvo/flags emitidas, rodar `ctest` e medir novamente o ELF PS5.
