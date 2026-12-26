# ARK-360 — Etapa 28.1.42: estabilização da compilação

## Base e segurança
- Branch de trabalho: `ark360/etapa28.1.42-estabilizacao`.
- Base preservada: `cd377d3b43e6c630579c4a91c1583d4fe4346519` (Etapa 28.1.41).
- Nenhuma alteração foi feita diretamente em `main`.
- XSDK fixado no commit `6fc921789543ca47eb869419dfef9fac35912999`.

## Alterações desta etapa
1. Fixar o XSDK por SHA, evitando clonar uma revisão móvel.
2. Adicionar cache do XSDK, toolchain e diretório de trabalho da toolchain no GitHub Actions.
3. Executar o workflow em branches `ark360/**` e em pull requests para `main`.
4. Verificar que o XEX não está vazio e publicar um manifesto SHA-256 junto ao executável.

## Validação pendente
- [ ] GitHub Actions concluir a compilação nesta branch.
- [ ] Confirmar que o artefato contém `ark360.xex` e `ark360.xex.sha256`.
- [ ] Comparar compilação com cache frio e cache aquecido.
- [ ] Revisar logs e corrigir falhas de toolchain, shaders ou linkedição.
- [ ] Executar regressão no Xbox 360: inicialização, chunks, movimento, câmera, colisões, criaturas, sobrevivência, inventário/fabricação, save e áudio.
- [ ] Registrar o resultado do teste físico; CI verde não substitui teste no console.

## Critério de conclusão
A etapa só estará concluída quando o workflow passar, o XEX e o SHA-256 estiverem disponíveis e o teste no console for confirmado. A integração em `main` fica para depois da validação.
