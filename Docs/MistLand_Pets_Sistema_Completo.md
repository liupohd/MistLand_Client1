# MistLand - Sistema de Pets Completo

**Data:** 01/01/2027

---

## 1. Contratos Detalhados

### Tipos

| Tipo | Duração | Custo | Benefício | Risco |
|------|-----------|-------|-----------|-------|
| **Permanente** | Para sempre | Itens raros + quest | Pet 100% seu | Nenhum |
| **Temporário** | 7 dias | Gold + item comum | Pet por tempo | Expira |
| **Aluguel** | 1 sessão | Gold baixo | Testar pet | Perde ao sair |
| **Empréstimo** | Até devolver | Nenhum | Usar pet de amigo | Amigo pode pedir de volta |

### Contrato Permanente (Detalhado)

**Requisitos:**
1. Capturar o pet
2. Completar quest de vínculo (afeto máximo)
3. Item de contrato (varia por raridade)
4. Gold

**Benefícios:**
- Pet nunca foge
- Pode evoluir/transformar
- Skills exclusivas desbloqueadas
- Passivo ativo mesmo sem estar no slot

---

## 2. Sistema de Afeto

### Níveis de Afeto

| Nível | Nome | Benefício |
|-------|------|-----------|
| 0-20 | Desconfiado | Pet hesita em combater |
| 21-40 | Neutro | Pet combate normalmente |
| 41-60 | Amigável | +10% stats |
| 61-80 | Leal | +20% stats, skill extra |
| 81-100 | Devoto | +30% stats, transformação |

### Como Aumentar Afeto
- Alimentar (itens específicos)
- Combater junto
- Completar quests do pet
- Não deixar morrer

### Como Diminuir Afeto
- Deixar morrer repetidamente
- Ignorar por muito tempo
- Usar em combate sem alimentar

---

## 3. Combate Detalhado

### Slots Ativos

```
[ATAQUE] ← Pet de dano (1)
[SUPORTE] ← Pet de cura/buff (1)
[PASSIVO 1] ← Bônus por contrato
[PASSIVO 2] ← Bônus por contrato
[PASSIVO 3] ← Bônus por contrato
```

### IA do Pet

| Comportamento | Quando |
|---------------|--------|
| **Agressivo** | Ataca o alvo do jogador |
| **Defensivo** | Protege o jogador (taunt) |
| **Suporte** | Cura quando HP < 50% |
| **Estratégico** | Usa skills em combo |

### Skills do Pet

| Tipo | Exemplo | Cooldown |
|------|---------|----------|
| **Ataque** | Mordida, Garra, Fogo | 3s |
| **Buff** | +ATK, +DEF, +SPD | 15s |
| **Debuff** | -ATK inimigo, Slow | 10s |
| **Cura** | Cura HP, Remove debuff | 20s |
| **Ultimate** | Transformação temporária | 60s |

---

## 4. Transformações

### Requisitos
- Afeto 80+
- Nível mínimo
- Item de evolução (específico)

### Tipos

| Transformação | Efeito |
|----------------|--------|
| **Forma Básica** | Stats normais |
| **Forma Evoluída** | +50% stats, visual diferente |
| **Forma Mítica** | +100% stats, skill exclusiva |

### Exemplo: Lobo

| Forma | Nível | Visual | Skill |
|-------|-------|--------|-------|
| Filhote | 1-10 | Pequeno | Mordida |
| Lobo | 11-30 | Normal | Mordida + Uivo |
| Lobo Alfa | 31+ | Grande | Mordida + Uivo + Investida |
| Lobo Sombrio | Afeto 80+ | Escuro | Todas + Teleporte |

---

## 5. Limitador de UP

### Fórmula

```
XP_Necessário = XP_Base * Número_de_Pets
```

### Exemplo

| Pets | XP Base | XP Real |
|------|---------|---------|
| 1 | 1000 | 1000 |
| 2 | 1000 | 2000 |
| 3 | 1000 | 3000 |
| 5 | 1000 | 5000 |

### Mitigação
- Item "Foco" reduz multiplicador em 1 (máximo 1x)
- Quest especial reduz permanentemente
- Afeto alto dá bônus de XP

---

## 6. Passivos por Contrato

### Categorias

| Categoria | Exemplo | Efeito |
|-----------|---------|--------|
| **Exploração** | Farejador | +15% drop de recursos |
| **Combate** | Guerreiro | +5% dano do jogador |
| **Suporte** | Curandeiro | +3% regen HP |
| **Utilidade** | Carregador | +10 slots inventário |
| **Social** | Charme | +10% preço de venda |

### Acúmulo
- Passivos do mesmo tipo não acumulam
- Máximo 5 passivos ativos
- Passivo de pet com afeto baixo é reduzido

---

## 7. Captura

### Métodos

| Método | Chance | Requisito |
|---------|--------|-----------|
| **Batalha** | Base | Derrotar pet |
| **Item** | +30% | Usar isca |
| **Afeto** | +50% | Interagir antes |
| **Quest** | 100% | Completar quest |

### Fuga
- Pet pode fugir se HP baixo
- Chance de fuga diminui com afeto
- Item "Rede" impede fuga

---

## 8. Resumo Visual

```
CAPTURA → AFETO → CONTRATO → UP → TRANSFORMAÇÃO
   ↓         ↓          ↓        ↓          ↓
 Mundo    Alimentar  Permanente  XP*N    Forma Mítica
```

---

**Sistema completo documentado.**
