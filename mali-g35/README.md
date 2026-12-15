# Swap2 Native · Mali G35

Experimental Android ARM64 development snapshot. Based on [Swap2-Native](https://github.com/mamcjr/Swap2-Native). This directory documents the Mali port separately from the upstream launcher. Work in progress. Android distribution is GPL-3.0-or-later as a whole. Retain the upstream NOTICE, third-party notices, Android notice and MIT attribution.

[Histórico em português e medições](CHANGELOG.md)

[Guia de overlays e verificação local](OVERLAYS.md)

## Estrutura

- src/dm contém a cópia de trabalho do host, NVN, texturas e Vulkan com os ajustes até a G35. src/android/host contém a configuração do núcleo.
- ui guarda os fontes auxiliares Java e a integração com a interface G34. A atividade de cache fica no mesmo aplicativo. O empacotamento privado por diferença de DEX foi excluído.
- patch35.py é a transformação da G34R1 para a G35. Já foi aplicada em src. Execute apenas numa cópia da base G34R1 sem a transformação.
- test35.py testa a prioridade de registros existentes, o filtro de título, a precedência de variáveis e a composição de caminhos. Na pasta mali-g35 use python3 test35.py com GCC ou Clang.
- overlay35.py e overlay35.json verificam e unem arquivos locais conhecidos com python3 overlay35.py /caminho/Download. A primeira ocorrência vence. Não há conteúdo do jogo no repositório.

## Integração

O identificador 3f2030e78b9a do APK de teste não foi resolvido no repositório público. O snapshot fica separado para revisão. O launcher da raiz consulta as releases deste fork. Os ajustes nativos G35 ainda são separados. Não há APK Mali autônomo neste diretório. Para integrar, compare as árvores dm e android/host com a revisão do fork, mantendo as dependências e ferramentas originais. Revise os pontos de entrada Java com o launcher equivalente. O perfil nativo exige o pacote com.swap2maliv1 e o título 0400486024DEC000 em DM_TEMP. A assinatura é local.

Para a referência de teste mantenha o driver e as opções gráficas constantes. Use G35-A.txt. B testa espera de 12 partes em vez de 8. C mantém 8 e altera a classificação de imagens para descarte no nível intermediário. Não combine B e C na primeira comparação. Não há ganho confirmado em hardware.
