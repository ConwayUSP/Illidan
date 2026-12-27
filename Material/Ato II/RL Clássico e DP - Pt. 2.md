# RL Clássico e DP - Pt. 2: Políticas e Funções de Valor

Tendo a ideia de **MDP** um pouco mais esclarecida na nossa mente, podemos partir para a **construção e avaliação de políticas**.

## Definindo Política

O que seria uma **Política**? Podemos dizer que seria uma estratégia de decisão do nosso agente, de modo que, em certas situações, ele será orientado a tomar certas decisões. Essa orientação pode ser **determinística** ou **estocástica**. Como assim?

Falando de maneira matemática, uma **política determinística** é uma função que mapeia em ações o subconjunto de estados não terminais (ao falar de políticas, $S$ se refere a esses estados). Neste caso, essas ações seriam, justamente, aquelas que **sempre** seriam tomadas pelo agente quando ele perceber cada estado que foi mapeado.

<br>

```math
\pi : S \to A, \quad \pi(s) = a \quad (\text{ou } \pi(s, n) = a \text{ no horizonte finito}).
```

<br>

Diferentemente, uma **política estocástica** funciona como uma **distribuição de probabilidade**. Para cada estado $s \in S$, ela define uma distribuição de probabilidade sobre as ações disponíveis $A(s)$, cuja soma é $1$.

<br>

```math
\begin{aligned}
\pi(a \mid s) &= \Pr(a_t = a \mid s_t = s), \quad \text{com } \pi(a \mid s) \in [0, 1] \\[1em]
\sum_{a \in A(s)} \pi(a \mid s) &= 1, \quad \text{para todo } s \in S.
\end{aligned}
```

<br>

Funciona assim: dado que estou no estado $s$, qual a probabilidade de eu tomar a ação $a$? 

Ou seja, para cada estado, vai existir uma distribuição sobre o conjunto de cada uma das ações possíveis. Logo, a escolha da ação é estocástica/aleatória.

Observe que a política determinística é um caso particular da estocástica. Reflita sobre isso.

### Política Estacionária vs. Não Estacionária

Além de ser determinística ou estocástica, uma política também pode ser classificada quanto à dependência do tempo:

- **Política estacionária:** não depende da etapa ou instante de tempo — a decisão é função apenas do estado atual $s$. É o caso usual em **horizontes infinitos ou indeterminados** (ex.: $`\pi(s)`$ ou $`\pi(a \mid s)`$).
- **Política não estacionária:** varia conforme a etapa $n$ (ou o tempo $t$) em que o agente se encontra. É necessária em **horizontes finitos**, pois a melhor ação em um mesmo estado $s$ pode mudar dependendo de quantos passos ainda restam até o fim (ex.: $`\pi(s, n)`$ ou $`\pi_n(a \mid s)`$).

<br>

```math
\begin{aligned}
\text{Estacionária:} &\quad \pi : S \to A, \quad \pi(s) = a \\[1em]
\text{Não estacionária:} &\quad \pi : S \times \{0, \dots, N - 1\} \to A, \quad \pi(s, n) = a
\end{aligned}
```

<br>

## Do Retorno $G_t$ à Avaliação de uma Política

Agora que já definimos o que é uma política, vamos combinar o que aqui foi elaborado com conceitos da parte anterior para chegarmos na parte de avaliação de política.

Uma política pode ter qualquer objetivo arbitrário. Uma maneira de verificar seus resultados e comparar diferentes estratégias de decisão em um **MDP** é observar a quantidade de recompensa acumulada pelo agente ao seguir cada uma. Geralmente, buscamos maximizar o retorno.

Como o ambiente e a escolha de ações podem ser estocásticos, o retorno acumulado $G_t$ é uma variável aleatória.

Como não podemos maximizar diretamente uma variável aleatória, tomamos o **valor esperado** do retorno $G_t$ condicionado ao estado atual e à política $\pi$:

<br>

```math
V^\pi(s) = \mathbb{E}_\pi[G_t \mid s_t = s] = \mathbb{E}[G_t \mid s_t = s, \pi].
```

<br>

Assim, definimos o **valor de um estado $s$** sob uma política $\pi$ como o retorno esperado $G_t$ iniciando em $s$ e seguindo $\pi$ em diante. 

De maneira semelhante, nós definimos o valor de tomar a ação $a$ num estado $s$ sob a política $\pi$, denotado por $Q^\pi(s, a)$, como o retorno esperado iniciando em $s$, tomando a ação $a$ e, posteriormente, seguindo a política $\pi$ em diante.


