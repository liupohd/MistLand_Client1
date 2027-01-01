# MistLand - Transformações e Pet SSS de Carcaças

**Data:** 01/01/2027

---

## 1. Troca de Forma Livre

### Conceito
Pet pode alternar entre **Humanoide** e **Bestial** a qualquer momento.

| Forma | Visual | Benefício |
|-------|--------|-----------|
| **Humanoide** | Mais humano | Skills de suporte, interação social |
| **Bestial** | Animal | Skills de ataque, velocidade |

### Como Trocar
- Botão/atalho no HUD
- Cooldown de 5s entre trocas
- Não pode trocar durante skill

### Exemplo: Lobo

| Forma | Visual | Skills |
|-------|--------|--------|
| Humanoide | Pessoa com orelhas/cauda | Cura, Buff, Falar |
| Bestial | Lobo | Mordida, Investida, Uivo |

---

## 2. Pet SSS: Coletor de Almas

### Conceito
Pet extremamente raro que gera **Orbes** a partir de carcaças de mobs.

| Característica | Valor |
|------------------|-------|
| **Raridade** | SSS |
| **Obtenção** | Quest épica / Drop 0.001% |
| **Função** | 100% Passivo |
| **Requisito** | Estar no Codex (coleção) |

### Como Funciona

1. Jogador abate mob
2. Carcaça aparece
3. Pet SSS (no Codex) processa automaticamente
4. Orbe é gerado baseado no nível do mob

### Tabela de Orbes (E até SSS+)

| Tier | Cor | Chance Base | Requisito |
|------|-----|-------------|-----------|
| **E** | Cinza | 100% | Qualquer abate |
| **D** | Branco | 80% | Mob nível 5+ |
| **C** | Verde | 50% | Mob nível 10+ |
| **B** | Azul | 30% | Mob nível 20+ |
| **A** | Roxo | 15% | Mob nível 30+ |
| **S** | Laranja | 8% | Mob nível 40+ |
| **SS** | Vermelho | 3% | Mob nível 50+ |
| **SSS** | Rosa | 1% | Mob nível 70+ |
| **SSS+** | Dourado | 0.1% | Boss / Raid |

### Modificadores

| Condição | Bônus |
|----------|-------|
| Mob elite | +20% tier |
| Mob com status (queimando, etc) | +10% tier |
| Crítico no abate | +5% tier |
| Combo 10+ | +15% tier |
| Pet com afeto 100 | +10% tier |

### Exemplo

```
Abate: Lobo Elite nível 45 (queimando, crítico)
Base: Laranja (S) = 8%
+Elite: 8% + 20% = 28%
+Status: 28% + 10% = 38%
+Crítico: 38% + 5% = 43%
Resultado: 43% chance de Vermelho (SS)
```

---

## 3. Uso dos Orbes

| Orbe | Uso |
|------|-----|
| **E-D** | Craft básico, vender |
| **C-B** | Craft intermediário |
| **A-S** | Craft avançado, upgrade pet |
| **SS-SSS** | Craft lendário, transformação |
| **SSS+** | Itens únicos, craft mítico |

---

## 4. Codex (Coleção)

### Conceito
Ter o pet no Codex ativa o passivo, mesmo sem estar contratado.

| Status | Efeito |
|--------|--------|
| **Não descoberto** | Nenhum |
| **Descoberto** | Passivo 50% |
| **Contratado** | Passivo 100% |
| **Afeto 100** | Passivo 120% |

### Pet SSS no Codex
- Apenas ter descoberto já gera orbes
- Contratar aumenta chances
- Afeto máximo dá bônus extra

---

## 5. Resumo

```
ABATE → CARCAÇA → PET SSS (CODEX) → ORBE (E até SSS+)
                          ↓
                    Tier baseado em:
                    - Nível do mob
                    - Status
                    - Crítico
                    - Combo
```

---

**Documento atualizado com tiers E-SSS+.**
