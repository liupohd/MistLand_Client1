# MistLand - Sistema de Reencarnação e Tiers Independentes

**Data:** 01/01/2027

---

## 1. Conceito Principal

**Tier ≠ Nível**

- Um item SSS+ (dourado) pode dropar no nível 1
- Um item E (cinza) pode aparecer no nível 500
- O tier define **qualidade**, não o nível mínimo

---

## 2. Sistema de Reencarnação (Estilo MU)

### Como Funciona

| Reencarnação | Nível Reset | Bônus |
|---------------|--------------|-------|
| 0 | 1-100 | Base |
| 1 | 1-100 | +5% stats |
| 2 | 1-100 | +10% stats |
| 3 | 1-100 | +15% stats |
| N | 1-100 | +5% * N |

### Fórmula

```
Nível_Real = (Reencarnação * 100) + Nível_Atual
```

**Exemplo:**
- Reencarnação 5, Nível 50 = Nível Real 550

### Requisitos para Reencarnar

| Requisito | Valor |
|-----------|-------|
| Nível | 100 |
| Gold | Escala com reencarnação |
| Item | Pedra de Reencarnação |
| Quest | Completar quest de reencarnação |

---

## 3. Tiers de Orbes (Independente de Nível)

### Tabela Completa

| Tier | Cor | Chance Base | Modificadores |
|------|-----|-------------|---------------|
| **E** | Cinza | 100% | Nenhum |
| **D** | Branco | 70% | +Reencarnação |
| **C** | Verde | 40% | +Reencarnação, +Elite |
| **B** | Azul | 20% | +Reencarnação, +Elite, +Status |
| **A** | Roxo | 10% | +Reencarnação, +Elite, +Status, +Crítico |
| **S** | Laranja | 5% | Todos acima + Combo |
| **SS** | Vermelho | 2% | Todos acima + Boss |
| **SSS** | Rosa | 0.5% | Todos acima + Raid |
| **SSS+** | Dourado | 0.1% | Todos acima + Evento |

### Modificadores de Chance

| Condição | Bônus |
|----------|-------|
| Reencarnação 1+ | +5% por reencarnação |
| Mob Elite | +15% |
| Mob com Status | +10% |
| Crítico | +5% |
| Combo 10+ | +10% |
| Boss | +20% |
| Raid | +30% |
| Evento especial | +50% |

---

## 4. Tipos de Orbes

### Por Elemento

| Tipo | Cor Extra | Uso |
|------|-----------|-----|
| **Fogo** | Borda vermelha | Craft de fogo |
| **Água** | Borda azul | Craft de água |
| **Terra** | Borda marrom | Craft de terra |
| **Ar** | Borda branca | Craft de ar |
| **Luz** | Borda dourada | Craft sagrado |
| **Trevas** | Borda preta | Craft sombrio |
| **Neutro** | Sem borda | Craft geral |

### Por Origem

| Origem | Bônus |
|--------|-------|
| **Mob comum** | Base |
| **Mob elite** | +1 tier chance |
| **Boss** | +2 tier chance |
| **Raid** | +3 tier chance |
| **Evento** | Tier garantido mínimo |

---

## 5. Requisitos de Uso

### Por Tier

| Tier | Nível Mínimo | Reencarnação Mínima |
|------|----------------|---------------------|
| E-D | 1 | 0 |
| C-B | 20 | 0 |
| A-S | 50 | 1 |
| SS-SSS | 80 | 3 |
| SSS+ | 100 | 5 |

### Por Tipo

| Tipo | Requisito Extra |
|------|-----------------|
| Fogo | Quest de Fogo |
| Luz | Afeto com NPC sagrado |
| Trevas | Completar dungeon sombria |

---

## 6. Exemplo Completo

```
Jogador: Reencarnação 3, Nível 75
Abate: Boss Elite (queimando, crítico, combo 15)

Chance base SSS: 0.5%
+Reencarnação 3: +15% = 15.5%
+Elite: +15% = 30.5%
+Status: +10% = 40.5%
+Crítico: +5% = 45.5%
+Combo: +10% = 55.5%
+Boss: +20% = 75.5%

Resultado: 75.5% chance de SSS (Rosa)
```

---

## 7. Resumo

```
REINCARNAÇÃO (a cada 100 níveis)
        ↓
    +5% stats por reencarnação
        ↓
    Afeta chance de tier de orbe
        ↓
    Tier é independente de nível
```

---

**Documento criado.**