<br>

```math
Q^{\pi}(s, a) = \mathbb{E}_{\pi}[G_t \mid s_t = s, a_t = a] = \mathbb{E}[G_t \mid s_t = s, a_t = a, \pi]
```

<br>

Chamamos $Q^\pi(s, a)$ de **Função Ação-Valor para a política $\pi$**. 

Você pode acabar questionando qual a utilidade de $Q^\pi(s, a)$, já que ela aparentemente não é muito diferente de $V^\pi(s)$. Vamos elucidar um pouco melhor esse ponto nos próximos capítulos.

## Avaliação de Política: Horizonte Finito

Então, descrevendo um pouco melhor, como podemos realizar a avaliação de uma política?

Considere primeiro o **horizonte finito**. A partir de uma etapa $`n \in \{0, \dots, N - 1\}`$, o retorno é $`G_n = \sum_{t=n}^{N-1} r_t`$. Assim:

<br>

```math
V^{\pi}(s, n) = \mathbb{E} \left[ \sum_{t=n}^{N-1} r_t \;\middle|\; s_n = s, \pi \right] = \sum_{t=n}^{N-1} \mathbb{E}[r_t \mid s_n = s, \pi].
```

<br>

Podemos fazer o mesmo para a **Função Ação-Valor**:

<br>

```math
Q^{\pi}(s, a, n) = \mathbb{E} \left[ \sum_{t=n}^{N-1} r_t \;\middle|\; s_n = s, a_n = a, \pi \right] = \sum_{t=n}^{N-1} \mathbb{E}[r_t \mid s_n = s, a_n = a, \pi].
```

<br>

- $s_n = s$ indica o estado na etapa $n$.
- $a_n = a$ indica a ação tomada naquele estado e naquela etapa.
- Pela linearidade da esperança, o valor total equivale à soma das recompensas esperadas em cada um dos passos restantes.

Separando a primeira recompensa das demais, obtemos as **equações de Bellman para a política $\pi$**:

<br>

```math
\begin{aligned}
V^{\pi}(s, n) &= \sum_{a \in A(s)} \pi_n(a \mid s) \, Q^{\pi}(s, a, n) \\[1em]
Q^{\pi}(s, a, n) &= \sum_{s' \in S} T(s, a, s') \Big[ R(s, a, s') + V^{\pi}(s', n + 1) \Big]
\end{aligned}
```

<br>

Partindo de $V^{\pi}(s, N) = 0$, calculamos os valores de trás para frente.

## Avaliação de Política: Horizonte Infinito

No **horizonte infinito ou indeterminado**, com fator de desconto $\gamma$ e uma política estacionária, as equações de Bellman ficam:

<br>

```math
\begin{aligned}
V^{\pi}(s) &= \sum_{a \in A(s)} \pi(a \mid s) \, Q^{\pi}(s, a) \\[1em]
Q^{\pi}(s, a) &= \sum_{s' \in S} T(s, a, s') \Big[ R(s, a, s') + \gamma V^{\pi}(s') \Big]
\end{aligned}
```

<br>

## Políticas Ótimas

Geralmente, quando estamos resolvendo algum problema nesta área, queremos obter uma política que alcança uma grande quantidade de recompensa no decorrer do processo. Com isso em mente, **Sutton & Barto** descrevem que uma política $\pi$ é definida como melhor que ou igual a uma outra política $\pi'$ se o seu retorno esperado é maior que ou igual ao de $\pi'$ para todos os estados. 

Assim, dizemos que $`\pi \geq \pi'`$ se, e somente se, $`V^{\pi}(s) \geq V^{\pi'}(s)`$ para todo $s \in S$. No horizonte finito, a condição é $`V^{\pi}(s, n) \geq V^{\pi'}(s, n)`$ para todo estado $s$ e toda etapa $n$.

Sempre teremos pelo menos uma política que assume esse posto de melhor que ou igual a todas as outras. Essa é a **Política Ótima**. Nós denotamos as políticas ótimas como $\pi^{\ast}$.

Elas compartilham a mesma Função Valor, denominada **Função Valor Ótima**, denotada como $V^{\ast}$. Temos, também, a **Função Ação-Valor Ótima**, denotada como $Q^{\ast}$.

## Equações de Otimalidade: Horizonte Finito

