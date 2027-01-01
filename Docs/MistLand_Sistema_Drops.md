# MistLand - Sistema de Drops

**Data:** 01/01/2027

---

## 1. Conceito

Todo mob dropa itens baseado em:
1. **Tabela de drop** do mob
2. **Tier** (sorte)
3. **Modificadores** (elite, boss, etc)

---

## 2. Estrutura de Drop

### Por Mob

```
Mob: Lobo
├── Drop Garantido: Carne (100%)
├── Drop Comum: Pele (50%)
├── Drop Raro: Presa (10%)
└── Drop Épico: Olho (1%)
```

### Por Tier (Sorte)

| Tier | Cor | Chance |
|------|-----|--------|
| E | Cinza | 100% |
| D | Branco | 80% |
| C | Verde | 50% |
| B | Azul | 30% |
| A | Roxo | 15% |
| S | Laranja | 8% |
| SS | Vermelho | 3% |
| SSS | Rosa | 1% |
| SSS+ | Dourado | 0.1% |

---

## 3. Fluxo de Drop

```
1. Mob morre
2. Rola drop garantido (sempre)
3. Rola cada item da tabela (chance base)
4. Se dropou, rola tier (sorte)
5. Aplica modificadores
6. Item cai no chão
```

### Exemplo

```
Mob: Lobo Elite
Item: Presa (10% base)

1. Rola 10% → Sucesso
2. Rola tier:
   - Base SSS: 1%
   - +Elite: +15% = 16%
   - +Crítico: +5% = 21%
3. Resultado: 21% chance de SSS (Rosa)
```

---

## 4. Modificadores

| Condição | Bônus de Tier |
|----------|---------------|
| Mob Elite | +15% |
| Mob Boss | +20% |
| Mob Raid | +30% |
| Crítico | +5% |
| Combo 10+ | +10% |
| Status (queimando, etc) | +10% |
| Reencarnação | +5% por reencarnação |
| Evento | +50% |
| Sorte (stat) | +1% por ponto |

---

## 5. Tipos de Drop

### Por Categoria

| Categoria | Exemplo | Chance Base |
|-----------|---------|-------------|
| **Material** | Carne, Pele, Minério | 50-100% |
| **Equipamento** | Espada, Armadura | 5-20% |
| **Consumível** | Poção, Comida | 10-30% |
| **Pet** | Ovo, Alma | 0.1-5% |
| **Orbe** | Orbe de elemento | 1-10% |
| **Único** | Item de quest, Relíquia | 0.01-1% |

### Por Origem

| Origem | Modificador |
|--------|-------------|
| Mundo aberto | Base |
| Dungeon | +10% |
| Raid | +20% |
| Evento | +30% |
| Boss mundial | +50% |

---

## 6. Pity System (Anti-Azar)

### Conceito
Após X mortes sem drop raro, aumenta chance.

| Mortes sem Drop Raro | Bônus |
|----------------------|-------|
| 0-10 | 0% |
| 11-20 | +5% |
| 21-30 | +10% |
| 31-50 | +20% |
| 51+ | +30% |

### Reset
Pity reseta quando dropa item A+ (Roxo ou melhor).

---

## 7. Drop Compartilhado (Party)

### Regras
- Cada jogador rola seu próprio drop
- Não divide item
- Quem deu mais dano tem +10% chance
- Quem deu último hit tem +5% chance

### Exemplo

```
Party: 4 jogadores
Boss morre

Jogador 1 (40% dano): Rola com +10%
Jogador 2 (30% dano): Rola base
Jogador 3 (20% dano): Rola base
Jogador 4 (10% dano, último hit): Rola com +5%
```

---

## 8. Drop no Chão

### Visual
- Item aparece no chão
- Cor do brilho = tier
- Nome flutuante com cor

### Tempo
- Item fica 5 minutos
- Depois desaparece
- Dono tem prioridade por 30s

### Coleta
- Andar por cima = coleta
- Inventário cheio = não coleta
- Item bind = só dono pode pegar

---

## 9. Resumo

```
MOB MORRE
    ↓
ROLA DROP (tabela do mob)
    ↓
ROLA TIER (sorte + modificadores)
    ↓
ITEM CAI NO CHÃO
    ↓
JOGADOR COLETA
```

---

**Documento criado.**
