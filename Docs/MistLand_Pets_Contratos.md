# MistLand - Sistema de Pets: Contratos e Combate

**Data:** 01/01/2027

---

## Contratos

### Tipos de Contrato

| Tipo | Duração | Custo | Benefício |
|------|-----------|-------|-----------|
| **Permanente** | Para sempre | Alto (itens raros) | Pet fica 100% com você |
| **Temporário** | X dias/horas | Médio | Pet por tempo limitado |
| **Aluguel** | Por sessão/uso | Baixo (gold) | Pet emprestado |

### Limitação de UP

**Regra:** Quanto mais pets contratados, mais difícil upar cada um.

| Pets Contratados | Multiplicador de XP |
|------------------|---------------------|
| 1 | 1x |
| 2 | 2x |
| 3 | 3x |
| 4 | 4x |
| 5 | 5x |
| N | Nx |

**Exemplo:** Se precisa 1000 XP pra upar 1 pet, com 4 pets precisa 4000 XP pra cada.

---

## Combate (Estilo Pokémon Ativo)

### Conceito
- Sem turnos
- Pet age sozinho (IA)
- Jogador não escolhe cada ação
- Pet usa poderes automaticamente

### Slots Ativos

| Slot | Tipo | Função |
|------|------|----------|
| **Ataque** | 1 pet | Dano principal do pet |
| **Suporte** | 1 pet | Cura, buff, debuff |
| **Passivos** | Resto | Bônus por contrato (não aparecem) |

### Transformações
- Pet pode ter formas alternativas
- Desbloqueadas por nível ou item
- Mudam poderes e aparência

### Poderes
- Cada pet tem skills próprias
- Usadas automaticamente pela IA
- Cooldown por skill

---

## Fluxo de Combate

1. Jogador entra em combate
2. Pet de Ataque aparece e ataca sozinho
3. Pet de Suporte aparece e buffa/cura
4. Pets passivos dão bônus (ex: +5% dano, +10% defesa)
5. Jogador foca no próprio combate

---

## Exemplos de Passivos

| Pet Passivo | Bônus |
|-------------|-------|
| Farejador | +10% chance de drop |
| Guia | +5% velocidade de movimento |
| Curandeiro | +5% regen de HP |
| Sentinela | Alerta inimigos 10% mais cedo |
| Carregador | +5 slots de inventário |

---

## Resumo

- **Contratos:** Permanente, Temporário, Aluguel
- **UP:** Multiplicador = número de pets
- **Combate:** 1 ataque + 1 suporte ativos, resto passivo
- **IA:** Pet age sozinho, sem turnos

---

**Documento criado.**
