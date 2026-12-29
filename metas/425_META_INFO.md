# Meta 425 — Decodificar `VPUNPCKHDQ` em `0x37A24C` no Limbo

## Objetivo

Implementar a decodificação e emissão de `VPUNPCKHDQ` (`VEX.128.66.0F 6A /r`) observada no caminho de inicialização do Limbo, cobrindo ModRM register/memória, preservando a semântica XMM de 128 bits e zerando a metade alta YMM.

## Evidências

- A Meta 424 adiciona `0x37A1F0` como destino da chamada vtable em `0x2166FB`.
- O preflight do alvo identifica bytes `C5 C1 6A C6` em `0x37A24C`; o C++ gerado marca esse endereço como opcode não tratado e perde o alinhamento das instruções seguintes.
- O lifter já implementa `VPUNPCKLDQ` (`0x62`) pelo caminho `VexUnpackLowDword`, mas não a variante de alta (`0x6A`).

## Critérios

- Adicionar um caso de instrução explícito para `VPUNPCKHDQ` com operandos XMM e memória/register conforme ModRM.
- Emitir lanes alternadas dword dos dois operandos e zerar a metade alta YMM por semântica VEX.128.
- Adicionar teste unitário cobrindo decode e resultado emitido, passar CTest e regenerar/compilar a build canônica.
- Executar Limbo e registrar o próximo bloqueio ou evidência real de submit/flip; atualizar documentação e publicar a meta no GitHub.

## Limite

O runtime corrente ainda está bloqueado na Meta 424 porque uma instância anterior de `Limbo.exe` mantém o arquivo canônico aberto; a nova instrução só pode ser medida no executável regenerado depois que o link puder substituir esse arquivo.