Para uma política ótima $\pi^{\ast}$ a partir da etapa $n$ no estado $s$, temos:

<br>

```math
\begin{aligned}
V^{\ast}(s, n) &= \mathbb{E} \left[ \sum_{t=n}^{N-1} r_t \;\middle|\; s_n = s, \pi^{\ast} \right] \\[1em]
&= \mathbb{E}[r_n \mid s_n = s, \pi^{\ast}] + \mathbb{E} \left[ \sum_{t=n+1}^{N-1} r_t \;\middle|\; s_n = s, \pi^{\ast} \right] \\[1em]
&= \mathbb{E}[r_n \mid s_n = s, \pi^{\ast}] + \sum_{s' \in S} T(s, \pi^{\ast}(s, n), s') \, \mathbb{E} \left[ \sum_{t=n+1}^{N-1} r_t \;\middle|\; s_{n+1} = s', \pi^{\ast} \right]
\end{aligned}
```

<br>

Reconhecendo a definição recursiva de $V^{\ast}(s', n + 1)$ e aplicando o **princípio da otimalidade de Bellman** (uma política ótima escolhe a melhor ação agora e segue agindo de forma ótima), podemos maximizar sobre as ações $a \in A$:

<br>

```math
\begin{aligned}
V^{\ast}(s, n) &= \mathbb{E}[r_n \mid s_n = s, \pi^{\ast}] + \sum_{s' \in S} T(s, \pi^{\ast}(s, n), s') \, V^{\ast}(s', n + 1) \\[1em]
&= \sum_{s' \in S} T(s, \pi^{\ast}(s, n), s') \Big[ R(s, \pi^{\ast}(s, n), s') + V^{\ast}(s', n + 1) \Big] \\[1em]
&= \max_{a \in A} \left\{ \sum_{s' \in S} T(s, a, s') \Big[ R(s, a, s') + V^{\ast}(s', n + 1) \Big] \right\}
\end{aligned}
```

<br>

Expandindo o somatório e considerando a recompensa esperada imediata $R(s, a)$:

<br>

```math
\begin{aligned}
V^{\ast}(s, n) &= \max_{a \in A} \left\{ \sum_{s' \in S} T(s, a, s') \, R(s, a, s') + \sum_{s' \in S} T(s, a, s') \, V^{\ast}(s', n + 1) \right\} \\[1em]
&= \max_{a \in A} \left\{ R(s, a) + \sum_{s' \in S} T(s, a, s') \, V^{\ast}(s', n + 1) \right\}
\end{aligned}
```

<br>

Esta relação recursiva (Bellman) nos permite calcular $V^{\ast}(s, n)$ retroativamente a partir da etapa final $N$, onde $V^{\ast}(s, N) = 0$.

A última linha do desenvolvimento anterior permite definir a **política ótima** por:

<br>

```math
\pi^{\ast}(s, n) = \arg\max_{a \in A} \left\{ R(s, a) + \sum_{s' \in S} T(s, a, s') \, V^{\ast}(s', n + 1) \right\}.
```

<br>

No horizonte finito, a ação ótima depende tanto do estado atual $s$ quanto da etapa $n$. Calculados os valores $V^{\ast}(s, n)$ retroativamente, a política $\pi^{\ast}(s, n)$ é obtida diretamente.

Temos, também, o desenvolvimento para $Q^{\ast}$:

<br>

```math
\begin{aligned}
Q^{\ast}(s, a, n) &= \mathbb{E} \left[ r_n + \max_{a' \in A} Q^{\ast}(s_{n+1}, a', n + 1) \;\middle|\; s_n = s, a_n = a \right] \\[1em]
&= \sum_{s' \in S} T(s, a, s') \Big[ R(s, a, s') + \max_{a' \in A} Q^{\ast}(s', a', n + 1) \Big] \\[1em]
&= R(s, a) + \sum_{s' \in S} T(s, a, s') \max_{a' \in A} Q^{\ast}(s', a', n + 1).
\end{aligned}
```

<br>

A recursão é calculada retroativamente, partindo de $Q^{\ast}(s, a, N) = 0$.

As duas funções ótimas se relacionam da seguinte forma:

<br>

```math
V^{\ast}(s, n) = \max_{a \in A} Q^{\ast}(s, a, n), \qquad \pi^{\ast}(s, n) = \arg\max_{a \in A} Q^{\ast}(s, a, n).
```

<br>

Aqui fica clara a utilidade de $Q^{\ast}$: com ela, escolhemos a ação ótima diretamente, sem precisar consultar $T$ e $R$ na hora da decisão.

## Equações de Otimalidade: Horizonte Infinito

Podemos fazer o mesmo desenvolvimento das equações de otimalidade para quando temos um **horizonte indeterminado ou infinito** com um fator de desconto $\gamma$:

<br>

```math
\begin{aligned}
V^{\ast}(s) &= \mathbb{E} \left[ \sum_{t=0}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s, \pi^{\ast} \right] \\[1em]
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^{\ast}] + \mathbb{E} \left[ \sum_{t=1}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s, \pi^{\ast} \right] \\[1em]
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^{\ast}] + \sum_{s' \in S} T(s, \pi^{\ast}(s), s') \, \mathbb{E} \left[ \sum_{t=1}^{\infty} \gamma^t r_t \;\middle|\; s_1 = s', \pi^{\ast} \right]
\end{aligned}
```

<br>

Fatorando $\gamma$, deslocando o índice temporal e reconhecendo $V^{\ast}(s')$:

<br>

```math
\begin{aligned}
V^{\ast}(s) &= \mathbb{E}[r_0 \mid s_0 = s, \pi^{\ast}] + \gamma \sum_{s' \in S} T(s, \pi^{\ast}(s), s') \, \mathbb{E} \left[ \sum_{t=0}^{\infty} \gamma^t r_t \;\middle|\; s_0 = s', \pi^{\ast} \right] \\[1em]
&= \mathbb{E}[r_0 \mid s_0 = s, \pi^{\ast}] + \gamma \sum_{s' \in S} T(s, \pi^{\ast}(s), s') \, V^{\ast}(s')
\end{aligned}
```

<br>

Substituindo a recompensa imediata esperada e maximizando sobre as ações $a \in A$:

<br>

```math
\begin{aligned}
V^{\ast}(s) &= R(s, \pi^{\ast}(s)) + \gamma \sum_{s' \in S} T(s, \pi^{\ast}(s), s') \, V^{\ast}(s') \\[1em]
&= \max_{a \in A} \left\{ R(s, a) + \gamma \sum_{s' \in S} T(s, a, s') \, V^{\ast}(s') \right\}.
\end{aligned}
```

<br>

Para horizontes infinitos ou indeterminados, a função valor ótima $V^{\ast}(s)$ satisfaz um sistema estacionário de equações não lineares.

Temos, também, a versão de $Q^{\ast}$:

<br>

```math
\begin{aligned}
Q^{\ast}(s, a) &= \mathbb{E} \left[ r_t + \gamma \max_{a' \in A} Q^{\ast}(s_{t+1}, a') \;\middle|\; s_t = s, a_t = a \right] \\[1em]
&= \sum_{s' \in S} T(s, a, s') \Big[ R(s, a, s') + \gamma \max_{a' \in A} Q^{\ast}(s', a') \Big] \\[1em]
&= R(s, a) + \gamma \sum_{s' \in S} T(s, a, s') \max_{a' \in A} Q^{\ast}(s', a').
\end{aligned}
```

<br>

E a relação entre as duas funções:

<br>

```math
V^{\ast}(s) = \max_{a \in A} Q^{\ast}(s, a), \qquad \pi^{\ast}(s) = \arg\max_{a \in A} Q^{\ast}(s, a).
```

<br>

---

## Referências & Agradecimentos

### Referências

- **SUTTON, R. S.; BARTO, A. G.** *Reinforcement Learning: An Introduction*. Second Edition. MIT Press, 2018. (Principal referência teórica para políticas, funções de valor e equações recursivas de Bellman em horizontes finito e infinito.)
- **DEGROOT, M. H.; SCHERVISH, M. J.** *Probability and Statistics*. 4th edition. Addison Wesley, 2011. (Referência complementar para os fundamentos de esperança e sua linearidade aplicados à avaliação de políticas.)

### Agradecimentos

- Agradecimento especial ao [Professor Doutor Valdinei Freire](https://www.each.usp.br/valdinei/) (EACH-USP), cujo material serviu de apoio para a construção do Ato II deste projeto.
- Aos autores e colaboradores do projeto **Illidan** listados no [README](../../README.md): [Lucas Neves Souza](https://github.com/fatorarpolinomio) e [Letícia Sati](https://github.com/sati-dev2007).
