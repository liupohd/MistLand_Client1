# MistLand - Sistema de Tiers Padrão

**Data:** 01/01/2027

---

## Tabela Padrão de Tiers

**Usar em TODOS os sistemas** (orbes, itens, pets, dungeons, construções)

| Tier | Cor | Chance Base | Requisito Base |
|------|-----|-------------|----------------|
| **E** | Cinza | 100% | Qualquer |
| **D** | Branco | 80% | Nível 5+ |
| **C** | Verde | 50% | Nível 10+ |
| **B** | Azul | 30% | Nível 20+ |
| **A** | Roxo | 15% | Nível 30+ |
| **S** | Laranja | 8% | Nível 40+ |
| **SS** | Vermelho | 3% | Nível 50+ |
| **SSS** | Rosa | 1% | Nível 70+ |
| **SSS+** | Dourado | 0.1% | Boss/Raid |

---

## Ajuste por Reencarnação

### Fórmula de Nível Efetivo

```
Nível_Efetivo = (Reencarnação * 100) + Nível_Atual
```

### Exemplos

| Reencarnação | Nível Atual | Nível Efetivo | Tier Máximo |
|---------------|--------------|----------------|-------------|
| 0 | 50 | 50 | SS |
| 1 | 30 | 130 | SSS+ |
| 2 | 10 | 210 | SSS+ |
| 5 | 1 | 501 | SSS+ |

### Bônus de Chance por Reencarnação

| Reencarnação | Bônus de Chance |
|---------------|------------------|
| 0 | 0% |
| 1 | +5% |
| 2 | +10% |
| 3 | +15% |
| N | +5% * N |

---

## Aplicação por Sistema

### Orbes (Pet SSS)
- Usa tabela padrão
- Modificadores: Elite, Status, Crítico, Combo, Boss, Raid

### Itens
- Usa tabela padrão
- Drop baseado em nível efetivo

### Pets
- Usa tabela padrão
- Raridade do pet = tier

### Dungeons
- Usa tabela padrão
- Tier da DG = dificuldade

### Construções
- Usa tabela padrão
- Rank da construção = tier

---

## Resumo

```
TABELA PADRÃO (E até SSS+)
        ↓
    Aplicada em todos os sistemas
        ↓
    Ajustada por Nível Efetivo
        ↓
    Nível Efetivo = (Reencarnação * 100) + Nível
```

---

**Documento padrão criado.**
