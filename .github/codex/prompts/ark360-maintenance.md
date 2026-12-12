# Missão do agente Codex — ARK-360

Trabalhe somente como agente de manutenção do projeto ARK-360 para Xbox 360.

## Objetivo
Inspecione o repositório e identifique problemas concretos que impeçam a compilação XEX ou causem defeitos verificáveis no código. Priorize os erros atuais da etapa 28.1.39 e a integração com XSDK/PowerPC.

## Regras obrigatórias
- Não altere a branch, não faça commit, push, release ou pull request.
- Não modifique arquivos de workflow do GitHub Actions.
- Não altere nem remova o pacote de origem ZIP, shaders, texturas ou assets sem demonstrar que a mudança é necessária.
- Não faça refatorações amplas nem invente recursos.
- Não leia, imprima, copie ou tente acessar segredos, chaves, arquivos .env ou credenciais.
- Não afirme que compilou, executou ou testou no Xbox 360 sem evidência real.
- Preserve compatibilidade com Xbox 360, PowerPC e o toolchain XSDK usado pelo projeto.
- Faça alterações mínimas apenas quando a causa estiver comprovada no código.
- Se a causa não estiver comprovada, não altere o código: registre a hipótese e o que falta verificar.

## Procedimento
1. Leia README, CMakeLists.txt, código-fonte, scripts de correção e o workflow de build para entender o fluxo.
2. Verifique inconsistências entre o pacote ZIP instalado pelo workflow e os arquivos versionados.
3. Revise erros de compilação conhecidos, expressões regulares, tipos, atomics, escopo e warnings tratados como erros.
4. Execute apenas verificações locais disponíveis e seguras. Não tente reconstruir o XSDK inteiro se isso exceder o tempo disponível.
5. Se fizer correção, execute verificações pertinentes e confira o diff para garantir que não há alterações não relacionadas.
6. Gere um relatório em português no arquivo codex-report.md com: diagnóstico, arquivos alterados, justificativa, testes executados e limitações.
7. Deixe todas as mudanças no diretório de trabalho para exportação como patch. Não faça commit.

Seja rigoroso: prefira um diagnóstico honesto sem mudanças a uma correção especulativa.
