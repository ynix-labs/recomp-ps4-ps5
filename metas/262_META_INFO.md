# Meta 262 — XOR registrador/imediato no início do Limbo

## Objetivo
Implementar e testar a forma x86-64 `XOR r/m32, imm8` usada no início real do Limbo (`83 F2 20` em `0x19925B`) e recompilar o executável para medir se a inicialização avança.

## Escopo técnico
- Decodificar o grupo `0x83 /6` com ModRM de registrador, preservando extensão do imediato e largura do operando.
- Emitir XOR e atualizar ZF, SF, CF, OF e PF conforme o resultado.
- Adicionar teste direcionado para os bytes reproduzidos do SELF.
- Compilar, executar `ctest`, recompilar o Limbo e registrar a próxima falha real ou o primeiro frame.

## Critério de conclusão
O teste direcionado e as seis suítes passam, o Limbo recompila, e uma execução confirma que essa instrução não causa mais corrupção de fluxo. Se surgir outra falha, registrá-la como próximo gargalo com endereço e evidência.
