# ARK-360

Projeto independente de sobrevivência 3D inspirado em jogos de exploração com dinossauros, desenvolvido para Xbox 360 desbloqueado (RGH/JTAG).

> **Estado atual:** cenário de ilha 3D procedural em evolução: terreno 32×32 com relevo e cores por altitude, plano de água, árvores low-poly, pedras facetadas e tufos de vegetação. O cenário usa uma malha combinada e câmera giratória pelo analógico esquerdo. Inclui personagem jogável, cinco modos de câmera (terceira pessoa padrão/próxima/distante, aérea e primeira pessoa), colisões simples e sistema inicial de sobrevivência; também não é um port do ARK: Survival Evolved nem um pacote GOD/XBLA.

## Plataforma e tecnologia

- Alvo: Xbox 360 com RGH/JTAG.
- Primeira entrega técnica: executável homebrew `.xex`.
- SDK: [XSDK](https://github.com/xenosworks/xsdk), um SDK comunitário de código aberto para títulos homebrew no Xbox 360.
- Linguagem inicial: C.
- Build: CMake + Ninja + toolchain PowerPC do XSDK.

O XSDK gera títulos `.xex` não assinados para consoles RGH/JTAG. Não funciona em Xbox 360 original/bloqueado.

## Plano de desenvolvimento

1. **Bootstrap:** concluído; iniciar o título, abrir vídeo e ler o controle.
2. **Prova 3D:** concluída; cubo texturizado validou o pipeline gráfico.
3. **Terreno da ilha:** primeira versão implementada; grade 32×32 com relevo procedural e cores por altitude.
4. **Cenário:** primeira composição implementada com água, árvores low-poly, pedras e vegetação baixa; ainda faltam iluminação, materiais melhores e colisões.
5. **Personagem e câmera:** personagem jogável com cinco modos selecionáveis: terceira pessoa padrão, terceira pessoa próxima, terceira pessoa distante, câmera aérea e primeira pessoa. Use o direcional para cima/baixo para alternar; o analógico direito continua controlando a rotação nos modos orbitais.
6. **T-Rex:** adicionar modelo 3D próprio, esqueleto, animações e comportamento básico.
7. **Sobrevivência:** vida, fome, sede e energia (100 pontos cada); fome e sede diminuem gradualmente, inanição/desidratação causam dano, energia diminui durante movimento e recupera em repouso. X coleta madeira/pedra/fibra/frutas; Y consome frutas; B permite beber água na costa. HUD com barras de vida/fome/sede/energia e inventário visual de quatro recursos. START abre/fecha o painel expandido; as setas esquerda/direita selecionam um dos quatro recursos. A interface e o equilíbrio ainda precisam de validação no console real.
8. **Otimização e empacotamento:** testes no console real e avaliação de formatos de distribuição.

## Compilar

Consulte [XSDK Getting Started](https://github.com/xenosworks/xsdk/blob/main/docs/GETTING_STARTED.md) para instalar o ambiente Linux/WSL, compilar a toolchain e o SDK.

Com o XSDK já compilado:

```sh
cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$HOME/xsdk/cmake/xsdk.cmake" \
  -DXSDK_TOOLCHAIN="$HOME/xsdk-gcc" \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
```

O primeiro executável será gerado em `build/ark360.xex`.

## Teste no console

Copie o arquivo `.xex` para uma pasta no HDD do Xbox 360 e inicie-o pelo Aurora ou outro dashboard compatível. O teste no console real é obrigatório; emuladores são apenas uma verificação preliminar.

## Distribuição

O alvo inicial é `.xex`. GOD/XBLA não é apenas uma extensão de arquivo: exige empacotamento e metadados próprios. Essa etapa será avaliada depois que o executável funcionar no console.

## Propriedade intelectual

Este é um projeto independente. Não inclui código, mapas, modelos, texturas, áudio ou outros arquivos proprietários de ARK. Os nomes e marcas de terceiros pertencem aos respectivos titulares.

## Sistemas adaptados do protótipo Survival360

O código C# do arquivo Survival360 não é compatível diretamente com o executável C/XSDK. Seus sistemas estão sendo reimplementados em C portátil, sem substituir a ilha ou os controles existentes.

- Núcleo de sobrevivência: vida, fome, sede, energia e relógio de dia/noite.
- Inventário com 30 espaços, incluindo 10 posições de hotbar.
- 11 receitas com restrições por estação: mão, bancada e fornalha.
- Ruído procedural determinístico em múltiplas oitavas para terreno.
- Raycast voxel DDA e requisito de ferramenta por dureza do bloco.
- Estruturas de capivara, raptor e raptor alfa, com progresso inicial de domesticação.
- Save versionado do estado e compressão RLE para dados de mundo.

Esta primeira integração adiciona o núcleo lógico e verificações automáticas ao executável. A ligação aos comandos e à interface do jogo (minerar, construir, fabricar, domar e salvar no armazenamento do console), assim como geração voxel completa, IA e renderização por chunks, continuará em etapas separadas e precisará de validação no Xbox 360.

## T-Rex 3D animado (primeira versão)

Foi adicionado `tools/blender/create_trex.py`, um gerador de modelo 3D articulado para Blender. Ele cria um T-Rex low-poly com rig e quatro ações separadas: `TREX_WALK`, `TREX_RUN`, `TREX_ROAR` e `TREX_ATTACK`.

### Gerar os arquivos 3D
1. Abra o Blender 3.x ou 4.x.
2. Execute o script `tools/blender/create_trex.py` pelo menu Scripting, ou no terminal: `blender --background --python tools/blender/create_trex.py`.
3. O script salva `ARK360_TREX.blend` e `ARK360_TREX.fbx` na pasta de trabalho do Blender.

O FBX é um arquivo intermediário de criação, não um asset que o XEX atual carrega diretamente. O próximo passo técnico é converter malha, materiais, pesos e animações para um formato binário leve compatível com o renderizador do ARK-360. A imagem enviada serve como referência visual; o gerador cria uma primeira versão low-poly articulada, ainda não uma reprodução fotorealista da imagem.
