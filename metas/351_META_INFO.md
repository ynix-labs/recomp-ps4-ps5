# Meta 351 — Preservar exports de PRX vinculado na emissão HLE

## Objetivo

Evitar que o emissor converta um export definido de um PRX estaticamente vinculado em uma chamada HLE pelo mesmo NID.

## Evidência

- O `libc.prx` do Limbo exporta `sqWytnhYdEg#o#n` (`std::ios_base::Init::Init`) e o módulo é vinculado com sucesso.
- O export é acrescentado como símbolo definido, mas `CppEmitter` consulta o `NidResolver` para todos os símbolos, inclusive definidos. Isso pode substituir o destino recompilado pelo stub `scec_ios_base_init`.
- A execução ainda registra 500 chamadas ao stub e falha na reentrada em `0x318c5`; o vínculo atual não comprovou execução do construtor de `libc.prx`.

## Escopo

Corrigir a seleção de destinos HLE para aplicar o `NidResolver` apenas a símbolos importados. Adicionar um teste que distingue um export definido com NID conhecido de um import HLE. Regenerar e compilar o Limbo, executar CTest e verificar no log se o construtor passa a vir do módulo vinculado.

## Critérios de conclusão

- Símbolo definido de módulo vinculado não é mapeado para HLE por coincidência de NID.
- Símbolos importados continuam resolvendo para HLE quando não foram vinculados.
- Testes, build e execução do Limbo validam o comportamento.
- A meta e a documentação registram resultado real; não declarar primeiro frame sem observação direta.
