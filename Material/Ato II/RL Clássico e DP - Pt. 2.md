# RL Clássico e DP - Pt. 2: Políticas e Funções de Valor

## Avaliação de Política: Horizonte Finito

Considere primeiro o **horizonte finito**, substituindo $G_0 = \sum_{t=0}^{N-1} r_t$ na definição de $V^\pi(s)$:

<br>

```math
V^\pi(s) = \mathbb{E} \left[ \sum_{t=0}^{N-1} r_t \;\middle|\; s_0 = s, \pi \right] = \sum_{t=0}^{N-1} \mathbb{E}[r_t \mid s_0 = s, \pi].
```

<br>

- $s_0 = s$ indica o estado inicial no instante $t = 0$.
- Pela linearidade da esperança, o valor total equivale à soma das recompensas esperadas em cada passo $t \in \{0, \dots, N - 1\}$.

## Desenvolvimento da Função Valor Ótima

Para uma política ótima $\pi^{\ast}$ a partir da etapa $n$ no estado $s$, temos:

<br>

```math
\begin{aligned}
V^*(s, n) &= \mathbb{E} \left[ \sum_{t=n}^{N-1} r_t \;\middle|\; s_n = s, \pi^* \right] \\[1em]
&= \mathbb{E}[r_n \mid s_n = s, \pi^*] + \mathbb{E} \left[ \sum_{t=n+1}^{N-1} r_t \;\middle|\; s_n = s, \pi^* \right] \\[1em]
&= \mathbb{E}[r_n \mid s_n = s, \pi^*] + \sum_{s' \in S} T(s, \pi^*(s, n), s') \, \mathbb{E} \left[ \sum_{t=n+1}^{N-1} r_t \;\middle|\; s_{n+1} = s', \pi^* \right]
\end{aligned}
```

<br>

Reconhecendo a definição recursiva de $V^{\ast}(s', n + 1)$ e maximizando sobre as ações $a \in A$:

<br>

```math
\begin{aligned}
V^*(s, n) &= \mathbb{E}[r_n \mid s_n = s, \pi^*] + \sum_{s' \in S} T(s, \pi^*(s, n), s') \, V^*(s', n + 1) \\[1em]
&= \sum_{s' \in S} T(s, \pi^*(s, n), s') \Big[ R(s, \pi^*(s, n), s') + V^*(s', n + 1) \Big] \\[1em]
&= \max_{a \in A} \left\{ \sum_{s' \in S} T(s, a, s') \Big[ R(s, a, s') + V^*(s', n + 1) \Big] \right\}
\end{aligned}
```

<br>

Expandindo o somatório e considerando a recompensa esperada imediata $R(s, a)$:

<br>

```math
\begin{aligned}
V^*(s, n) &= \max_{a \in A} \left\{ \sum_{s' \in S} T(s, a, s') \, R(s, a, s') + \sum_{s' \in S} T(s, a, s') \, V^*(s', n + 1) \right\} \\[1em]
&= \max_{a \in A} \left\{ R(s, a) + \sum_{s' \in S} T(s, a, s') \, V^*(s', n + 1) \right\}
\end{aligned}
```

<br>

Esta relação recursiva (Bellman) nos permite calcular $V^{\ast}(s, n)$ retroativamente a partir da etapa final $N$, onde $V^{\ast}(s, N) = 0$.

A última linha do desenvolvimento anterior permite definir a **política ótima** por:

<br>

```math
\pi^*(s, n) = \arg\max_{a \in A} \left\{ R(s, a) + \sum_{s' \in S} T(s, a, s') \, V^*(s', n + 1) \right\}.
```

<br>

No horizonte finito, a ação ótima depende tanto do estado atual $s$ quanto da etapa $n$. Calculados os valores $V^{\ast}(s, n)$ retroativamente, a política $\pi^{\ast}(s, n)$ é obtida diretamente.

## Avaliação de Política: Horizonte Infinito

Podemos fazer o mesmo desenvolvimento acima para quando temos um **horizonte indeterminado ou infinito** com um fator de desconto $\gamma$:

<br>

```math
\begin{aligned}
V^*(s) &= \mathbb{E} \left[ \sum_{t=0}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s, \pi^* \right] \\[1em]
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \mathbb{E} \left[ \sum_{t=1}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s, \pi^* \right] \\[1em]
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \sum_{s' \in S} T(s, \pi^*(s), s') \, \mathbb{E} \left[ \sum_{t=1}^{\infty} \gamma^t r_t \;\middle|\; s_1 = s', \pi^* \right]
\end{aligned}
```

<br>

Fatorando $\gamma$, deslocando o índice temporal e reconhecendo $V^{\ast}(s')$:

<br>

```math
\begin{aligned}
V^*(s) &= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \gamma \sum_{s' \in S} T(s, \pi^*(s), s') \, \mathbb{E} \left[ \sum_{t=0}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s', \pi^* \right] \\[1em]
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \gamma \sum_{s' \in S} T(s, \pi^*(s), s') \, V^*(s')
\end{aligned}
```

<br>

Substituindo a recompensa imediata esperada e maximizando sobre as ações $a \in A$:

<br>

```math
\begin{aligned}
V^*(s) &= R(s, \pi^*(s)) + \gamma \sum_{s' \in S} T(s, \pi^*(s), s') \, V^*(s') \\[1em]
&= \max_{a \in A} \left\{ R(s, a) + \gamma \sum_{s' \in S} T(s, a, s') \, V^*(s') \right\}.
\end{aligned}
```

<br>

Para horizontes infinitos ou indeterminados, a função valor ótima $V^{\ast}(s)$ satisfaz um sistema estacionário de equações não lineares.

---

## Referências & Agradecimentos

### Referências

- **SUTTON, R. S.; BARTO, A. G.** *Reinforcement Learning: An Introduction*. Second Edition. MIT Press, 2018. (Principal referência teórica para políticas, funções de valor e equações recursivas de Bellman em horizontes finito e infinito.)
- **DEGROOT, M. H.; SCHERVISH, M. J.** *Probability and Statistics*. 4th edition. Addison Wesley, 2011. (Referência complementar para os fundamentos de esperança e sua linearidade aplicados à avaliação de políticas.)

### Agradecimentos

- Agradecimento especial ao [Professor Doutor Valdinei Freire](https://www.each.usp.br/valdinei/) (EACH-USP), cujo material serviu de apoio para a construção do Ato II deste projeto.
- Aos autores e colaboradores do projeto **Illidan** listados no [README](../../README.md): [Lucas Neves Souza](https://github.com/fatorarpolinomio) e [Letícia Sati](https://github.com/sati-dev2007).
