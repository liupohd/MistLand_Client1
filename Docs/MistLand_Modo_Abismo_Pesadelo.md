# MistLand - Modo Abismo do Pesadelo

**Data:** 01/01/2027

---

## Conceito

Modo diário de **dificuldade extrema e miserável**, jogável solo ou em equipe.

**Disponibilidade:** Apenas no Modo Pesadelo.

**Limite:** 1 vez por dia (reset diário).

**Filosofia:** Tudo no mapa pode matar. O jogador deve desconfiar de tudo. A IA brinca com a sanidade do jogador. Às vezes quebra a quarta parede.

---

## Estrutura

### Andares
Cada andar tem:
1. **Onda de inimigos** (quantidade, tipo e comportamento escalam)
2. **Boss** do andar (com mecânicas pesadas e inteligentes)

Após limpar o andar:
- Jogador recebe **3 habilidades aleatórias** exclusivas do modo
- Escolhe **1**
- Habilidade fica ativa até o fim da run
- Se a mesma habilidade aparecer novamente, pode ser **melhorada**

### Progressão
- Após cada andar, o jogador pode:
  - **Continuar** (mais difícil + mais recompensa)
  - **Parar e sair** com as recompensas acumuladas

- Se **morrer** dentro do Abismo:
  - Perde parte das recompensas da run
  - Perde as habilidades temporárias da run
  - Debuff temporário fora do modo

---

## Dificuldade (Nível Miserável)

### Tudo Mata
- Inimigos comuns são letais
- Armadilhas ambientais em todo lugar
- Objetos interativos podem ser armadilhas
- Até elementos do cenário podem ser perigosos (ex: flor que explode, poça que puxa, pedra que rola)

### Tipos de Andar
| Tipo | Descrição |
|------|----------|
| **Onda Pura** | Muitos inimigos ao mesmo tempo |
| **Emboscada** | Inimigos aparecem de pontos ocultos |
| **Labirinto** | Mapa confuso + inimigos inteligentes |
| **Armadilha** | Cenário cheio de armadilhas + poucos inimigos fortes |
| **Boss Rush** | Vários mini-bosses antes do principal |
| **Caça** | Inimigos caçam ativamente o jogador |
| **Sacrifício** | Inimigos se matam para buffar outros |
| **Psicológico** | IA zoa o jogador de propósito |

---

## IA dos Inimigos (Avançada)

Os inimigos não são burros. Eles:

### Comportamentos
| Comportamento | Descrição |
|---------------|----------|
| **Emboscada** | Esperam em pontos cegos ou atrás de objetos |
| **Cooperação** | Um atrai, outro ataca pelas costas |
| **Sacrifício** | Inimigo fraco se explode para abrir guarda ou buffar aliados |
| **Armadilhas** | Empurram o jogador para armadilhas ou ativam mecanismos |
| **Organização** | Formam grupos com papéis (tank, dano, suporte) |
| **Adaptação** | Mudam estratégia se o jogador usar o mesmo ataque |
| **Fuga Inteligente** | Recuam quando estão perdendo para chamar reforço |
| **Prioridade** | Focam jogadores com pouca vida ou curandeiros |
| **Zoeira** | Brincam com o jogador de propósito |

### Exemplos Práticos
- Um inimigo finge estar morto e ataca quando o jogador se aproxima
- Grupo empurra o jogador para um precipício
- Inimigo suporte cura o tank enquanto outros atacam
- Inimigo atrai o jogador para uma sala que fecha e enche de gás
- Ao ver o jogador usar muito uma skill, inimigos começam a se espalhar ou usar cobertura

---

## IA Psicológica (Zoeira)

A IA não só mata. Ela **tira sarro** do jogador.

### Comportamentos de Zoeira
| Comportamento | Descrição |
|---------------|----------|
| **Roubo** | Ninfa do mal rouba um item do inventário e sai correndo |
| **Falso Loot** | Item brilhante no chão explode ou é armadilha |
| **Imitação** | Inimigo imita o som de um aliado ou de drop |
| **Provocação** | Inimigo dança ou faz gestos depois de acertar |
| **Falso Recuo** | Finge fugir e volta com reforço |
| **Roubo de Tempo** | Inimigo fica correndo em círculo só pra irritar |
| **Mensagem** | Aparece texto flutuante zoando ("Você caiu nessa?") |
| **Item Falso** | Mostra item raro no chão que some quando se aproxima |
| **Porta Falsa** | Porta ou passagem que some ou vira parede |
| **Aliado Falso** | NPC que parece ajudar e depois trai |
| **Eco de Voz** | Imita a voz de um jogador da party |
| **Contagem Regressiva** | Mostra timer falso de bomba ou armadilha |
| **Espelho** | Inimigo copia os movimentos do jogador de forma irritante |
| **Presente** | Deixa um item no chão. Ao pegar, prende o jogador |
| **Luz Falsa** | Luz no fim do corredor que some e spawna inimigos |
| **Chão Falso** | Chão que parece sólido e desaba |
| **Risada** | Inimigo ri de longe sem atacar, só pra irritar |
| **Item Roubado de Volta** | Devolve o item roubado... e explode |
| **NPC Chorando** | NPC pedindo ajuda. Ao se aproximar, é emboscada |
| **Marca no Chão** | Marca que parece segura. Ao pisar, ativa armadilha |

