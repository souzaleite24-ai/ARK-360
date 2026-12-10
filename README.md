# ARK-360

Protótipo independente de sobrevivência 3D para Xbox 360 desbloqueado (RGH/JTAG), inspirado em jogos de exploração com dinossauros. O projeto não é um port do ARK Mobile nem utiliza arquivos proprietários de ARK.

## Estado atual

A versão atual é um protótipo técnico jogável em desenvolvimento. Ela já contém:

- Ilha procedural 3D com terreno 32×32 e relevo.
- Água, árvores low-poly, pedras e vegetação.
- Modelo inicial low-poly do T-Rex, ainda estático.
- Modelo básico do sobrevivente em malha separada.
- Câmera em terceira pessoa.
- Leitura do controle Xbox: analógico esquerdo para movimentação, analógico direito para câmera e botão Back para sair.

**Ainda não implementado ou validado:** colisões com objetos, animações e IA do T-Rex, vida, fome, sede, coleta de recursos, inventário, fabricação, HUD, salvamento e áudio. A movimentação e a câmera ainda precisam de validação no console real; a compilação por CI não substitui esse teste.

## Plataforma e tecnologia

- Alvo: Xbox 360 com RGH/JTAG.
- Primeira entrega: executável homebrew `.xex`.
- SDK: [XSDK](https://github.com/xenosworks/xsdk), SDK comunitário de código aberto para títulos homebrew no Xbox 360.
- Linguagem: C17 com extensões GNU.
- Build: CMake + Ninja + toolchain PowerPC do XSDK.

O XEX gerado não é destinado a consoles Xbox 360 originais/bloqueados.

## Próximas etapas

1. **Estabilização:** build reproduzível, versão do XSDK fixada e documentação alinhada ao código.
2. **Controles e movimento:** delta time, resposta analógica consistente e teste no console.
3. **Estrutura 3D:** separar malhas/objetos e adicionar colisões simples.
4. **Sobrevivência:** vida, fome, sede, coleta e inventário básico.
5. **HUD e fabricação:** barras de estado, contadores e receitas iniciais.
6. **T-Rex:** animação procedural simples, estados de comportamento e ataque.
7. **Polimento:** iluminação, otimização, áudio e salvamento.
8. **Distribuição:** avaliar empacotamento GOD/XBLA depois da validação do XEX.

## Compilar

Consulte [XSDK Getting Started](https://github.com/xenosworks/xsdk/blob/main/docs/GETTING_STARTED.md) para preparar Linux/WSL, compilar a toolchain e o SDK.

Com o XSDK compilado:

```sh
cmake -S . -B build -G Ninja \
  -DCMAKE_TOOLCHAIN_FILE="$HOME/xsdk/cmake/xsdk.cmake" \
  -DXSDK_TOOLCHAIN="$HOME/xsdk-gcc" \
  -DCMAKE_BUILD_TYPE=RelWithDebInfo
cmake --build build
```

O executável é gerado em `build/ark360.xex`.

## Teste no console

Copie o `.xex` para uma pasta no HDD do Xbox 360 e inicie pelo Aurora ou outro dashboard compatível. O teste em console RGH/JTAG real é obrigatório. Um build bem-sucedido no GitHub Actions confirma apenas a compilação, não o funcionamento em hardware.

## Distribuição

O alvo inicial é `.xex`. GOD/XBLA exige empacotamento e metadados próprios; essa etapa será considerada depois que o jogo estiver funcional e validado no console.
