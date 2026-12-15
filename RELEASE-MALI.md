# Publicação de atualizações Mali

1. Verifique o APK assinado pelo mantenedor, o certificado da versão anterior, o pacote com.swap2maliv1, o versionCode crescente e a versão numérica correspondente à tag.
2. Anexe o APK recebido sem modificar a assinatura. Mantenha a chave privada e a senha fora do repositório.
3. Anexe na mesma release o ZIP das ferramentas de overlays compatíveis, mesmo quando não tiveram alterações. Inclua gerador, manifesto, perfis, instruções e SHA-256. Exclua os arquivos do jogo. Para a G35R1 use Mali35-Overlay-Tools.zip.
4. Informe nas notas se a instalação antiga pode ser reutilizada e como verificar o conteúdo. Deixe os dois links no topo do README.
5. Confira os dois downloads e compare os hashes publicados pelo GitHub com os locais. O atualizador interno instala o APK. O ZIP é baixado separadamente.
