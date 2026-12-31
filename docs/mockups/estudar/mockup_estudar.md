# Mockup — Cena Estudar

> **Status:** só mockup, nenhum código do firmware alterado.
> **Base:** `main` @ `e0c16aa`. Linha de base: 16/16 suítes verdes (compiladas com `gcc` direto, fora do SDK).
> **Ativos reais:** sprites `jq_dog_{neutro,ouvindo,triste}`, rosto `jq_face.h`, fonte 3×5 e contorno do renderer. Fundo novo pedido pelo Ti: **sala de aula** desenhada por código, no molde de `kitchen_pixel()` e `bathroom_pixel()`.
> As imagens são um render em 233×233 ampliado 2×. Não são captura do simulador.

## Prancha geral

![Prancha geral](prancha_geral_estudar.png)

## Destaque: acerto × erro

![Acerto x erro](destaque_acerto_x_erro.png)

## Telas 466×466

| Estado | Tela | O que acontece |
| --- | --- | --- |
| Hoje (reprodução da `main`) | ![](00_atual_hoje.png) | Continhas sem personagem; erro mostra `QUASE` e já troca a conta. |
| 1. Pensando | ![](01_pensando.png) | Juquinha na mesinha, olhar pra cima. Pergunta na lousa, 5 pontinhos de giz mostram o progresso. |
| 2. Acertou | ![](02_acertou.png) | Orelhas em pé (`ouvindo`), rosto feliz, carta verde, resposta escrita na lousa, `+4` e corações. Passa pra próxima pergunta depois de ~1,2 s. |
| 3. Errou | ![](03_errou.png) | Cabeça entorta, `DE NOVO!`, carta errada fica apagada (sem X, pra não parecer castigo). Mesma pergunta. Não tira energia, humor nem saber. |
| 4. Fim da lição | ![](04_fim_selo.png) | Nota, estrelas e `+20`. Qualquer toque volta. |
| 5. Cansado | ![](05_cochilo_cansado.png) | Energia < 20: cabeça em cima do caderno, `Z`, sem respostas. |
| 6. Estudou demais | ![](06_estudou_demais.png) | Cabeça cheia: rabisco e gota, sem respostas. |
| 7. Matéria: cores | ![](07_materia_cores.png) | Acha a mesma cor do quadro. Ver a lição completa abaixo. |
| 8. Matéria: figura igual | ![](08_materia_figura.png) | Acha, entre 3, a figura do quadro (estrela, coração, osso, bola). |
| 9. Saiu e voltou | ![](09_voltou_na_licao.png) | Mesma pergunta, mesmo progresso, carta errada continua apagada. |

## Lições para 4 anos

Quem joga é o filho do Ti, de 4 anos. O desenho carrega a pergunta; o texto serve pro adulto ler junto.

### Cores

![Lição de cores](prancha_licao_cores.png)

### ABC

![Lição do ABC](prancha_licao_abc.png)

As letras são traços grossos desenhados por código (segmentos), porque B e D na fonte 3×5 quase não se distinguem. Árvore, casa e dado são desenhos novos, também por código.

### Contas

![Lição de contas](prancha_licao_contas.png)

Somas até 5, com jabuticabas para contar (o Continhas atual vai a 12 + 9).

### Figura igual

![Lição de figura igual](prancha_licao_figura.png)

## Movimentos em tela

Cada animação mostra uma pergunta inteira, a 12,5 fps (80 ms por quadro): pensa, erra, tenta de novo e acerta.

| Contas | Cores |
| --- | --- |
| ![](anim_contas.gif) | ![](anim_cores.gif) |

| ABC | Figura igual |
| --- | --- |
| ![](anim_abc.gif) | ![](anim_figura.gif) |

### Comum às quatro

| Momento | Duração | Movimento |
| --- | --- | --- |
| Pensando | até tocar | Respira (sobe e desce 1 px a cada ~0,5 s) e pisca |
| Toque | 0,24 s | Anel branco abre no dedo |
| Erro | 1,2 s | Carta treme 0,5 s e apaga; cabeça entorta em 0,32 s, segura e volta |
| Acerto | 0,48 s | A resposta voa da carta até a lousa, em arco |
| Comemoração | 1,2 s | Orelhas em pé, dois pulinhos, `+4` e corações sobem, pontinho acende |

### O que muda em cada uma

| Lição | O que voa | Onde pousa |
| --- | --- | --- |
| Contas | o número | no lugar do `?`, em verde |
| Cores | a bolinha de cor | na mancha de tinta |
| ABC | a letra | sobre a letra grande |
| Figura igual | a figura | dentro da moldura, que fica verde |

### Fim e recusas (proposta, sem animação)

| Momento | Movimento |
| --- | --- |
| Nota | O número sobe de 5 até a nota em 1,2 s; as estrelas acendem uma a uma, cada uma com um pulinho |
| Cansado | Cabeça desce devagar (1 s) até o caderno; `Z` sobem em laço |
| Estudou demais | Rabisco gira; gota escorre e reaparece |

## Nota no fim da lição

![Notas](prancha_notas.png)

![Animação da nota](anim_nota.gif)

