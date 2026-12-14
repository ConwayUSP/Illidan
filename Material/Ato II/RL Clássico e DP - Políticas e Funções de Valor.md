# Políticas e Funções de Valor

## Avaliação de Política: Horizonte Finito

Considere primeiro o **horizonte finito**, substituindo $G_0 = \sum_{t=0}^{N-1} r_t$ na definição de $V^\pi(s)$:

```math
$$V^\pi(s) = \mathbb{E} \left[ \sum_{t=0}^{N-1} r_t \;\middle|\; s_0 = s, \pi \right] = \sum_{t=0}^{N-1} \mathbb{E}[r_t \mid s_0 = s, \pi].$$
```

- $s_0 = s$ indica o estado inicial no instante $t = 0$.
- Pela linearidade da esperança, o valor total equivale à soma das recompensas esperadas em cada passo $t \in \{0, \dots, N - 1\}$.

## Desenvolvimento da Função Valor Ótima

Para uma política ótima $\pi^*$ a partir da etapa $n$ no estado $s$, temos:

```math
$$
\begin{aligned}
V^*(s, n) &= \mathbb{E} \left[ \sum_{t=n}^{N-1} r_t \;\middle|\; s_n = s, \pi^* \right] \\
&= \mathbb{E}[r_n \mid s_n = s, \pi^*] + \mathbb{E} \left[ \sum_{t=n+1}^{N-1} r_t \;\middle|\; s_n = s, \pi^* \right] \\
&= \mathbb{E}[r_n \mid s_n = s, \pi^*] + \sum_{s' \in S} T(s, \pi^*(s, n), s') \, \mathbb{E} \left[ \sum_{t=n+1}^{N-1} r_t \;\middle|\; s_{n+1} = s', \pi^* \right]
\end{aligned}
$$
```

Reconhecendo a definição recursiva de $V^*(s', n + 1)$ e maximizando sobre as ações $a \in A$:

```math
$$
\begin{aligned}
V^*(s, n) &= \mathbb{E}[r_n \mid s_n = s, \pi^*] + \sum_{s' \in S} T(s, \pi^*(s, n), s') \, V^*(s', n + 1) \\
&= \sum_{s' \in S} T(s, \pi^*(s, n), s') \Big[ R(s, \pi^*(s, n), s') + V^*(s', n + 1) \Big] \\
&= \max_{a \in A} \left\{ \sum_{s' \in S} T(s, a, s') \Big[ R(s, a, s') + V^*(s', n + 1) \Big] \right\}
\end{aligned}
$$
```

Expandindo o somatório e considerando a recompensa esperada imediata $R(s, a)$:

```math
$$
\begin{aligned}
V^*(s, n) &= \max_{a \in A} \left\{ \sum_{s' \in S} T(s, a, s') R(s, a, s') + \sum_{s' \in S} T(s, a, s') V^*(s', n + 1) \right\} \\
&= \max_{a \in A} \left\{ R(s, a) + \sum_{s' \in S} T(s, a, s') V^*(s', n + 1) \right\}
\end{aligned}
$$
```

Esta relação recursiva (Bellman) nos permite calcular $V^*(s, n)$ retroativamente a partir da etapa final $N$, onde $V^*(s, N) = 0$.

A última linha do desenvolvimento anterior permite definir a **política ótima** por:

```
$$\pi^*(s, n) = \arg\max_{a \in A} \left\{ R(s, a) + \sum_{s' \in S} T(s, a, s') V^*(s', n + 1) \right\}.$$
```

No horizonte finito, a ação ótima depende tanto do estado atual $s$ quanto da etapa $n$. Calculados os valores $V^*(s, n)$ retroativamente, a política $\pi^*(s, n)$ é obtida diretamente.

## Avaliação de Política: Horizonte Infinito

Podemos fazer o mesmo desenvolvimento acima para quando temos um **horizonte indeterminado ou infinito** com um fator de desconto $\gamma$:

```math
$$
\begin{aligned}
V^*(s) &= \mathbb{E} \left[ \sum_{t=0}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s, \pi^* \right] \\
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \mathbb{E} \left[ \sum_{t=1}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s, \pi^* \right] \\
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \sum_{s' \in S} T(s, \pi^*(s), s') \, \mathbb{E} \left[ \sum_{t=1}^{\infty} \gamma^t r_t \;\middle|\; s_1 = s', \pi^* \right]
\end{aligned}
$$
```

Fatorando $\gamma$, deslocando o índice temporal e reconhecendo $V^*(s')$:

```math
$$
\begin{aligned}
V^*(s) &= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \gamma \sum_{s' \in S} T(s, \pi^*(s), s') \, \mathbb{E} \left[ \sum_{t=0}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s', \pi^* \right] \\
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^*] + \gamma \sum_{s' \in S} T(s, \pi^*(s), s') V^*(s')
\end{aligned}
$$
```

Substituindo a recompensa imediata esperada e maximizando sobre as ações $a \in A$:

$$
\begin{aligned}
V^*(s) &= R(s, \pi^*(s)) + \gamma \sum_{s' \in S} T(s, \pi^*(s), s') V^*(s') \\
&= \max_{a \in A} \left\{ R(s, a) + \gamma \sum_{s' \in S} T(s, a, s') V^*(s') \right\}.
\end{aligned}
$$

Para horizontes infinitos ou indeterminados, a função valor ótima $V^*(s)$ satisfaz um sistema estacionário de equações não lineares.
