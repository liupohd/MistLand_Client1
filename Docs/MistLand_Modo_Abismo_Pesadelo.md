# MistLand - Modo Abismo do Pesadelo

**Data:** 01/01/2027

---

## Conceito

Modo diário de **dificuldade extrema e miserável**, jogável solo ou em equipe.

**Disponibilidade:** Apenas no Modo Pesadelo.

**Limite:** 1 vez por dia (reset diário).

**Filosofia:** Tudo no mapa pode matar. O jogador deve desconfiar de tudo.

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

### Exemplos Práticos
- Um inimigo finge estar morto e ataca quando o jogador se aproxima
- Grupo empurra o jogador para um precipício
- Inimigo suporte cura o tank enquanto outros atacam
- Inimigo atrai o jogador para uma sala que fecha e enche de gás
- Ao ver o jogador usar muito uma skill, inimigos começam a se espalhar ou usar cobertura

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
Escolhe habilidade ou sai
    ↓
Morre? Penalidade
```

---

**Documento atualizado com dificuldade extrema e IA avançada.**
