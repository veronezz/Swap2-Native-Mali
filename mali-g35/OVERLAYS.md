# Overlays locais · G35

Para Ocarina of Time, atualização 131072. O gerador usa as pastas locais de testes ou o arquivo Overlays.zip já existente. Ele não extrai modificações diretamente do jogo original. O projeto não distribui as texturas.

## Termux

Extraia o pacote do gerador e abra a pasta com overlay35.py e overlay35.json. Para conferir uma pasta Mali35 já instalada, rode:

```sh
python overlay35.py --verificar
```

Para gerar a pasta a partir dos diretórios abaixo, em Download, rode `python overlay35.py`. Para usar o arquivo de testes com a mesma estrutura, rode `python overlay35.py --zip /sdcard/Download/Overlays.zip`. Escolha uma origem. Arquivos divergentes interrompem o processo. Mova manualmente uma pasta Mali35 inválida para fora do caminho se precisar preservá-la e reconstruir.

| Prioridade | Pasta em Download | Entradas | Usadas |
|---|---|---:|---:|
| 1 | Zelda_A7/romfs | 201 | 201 |
| 2 | Zelda_A6/folhas/romfs | 12 | 12 |
| 3 | Zelda_A4_512/romfs | 273 | 72 |
| 4 | Zelda_Low_RAM_Overlay_A1/A1_StaticShadow_2048/romfs | 1 | 1 |
| 5 | Zelda_Low_RAM_Overlay_A3_Beta1/romfs | 50 | 0 |

O primeiro arquivo encontrado vence. A7 substitui 201 caminhos de A4 e as camadas anteriores cobrem os 50 de A3 Beta1. Os 251 conflitos têm bytes diferentes. Das 537 entradas originais (101.511.139 bytes), 286 são efetivas (53.546.647 bytes sem compactação). A3 Beta1 é dispensável. A6/luz e A9/SemNPC ficam de fora.

## No app

Mantenha a cena de 720p ativada. A camada scene_720p pertence ao aplicativo e continua em último lugar. Remova o DM_ROMFS_OVERLAY antigo das variáveis e escolha um perfil completo. O perfil B testado usa:

```
DM_VK_PSO_ASYNC=0
DM_VK_NDSR=bilinear
DM_VK_MALI_PART_WAIT=12
```

O app procura Download/Mali35/romfs e Download/Mali35/ok35. O registro MALI-G35 com merged=1 indica que o caminho foi incluído. A verificação de conteúdo é feita pelo script. O perfil A retorna ao intervalo 8. O teste B não comprovou aumento de desempenho.
