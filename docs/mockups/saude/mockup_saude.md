# Mockup — cena Saúde e vacina

**Status:** proposta para aprovação. Nenhum código de firmware foi alterado.
**Base:** `main` em `44451d3`. As 17 suítes passam nessa base.
**Ativos reais:** sprites `jq_dog_neutro` e `jq_dog_triste`, rosto de `jq_face.h` e fonte 3×5 do renderizador. O consultório, as ferramentas e os sintomas são desenhados por código. As telas são um render fora do simulador, não uma captura.

## Prancha geral

![prancha](prancha_geral_saude.png)

## Dodói × curado

![dodoi x curado](destaque_dodoi_x_curado.png)

## Telas 466×466

| Tela | Estado | O que acontece |
|---|---|---|
| [01](01_saudavel.png) | Saudável | Quadro com a vacina em dia. 3 cartas: termômetro, colher e carimbo. |
| [02](02_vacina_vencida.png) | Vacina vencida | Quadro fica laranja com "!" e o carimbo acende. |
| [03](03_resfriado.png) | Resfriado | Nariz rosado, gotinha e cachecol. Olhos pela metade, sem choro. |
| [04](04_pulga.png) | Pulga | Pulguinhas pulando em volta, cabeça de lado. |
| [05](05_barriga.png) | Dor de barriga | Redemoinho verde girando na barriga. |
| [06](06_medindo.png) | Medindo febre | Termômetro na boca, a coluna sobe em 2 s. |
| [07](07_febre.png) | Febre | Selo laranja e a colher acende. |
| [19](19_sem_febre.png) | Sem febre | Selo verde. Não dá prêmio. |
| [08](08_colher.png) | Colher | Ele abre a boca quando a colher chega. |
| [09](09_tomando.png) | Tomando remédio | "GLUP!", olhos felizes, cartas travadas por 1 s. |
| [10](10_curado.png) | Curado | Sintoma some, 2 pulinhos, corações e "+40". |
| [11](11_recusa.png) | Recusa | Vira a cara e a colher volta. Sem custo. |
| [12](12_insistiu.png) | Insistiu | Bico, humor −5 e colher apagada. |
| [13](13_medo.png) | Medinho | Olha o carimbo e treme um pouco. |
| [14](14_pic.png) | Vacinando | Olhos fechados, estrelinhas e "PIC!". |
| [15](15_consolo.png) | Consolo | Carinho com o dedo enche 3 corações. Curativo no lugar. |
| [16](16_selo.png) | Selo de coragem | Medalha com estrela. Toque para continuar. |
| [17](17_voltou_consolo.png) | Saiu e voltou | O consolo segue de onde parou. |
| [18](18_vacina_em_dia.png) | Já em dia | Carimbo apagado até vencer. Tocar mostra "VACINA EM DIA". |

## Gestos e movimentos

As três ferramentas seguem o padrão do Comer: arrasta até ele. Toque rápido só balança a carta, e soltar longe devolve a ferramenta sem gastar nada. O alvo é o círculo da boca já usado no Comer (116,124, raio 38). Para o carimbo, o alvo é o corpo.

| Animação | Sequência |
|---|---|
| [Termômetro](anim_termometro.gif) | arrasta 1,2 s → espera 2 s → selo de resultado |
| [Remédio](anim_remedio.gif) | arrasta → abre a boca → "GLUP" 1 s → pula com corações |
| [Recusa](anim_recusa.gif) | colher chega → vira a cara → balança 0,7 s → colher volta |
| [Vacina](anim_vacina.gif) | arrasta com medinho → "PIC" 0,8 s → carinho 3 s → selo |

No consolo, cada 0,9 s de dedo se movendo sobre ele enche um coração. Parar o dedo não apaga o que já encheu. No consolo e no selo não há cartas.

## Regras propostas

| Regra | Proposta |
|---|---|
| Validade | 30 dias. Vence quando hoje passa de (dia da vacina + 30). |
| Chance de ficar dodói | 1 sorteio por dia: 3% com a vacina em dia, 20% vencida. Uma doença por vez. |
| Dano da doença | −1 de saúde a cada 30 min, com piso 30. |
| Quando o remédio é aceito | Com doença, ou com saúde abaixo de 60. |
| Cura | +40 de saúde (`JQ_EV_MEDICINE`, sem mudar) e a doença some. |
| Recusa | 1ª vez no dia: só vira a cara. 2ª: humor −5, uma vez por dia. |
| Febre no termômetro | Resfriado e barriga. Pulga e saudável: sem febre. |
| Prêmio da vacina | Selo + 1 `JQ_EV_PET` (carinho +12, humor +15), ao completar o consolo. |
| Nunca morre | Não existe fim de jogo. A doença para no piso 30, acima do choro (saúde < 30). |

