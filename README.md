# ARK-360

Projeto independente de sobrevivência 3D inspirado em jogos de exploração com dinossauros, desenvolvido para Xbox 360 desbloqueado (RGH/JTAG).

> **Estado atual:** jogo jogável, testado no console real. Ilha 3D procedural com mapa infinito por chunks, sobrevivente em terceira pessoa, sobrevivência (vida, fome e sede), coleta, inventário, HUD, fabricação, T-Rex com comportamento e animação, iluminação, save em HDD e áudio. Não é um port do ARK: Survival Evolved nem um pacote GOD/XBLA.

## O que já funciona

Tudo abaixo foi compilado localmente com os mesmos comandos do CI e testado no Xbox 360 pelo desenvolvedor, via USB:

- **Núcleo jogável:** movimento com delta time, magnitude do analógico preservada, colisão circular com árvores, pedras e T-Rex.
- **Sobrevivência:** vida, fome e sede (começam em 100); fome e sede vazias drenam a vida; morte e respawn no ponto inicial, com o inventário mantido.
- **Coleta e inventário:** botão A perto de árvores (+2 madeira), pedras (+2 pedra) e vegetação (+3 fibra); inventário fixo de 10 slots com empilhamento.
- **HUD e fabricação:** barras de vida, fome e sede e contadores de materiais; 4 receitas (machado, lança, fogueira, tocha), fabricadas no menu.
- **T-Rex:** máquina de estados (parado → patrulha → perseguição → retorno), animação procedural (pernas, cauda, mandíbula), dano de contato (20 de vida, 1,5 s de recarga). Fugir funciona: ele persegue a 4,2 u/s e o jogador corre a 5,1 u/s.
- **Iluminação:** luz direcional com normais por vértice.
- **Save:** salva com Start no HDD (`save:/ark360.sav`, 108 bytes) e carrega automaticamente ao abrir.
- **Áudio:** 4 bipes gerados por código (coleta, fabricação, dano e morte).
- **Mapa infinito:** o mundo é gerado em chunks 3x3 ao redor do jogador, com ilhas repetidas a cada 48 unidades e oceano entre elas; não há mais a parede de ±10. O T-Rex fica na ilha inicial.

## Controles

- Analógico esquerdo: mover (relativo à câmera).
- Analógico direito: girar a câmera em terceira pessoa.
- A: coletar (perto de árvore, pedra ou vegetação) / fabricar (com o menu aberto).
- Y: abrir/fechar o menu de fabricação; D-pad cima/baixo: escolher a receita; B: fechar o menu.
- Start: salvar o jogo.
- Back: sair.

## Plataforma e tecnologia

- Alvo: Xbox 360 com RGH/JTAG.
- Entrega: executável homebrew `.xex` (title ID `0x41524B36`, nome "ARK-360", versão `0.2.0.0`).
- SDK: [XSDK](https://github.com/xenosworks/xsdk), um SDK comunitário de código aberto para títulos homebrew no Xbox 360.
- Linguagem: C.
- Build: CMake + Ninja + toolchain PowerPC do XSDK.

O XSDK gera títulos `.xex` não assinados para consoles RGH/JTAG. Não funciona em Xbox 360 original/bloqueado.

## Plano de desenvolvimento

Concluído e testado no console:

1. **Bootstrap:** iniciar o título, abrir vídeo e ler o controle.
2. **Prova 3D:** cubo texturizado validou o pipeline gráfico.
3. **Terreno da ilha:** relevo procedural e cores por altitude.
4. **Cenário:** água, árvores low-poly, pedras e vegetação baixa.
5. **Personagem e câmera:** sobrevivente jogável em terceira pessoa, com colisão.
6. **T-Rex:** modelo 3D próprio, animação procedural e comportamento básico.
7. **Sobrevivência:** vida, fome, sede, coleta, inventário e fabricação.
8. **Otimização e polimento:** iluminação, save em HDD e áudio.
9. **Mapa infinito:** terreno por chunks, sem parede.

Próximos passos:

10. **Arrumar a casa:** CI verde (fixar o XSDK e cachear a toolchain) e checks de regressão.
11. **Distribuição:** GOD como primeiro formato de biblioteca (aparecer no Aurora com nome e ícone); XBLA por último, e só se houver motivo — sem assinatura da Microsoft, nunca será um XBLA oficial.
12. **Release:** publicar o `.xex` com SHA-256 no GitHub.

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

O executável será gerado em `build/ark360.xex`. O CI do GitHub (`.github/workflows/build-xex.yml`) faz o mesmo build e publica o `.xex` como artefato.

## Teste no console

Copie o arquivo `.xex` para uma pasta no HDD do Xbox 360 e inicie-o pelo Aurora ou outro dashboard compatível. O teste no console real é obrigatório; emuladores são apenas uma verificação preliminar.

Transferência: **USB funciona**. O FTP conecta, mas o envio falha com erro 550 (sem permissão).

## Distribuição

O formato atual é o `.xex` solto (ex.: `HDD1:/Games/ARK-360/ark360.xex`). GOD/XBLA não é apenas uma extensão de arquivo: exige empacotamento e metadados próprios. A pesquisa de formatos já foi feita (Etapa 6): GOD é o próximo passo como formato de biblioteca; XBLA fica por último.

## Propriedade intelectual

Este é um projeto independente. Não inclui código, mapas, modelos, texturas, áudio ou outros arquivos proprietários de ARK. Os nomes e marcas de terceiros pertencem aos respectivos titulares.
