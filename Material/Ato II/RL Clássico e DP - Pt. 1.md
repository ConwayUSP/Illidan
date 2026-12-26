# RL Clássico e DP - Pt. 1: Processos Markovianos de Decisão

Agora, com a base necessária, podemos começar a pensar no que seriam os **Processos Markovianos de Decisão (Markovian Decision Process - MDP)**.

## Algumas Noções

Estudar **MDPs** é estudar **situações e possibilidades**. Quando entendemos esses pontos a respeito do que estabelecemos como objeto de estudo, entendemos como funciona o nosso **mundo**. Quando temos em mente a **dinâmica** do nosso mundo, podemos começar a realizar os nossos planejamentos, de modo a otimizar nossos benefícios naquele contexto.

Definir uma entidade que **vivencia o mundo**, tomando **decisões sequenciais (encadeadas)** com diferentes resultados possíveis, é definir um **agente**. Esse agente pode ser uma espécie de "robô", que controla um personagem de um jogo, por exemplo.

São chamadas de **estados** as **situações** nas quais o **agente** pode acabar se encontrando. Suas decisões são **ações tomadas** deles. 

Cada ação tomada pode fazer, ou não, com que o agente **transite** para um estado diferente, uma nova situação. Cada uma dessas transições produz uma **recomensa** para o agente, a qual, dentre outras coisas, indica o quão bom é estar naquele estado.

## Definindo um MDP

Então, no fim das contas, como se define um **MDP**? Um **Processo Markoviano de Decisão** é definido por uma **tupla** $\langle \mathcal{S}, \mathcal{A}, T, R \rangle$ onde:

  - $s \in \mathcal{S}$ são estados possíveis;
  - $a \in \mathcal{A}$ são ações possíveis;
  - $T : \mathcal{S} \times \mathcal{A} \times \mathcal{S} \to [0, 1]$ é a função de transição; e
  - $R : \mathcal{S} \times \mathcal{A} \times \mathcal{S} \to \mathbb{R}$ é a função recompensa.

  Além disso, precisamos definir a **Propriedade de Markov**. Ela descreve que *o futuro depende unicamente do presente*. No caso, quando estamos descrevendo o nosso processo estocástico, as probabilidades referentes às transições para estados futuros têm como condição (pense em probabilidade condicional aqui) **unica e exclusivamente** o estado no qual o agente se encontra atualmente. Isso é muito importante e é a máxima que irá nos guiar de agora em diante.

## A Interface Agente-Ambiente

Durante um **processo de tomada de decisão sequencial**, por parte de um **agente**, temos a sua interação com o ambiente através da escolha de ações. Cada "momento", ou unidade de tempo, que decorre durante o processo é chamado de **episódio**.

<img src="assets/Interface.png" width=400>

Observando a imagem acima, é possível perceber o ciclo:

1) No momento `t`, o agente no estado `St` toma a ação `At`;

2) Interagindo com o ambiente, essa ação faz com que o agente transite, no próximo episódio `t+1`, para o próximo estado `S(t+1)` com probabilidade Pr(s(t+1) = s' | at = a, st = s) = T (s, a, s'), produzindo a recompensa `R(t+1)`;

3) E, assim sucessivamente.

No caso, o agente e o ambiente interagem em cada **sequência discreta de tempo**, `t = 0, 1, 2, ...`. O MDP e o agente, juntos, formam uma **trajetória** ou uma **sequência** que começa da seguinte maneira:

`S0, A0, R1, S1, A1, R2, S2, A2, R3, ...`

Um agente que escolhe as ações at deve fazer isso de modo a buscar recompensas
positivas e evitar recompensas negativas.

## Dinâmica do Ambiente e a Função T

Como foi mostrado acima, a função de transição **T (s, a, s')** pode ser expressa na notação de probabilidade condicional p(s' | s, a).

**p** especifica uma distribuição de probabilidade para cada escolha de **s** e **a**, isto é,
que:

```math
\sum_{s' \in S} p(s' \mid s, a) = 1, \quad \text{para todo } s \in S, \; a \in A(s).
```

### Caracterização da Dinâmica

Em um processo de decisão de Markov, as probabilidades fornecidas pela função de transição
**caracterizam completamente a dinâmica do ambiente**.

## Horizontes

Com relação ao horizonte para o qual se estende o processo, pode-se ter três
opções: **horizonte finito**, **horizonte infinito** e **horizonte indeterminado**.

1) **Horizonte finito**: é definido um horizonte máximo N, de tal forma que o
processo continua enquanto t ≤ N.

2) **Horizonte infinito**: o processo nunca para.

3) **Horizonte indeterminado**: considera-se estados absorvedores, usualmente
um conjunto de estados metas G, de tal forma que o processo acaba quando
St ∈ G.

## Variações da Função Recompensa

Uma variação bastante encontrada nos trabalhos é com relação ao **argumento da função recompensa**.

Nos trabalhos, é bastante comum encontrar as seguintes variações:
- $R : S \times A \rightarrow \mathbb{R}$ (depende apenas do estado atual e da ação); e
- $R : S \rightarrow \mathbb{R}$ (depende apenas do estado).

### **Recompensa Estocástica**

Finalmente, pode-se considerar uma **recompensa estocástica**, na qual a recompensa $r_t$ no tempo $t$ vem de uma distribuição de probabilidade:

```math
$$\Pr(r_t = x \mid s_t = s, a_t = a, s_{t+1} = s').$$
```

## Retornos e Episódios

De modo geral, buscamos maximizar o retorno esperado, em que o retorno,
denotado por Gt , é definido como uma função específica da sequência de
recompensas.

No caso mais simples, o retorno é a soma das recompensas:

```math
$$G_t = R_{t+1} + R_{t+2} + R_{t+3} + \cdots + R_T$$
```

onde T é um passo de tempo final (tarefas episódicas).

### Retorno Descontado para Tarefas Contínuas

A última formulação de retorno é problemática para **tarefas contínuas** porque a etapa de tempo final seria $T = \infty$.

Para esse tipo de cenário, o conceito adicional de que precisamos é o de **desconto**:

```math
$$G_t = R_{t+1} + \gamma R_{t+2} + \gamma^2 R_{t+3} + \cdots = \sum_{k=0}^{\infty} \gamma^k R_{t+k+1},$$
```

onde $\gamma$ é um parâmetro, $0 \le \gamma \le 1$, denominado **taxa de desconto**.

Essa taxa de desconto faz com que tenhamos **a convergência para um valor**.

---

## Referências & Agradecimentos

### Referências

- **SUTTON, R. S.; BARTO, A. G.** *Reinforcement Learning: An Introduction*. Second Edition. MIT Press, 2018. (Principal referência teórica para Processos Markovianos de Decisão, interface agente-ambiente, dinâmica de transição e retornos descontados.)
- **DEGROOT, M. H.; SCHERVISH, M. J.** *Probability and Statistics*. 4th edition. Addison Wesley, 2011. (Referência complementar para os conceitos de probabilidade condicional e recompensas estocásticas.)

### Agradecimentos

- Agradecimento especial ao [Professor Doutor Valdinei Freire](https://www.each.usp.br/valdinei/) (EACH-USP), cujo material serviu de apoio para a construção do Ato II deste projeto.
- Aos autores e colaboradores do projeto **Illidan** listados no [README](../../README.md): [Lucas Neves Souza](https://github.com/fatorarpolinomio) e [Letícia Sati](https://github.com/sati-dev2007).