Fome ou sujeira ainda podem levar a saúde abaixo de 30, como já acontece hoje.

**Anti-farm:** doença, vacina, consolo pendente e recusa do dia ficam salvos. Sair, voltar ou reiniciar não sorteia de novo, não cura, não zera e não paga outra vez. Hoje a Saúde paga +40 a cada entrada, e isso deixa de existir.

## Save: como migrar sem quebrar o antigo

O save atual (`jq_save_t`, chave `juquinha/pet`) tem 48 bytes. O leitor exige o tamanho exato (`n == sizeof *s`), então **acrescentar um campo nele faria todo save antigo ser descartado**.

Proposta: não tocar nele e criar uma segunda chave, `juquinha/saude` (no simulador, um arquivo `.saude` ao lado de `JQ_SIM_SAVE`).

```c
typedef struct {
    uint32_t magic;        /* "JQS1" */
    int32_t  vac_day;      /* dia local; 0 = sem data */
    int32_t  roll_day;     /* último sorteio */
    int32_t  refuse_day;   /* recusa de hoje */
    uint8_t  illness;      /* 0 nada, 1 resfriado, 2 pulga, 3 barriga */
    uint8_t  consolo;      /* 0..3 corações; 0xFF = nada pendente */
    uint8_t  refusals;
} jq_saude_save_t;
```

- **Save antigo, sem a chave nova:** ele começa sem doença e com a vacina contando a partir de hoje (30 dias de folga).
- **Voltar para um firmware antigo:** o `pet` continua igual e a chave nova é ignorada.
- **Sem relógio** (antes de sincronizar): não vence e não sorteia. Uma vacina tomada nesse período é datada quando a hora chegar.
- **Relógio voltou:** se hoje for antes de `vac_day`, ajusta `vac_day` para hoje.
- **Aparelho desligado:** no máximo 1 sorteio e 1 dia de dano na volta, o mesmo teto de 1 dia do catch-up atual.

## Cabe no desenho por código

- Consultório: retângulos, círculos e linhas, como a sala de aula.
- Ferramentas, curativo, medalha e sintomas: as mesmas primitivas. Nenhum sprite novo.
- Cabeça torta: o deslocamento por linha do Estudar.
- Cuidado: `estudar_star` desenha riscos com raio abaixo de 6. O mockup usa 6 ou mais.
- O custo por frame ainda não foi medido, nem no simulador nem na placa.

## Pontos de atenção nos testes

| Onde | O que há hoje | Proposta |
|---|---|---|
| `test_care_scenes.c`, bloco "Saude" e reentrada | 1 toque aplica, o seguinte volta, reentrar libera novo prêmio | Deixar `jq_care_scene` como está e pôr a lógica em `jq_saude.h`. O teste segue verde, mas passa a descrever um fluxo que a tela não usa mais. Se preferir, atualizo o teste junto. |
| `test_care.c` | `JQ_EV_MEDICINE` aumenta a saúde | Sem mudança. |
| `test_games.c` | salvar, carregar, catch-up e magic inválido | Sem mudança, porque `jq_save_t` não muda. |
| `test_juquinha.c` | núcleo, humores e decaimento | Sem mudança. Eventos novos entram no fim do enum. |
| Novo `test_saude.c` (18ª) | — | Vencimento, sorteio 1x por dia, piso 30, recusa, anti-farm, save antigo de 48 bytes e relógio ausente. |

Eventos novos e separados: `JQ_EV_MED_REFUSE` (humor −5), `JQ_EV_ILL_DRAIN` (saúde −1 até o piso) e `JQ_EV_VACCINE`.

Efeito já existente: depois de `JQ_EV_MEDICINE`, o núcleo faz cara sarcástica por 3 s. Na cena vale a cara feliz; fora dela eu manteria como está.

Na implementação, a linha da Saúde no `custom/README.md` também muda.

## Decisões (31/12/2026, delegadas pelo Ti)

1. Chance por dia: 3% com a vacina em dia e 20% vencida. Vencida, dá em média um dodói a cada 5 dias: o atraso pesa sem virar doença o tempo todo para uma criança de 4 anos.
2. Remédio também é aceito com saúde abaixo de 60, mesmo sem doença, para nunca recusar quando ele precisa.
3. Pulga se cura com a mesma colher, mantendo 3 opções.