| Regra | Valor |
| --- | --- |
| Acertou de primeira | 2 pontos |
| Acertou depois de errar | 1 ponto |
| Nota | soma das 5 perguntas, de 5 a 10 |
| Estrelas | 9–10: três · 7–8: duas · 5–6: uma |
| Dica no topo | `PARABENS!` · `MUITO BEM!` · `APRENDI!` |

O 8 grande usa um desenho próprio, porque o da fonte 3×5 ampliado fica quadriculado.

A nota não muda saber nem energia. Reentrar mostra a mesma nota. No código, a sessão precisa contar os acertos de primeira, com teste na suíte nova.

## Gesto

Um toque numa das 3 cartas. São as únicas opções da cena; o botão Voltar e o swipe de borda são navegação, como nas outras cenas. Cada carta tem 46×36 px lógicos (92×72 na tela), um pouco maior na largura que a área de hoje (44 px).

Durante a comemoração do acerto, toques são ignorados (igual à mastigação no Comer).

## Regras

| Regra | Proposta |
| --- | --- |
| Lição | 5 perguntas (como hoje) |
| Saber | +4 a cada acerto, inclusive na 2ª ou 3ª tentativa (máx. +20 por lição) |
| Energia | −8 uma vez por lição, cobrada no **1º acerto**, pra abandonar no meio não sair de graça |
| Sair no meio | Sessão guardada fora da cena: não zera, não repaga, não sorteia outra pergunta |
| Depois do selo | Reentrar mostra o selo sem pagar. Nova lição quando o saber cair 4 pontos (~8 min), no molde do "até a fome voltar" do Comer |
| Estudou demais | Contador de lições: +1 por lição, −1 a cada 30 min, zera ao dormir. Com 3, recusa |
| Cansado | Energia < 20 recusa na entrada, mesmo com lição no meio (o progresso fica guardado). Se cair abaixo de 20 durante a cena, ele termina |
| Matéria | Contas, cores, figura e ABC: uma por lição, em rodízio, nunca repetindo a anterior |
| Tela | Modo animado, 12,5 fps |

Os números 4 pontos, 30 min e 3 lições são proposta minha.

### Para você decidir

1. **+4 depois de errar?** Propus que sim. Como o erro não pune, dá pra chutar e ganhar os +20. A alternativa é pagar só no acerto de primeira.
2. **Matéria por lição ou por pergunta?** Propus por lição: a lousa e a dica ficam estáveis. Por pergunta dá mais variedade.
3. **Limite de 3 lições** está bom?

## Cabe no desenho por código?

Sim, sem sprite novo.

| Elemento | Como desenhar |
| --- | --- |
| Sala de aula (parede, barrado, piso, janela, cartaz ABC, relógio, livros, globo) | `in_rrect`, `in_circle` e a fonte 3×5, 0 byte de sprite |
| Lousa, mesinha, caderno | `in_rrect` |
| Lápis, fita do selo, estrela | retângulos + triângulos |
| Medalha, pontinhos, cores | `in_circle` |
| Figuras | círculos, retângulos e triângulos |
| Orelha em pé | sprite `jq_dog_ouvindo`, que já existe |
| Cabeça torta / cochilo | gira só a cabeça (linhas 0–90 do sprite) em volta do pescoço |
| Sinal `=` | retângulos (a fonte 3×5 não tem esse caractere) |

A rotação da cabeça é o único item com custo novo por pixel. Precisa ser medida na placa. Se pesar, a alternativa é inclinar por faixas (deslocar cada linha alguns pixels), que é só soma.

## Pontos de atenção antes do código

### Testes atuais

Nada precisa quebrar, desde que o novo entre separado:

| Onde | Risco | Proposta |
| --- | --- | --- |
| `test_care.c` L16–18: `JQ_EV_STUDY` tem que subir o saber | Hoje o evento dá +20 e −8 de uma vez. Reaproveitá-lo só pro custo de energia quebra o teste | Manter intacto. Criar `JQ_EV_STUDY_HIT` (+4) e `JQ_EV_LESSON` (−8) |
| `test_games.c`: `jq_quiz_t` | `jq_quiz_answer` avança mesmo no erro. O teste só responde certo, então passaria mesmo mudando, sem avisar a troca de comportamento | Não mexer. Lógica nova em `jq_estudar.h` + `test_estudar.c` (17ª suíte) |
| `test_status.c` L219: BOOT na página Estudar não faz nada | Nenhum, se o id `PAGE_ESTUDAR` continuar | Manter |

### Comportamento que muda (sem teste cobrindo)

- **Recusa por cansaço:** hoje o botão da tela Cuidar mostra `SEM ESTUDAR` e a cena nem abre. Isso está no mockup aprovado do Dormir (estado 9). Para ele cochilar no caderno, o Estudar passa a abrir a cena. **Brincar continua como está.**
- **Reentrar:** hoje cada entrada sorteia lição nova e libera prêmio de novo (`s_rewarded = 0`). Passa a retomar a sessão.
- **Redesenho:** `PAGE_ESTUDAR` entra em `juquinha_redraw_mode()` (animado) e em `juquinha_full_redraw()`.

### Limites conhecidos

- A sessão fica em RAM, como a do Comer: reiniciar o aparelho zera progresso e contador de lições.
- `jq_save_catch_up` não desconta saber com o aparelho desligado, então a liberação de nova lição não anda nesse tempo.