### Exemplos
- Uma ninfa aparece, pega um item importante e sai correndo rindo
- Baú brilhante no meio do mapa. Ao abrir, explode e spawna inimigos
- Inimigo imita o som de drop de item raro. Jogador vai atrás e cai em emboscada
- Depois de te derrubar, inimigo fica dançando em cima do seu corpo
- Inimigo pega um item seu, mostra pra você e joga no precipício
- Porta que você acabou de passar some atrás de você
- NPC ferido pede ajuda. Ao se aproximar, ele se levanta e ataca junto com emboscada
- Inimigo devolve o item que roubou. Ao pegar, explode e te prende
- Luz no fim do corredor. Quando chega, a luz some e o corredor fecha
- Inimigo fica rindo de longe sem atacar. Quando você ignora, ele ataca pelas costas

---

## Quebra de Quarta Parede

A IA sabe que é um jogo. E ela zoa o jogador por isso.

### Comportamentos
| Comportamento | Descrição |
|---------------|----------|
| **Mensagem Direta** | Texto na tela falando com o jogador ("Você tá jogando mal hoje") |
| **Referência ao Inventário** | Inimigo comenta o que você tem no inventário |
| **Falso Crash** | Tela fica preta por 1 segundo com mensagem de erro fake |
| **Contador de Mortes** | Texto mostra quantas vezes você morreu hoje |
| **Dica Falsa** | Aparece dica de jogo que é mentira |
| **Nome do Jogador** | Inimigo fala o nome do personagem de forma zoada |
| **Referência ao Ping** | "Seu ping tá alto, né?" (mesmo offline) |
| **Menu Fake** | Abre um menu falso de "Desistir?" no meio da luta |
| **Conquista Fake** | Notificação de conquista zoando ("Morreu de novo") |
| **Som de Sistema** | Som de notificação do sistema no meio da luta |
| **Cursor Sumindo** | Cursor some por 2 segundos (em PC) |
| **Texto no Chat** | Mensagem no chat do jogo zoando (mesmo solo) |

### Exemplos
- Texto na tela: "Você tá demorando demais"
- Inimigo diz: "Tá com a poção de HP no slot 3, né? Usa logo"
- Tela fica preta por 1s com "Erro de conexão" fake
- Notificação: "Conquista desbloqueada: Morreu 5 vezes hoje"
- Menu aparece no meio da luta: "Deseja sair do jogo?"
- Inimigo: "Seu nome é [Nome]? Que nome feio"
- Som de notificação do Windows no meio da luta
- Texto no chat: "Sistema: Você está jogando mal"

---

## Habilidades do Modo

- Exclusivas do Abismo
- Fortes, mas não quebram a dificuldade
- Temporárias
- Podem ser melhoradas

### Exemplos
| Habilidade | Efeito |
|------------|--------|
| Sede de Sangue | +dano com pouca vida |
| Eco da Morte | Explosão ao matar |
| Corrente de Ferro | Slow em inimigos próximos |
| Último Suspiro | Revive 1x com pouca vida |
| Marca do Abismo | Sangramento em ataques |
| Olho Atento | Destaca inimigos escondidos por 3s |
| Passos Silenciosos | Inimigos demoram mais para te detectar |
| Olho Cínico | Mostra quando algo é armadilha ou falso |

---

## Recompensas

Escalam com a profundidade.

| Andar | Recompensa |
|-------|------------|
| 1-3 | Gold + Materiais |
| 4-6 | Materiais raros + Orbes |
| 7-9 | Itens alto tier |
| 10+ | Exclusivos + alta chance SSS+ |

**Equipe:** +20% recompensa, mas inimigos mais resistentes e inteligentes.

---

## Solo vs Equipe

| Modo | Característica |
|------|----------------|
| Solo | Dificuldade máxima individual |
| Equipe (2-4) | Inimigos mais fortes e coordenados |

- Habilidades individuais
- Morte de um não encerra a run (mas ele fica fora até o próximo andar)

---

## Penalidades por Morte

| Situação | Penalidade |
|-----------|------------|
| Morre e sai | Perde 50% das recompensas |
| Morre e continua | Perde 1 habilidade aleatória |
| Wipe total | Perde tudo da run + debuff temporário |

---

## Resumo

```
ENTRA (1x/dia)
    ↓
ANDAR: Onda inteligente + Boss
    ↓
Tudo no mapa pode matar
    ↓
IA embosca, coopera, sacrifica, arma armadilhas
    ↓
IA zoa: rouba item, falso loot, provoca
    ↓
IA quebra a quarta parede: mensagem direta, falso crash, conquista fake
    ↓
Escolhe habilidade ou sai
    ↓
Morre? Penalidade
```

---

**Documento atualizado com quebra de quarta parede.**
