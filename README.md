# ARK-360

Projeto independente de sobrevivência 3D inspirado em jogos de exploração com dinossauros, desenvolvido para Xbox 360 desbloqueado (RGH/JTAG).

> **Estado atual:** estrutura inicial do projeto. Ainda não é um port do ARK: Survival Evolved e ainda não contém um jogo completo ou um pacote GOD/XBLA.

## Plataforma e tecnologia

- Alvo: Xbox 360 com RGH/JTAG.
- Primeira entrega técnica: executável homebrew `.xex`.
- SDK: [XSDK](https://github.com/xenosworks/xsdk), um SDK comunitário de código aberto para títulos homebrew no Xbox 360.
- Linguagem inicial: C.
- Build: CMake + Ninja + toolchain PowerPC do XSDK.

O XSDK gera títulos `.xex` não assinados para consoles RGH/JTAG. Não funciona em Xbox 360 original/bloqueado.

## Plano de desenvolvimento

1. **Bootstrap:** iniciar o título, abrir vídeo e ler o controle.
2. **Protótipo 3D:** câmera, terreno simples, iluminação econômica e personagem.
3. **Mundo:** ilha compacta, água, vegetação e pontos de interesse.
4. **Criaturas:** primeiro dinossauro, animações simples e comportamento básico.
5. **Sobrevivência:** vida, fome, coleta, inventário e fabricação.
6. **Construção e domesticação:** sistemas básicos de abrigo e interação com criaturas.
7. **Otimização e empacotamento:** testes no console real e avaliação de formatos de distribuição.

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
