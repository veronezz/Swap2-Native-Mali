# G35R1 · Fontes da migração

A revisão altera o atualizador de releases e a versão no manifesto. O binário de entrada é a G35 assinada pelo mantenedor. Extraia classes.dex da G35 para main.dex nesta pasta e execute `bash reconstruir.sh` com OpenJDK, curl e Python 3. Isso gera new.dex e main.delta. Depois execute `python migrar.py /caminho/Swap2-Mali-G35.apk` no Termux do mantenedor, com apksigner disponível. A chave privada fica apenas no aparelho. O script confere o certificado público e as somas do DEX. O build padrão da raiz ainda não reproduz o APK Mali completo.

[Histórico e limitações](../mali-g35/CHANGELOG.md) · [Overlays locais](../mali-g35/OVERLAYS.md)
