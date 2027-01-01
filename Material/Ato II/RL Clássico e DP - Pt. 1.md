# RL Clássico e DP - Pt. 1: Processos Markovianos de Decisão

Agora, com a base necessária, podemos começar a pensar no que seriam os **Processos Markovianos de Decisão (Markov Decision Process - MDP)**.

## Algumas Noções

Estudar **MDPs** é estudar **situações e possibilidades**. Quando entendemos esses pontos a respeito do que estabelecemos como objeto de estudo, entendemos como funciona o nosso **mundo**. Quando temos em mente a **dinâmica** do nosso mundo, podemos começar a realizar os nossos planejamentos, de modo a otimizar nossos benefícios naquele contexto.

Definir uma entidade que **vivencia o mundo**, tomando **decisões sequenciais (encadeadas)** com diferentes resultados possíveis, é definir um **agente**. Esse agente pode ser uma espécie de "robô", que controla um personagem de um jogo, por exemplo.

São chamadas de **estados** as **situações** nas quais o **agente** pode acabar se encontrando. Suas decisões são as **ações tomadas por ele** a partir desses estados.

Cada ação tomada pode fazer, ou não, com que o agente **transite** para um estado diferente, uma nova situação. Cada uma dessas transições produz uma **recompensa** para o agente, a qual indica o quão boa foi aquela **transição imediata** (no curto prazo).

## Definindo um MDP

Então, no fim das contas, como se define um **MDP**? Um **Processo Markoviano de Decisão** é definido por uma **tupla** $\langle S, A, T, R \rangle$ (ou $\langle S, A, T, R, \gamma \rangle$, quando há fator de desconto) onde:

- $s \in S$ são os estados possíveis;
- $a \in A$ são as ações possíveis;
- $T : S \times A \times S \to [0, 1]$ é a função de transição; e
- $R : S \times A \times S \to \mathbb{R}$ é a função recompensa.

Além disso, precisamos definir a **Propriedade de Markov**. Ela descreve que *o futuro depende unicamente do presente*: dado o estado atual e a ação escolhida, o próximo estado independe de todo o histórico anterior. Ou seja, as probabilidades de transição dependem **única e exclusivamente** do par $(S_t, A_t)$ atual:

<br>

```math
\Pr(S_{t+1} = s' \mid S_t, A_t, S_{t-1}, A_{t-1}, \dots, S_0, A_0) = \Pr(S_{t+1} = s' \mid S_t, A_t).
```

<br>

Isso é muito importante e é a máxima que irá nos guiar de agora em diante.

## A Interface Agente-Ambiente

Durante um **processo de tomada de decisão sequencial**, por parte de um **agente**, temos a sua interação com o ambiente através da escolha de ações. Cada "momento", ou unidade discreta de tempo, é chamado de **passo de tempo** (*time step*), enquanto a sequência completa do início até um estado terminal é chamada de **episódio**.

<img src="assets/Interface.png" width=400>

Observando a imagem acima, é possível perceber o ciclo:

1) No passo de tempo $t$, o agente no estado $S_t$ toma a ação $A_t$;

2) Interagindo com o ambiente, essa ação faz com que o agente transite, no próximo passo de tempo $t + 1$, para o estado $S_{t+1}$ com probabilidade $\Pr(S_{t+1} = s' \mid S_t = s, A_t = a) = T(s, a, s')$, produzindo a recompensa $R_{t+1}$;

3) E, assim sucessivamente.

No caso, o agente e o ambiente interagem em uma **sequência discreta de tempo**, $t = 0, 1, 2, \dots$. O MDP e o agente, juntos, formam uma **trajetória** ou uma **sequência** que começa da seguinte maneira:

<br>

```math
S_0, A_0, R_1, S_1, A_1, R_2, S_2, A_2, R_3, \dots
```

<br>

Um agente que escolhe as ações $A_t$ deve fazer isso de modo a buscar recompensas positivas e evitar recompensas negativas.

## Dinâmica do Ambiente e a Função $T$

Como foi mostrado acima, a função de transição $T(s, a, s')$ pode ser expressa na notação de probabilidade condicional $p(s' \mid s, a)$.

A função $p$ especifica uma distribuição de probabilidade para cada escolha de $s$ e $a$, isto é:

<br>

```math
\sum_{s' \in S} p(s' \mid s, a) = 1, \quad \text{para todo } s \in S, \; a \in A(s).
```

<br>

### Caracterização da Dinâmica

Em um processo de decisão de Markov, as probabilidades fornecidas pela função de transição **caracterizam completamente a dinâmica do ambiente**.

## Horizontes

Com relação ao horizonte para o qual se estende o processo, pode-se ter três opções: **horizonte finito**, **horizonte infinito** e **horizonte indeterminado**.

1) **Horizonte finito**: é definido um horizonte máximo $N$, de tal forma que o agente toma decisões nos passos $t = 0, 1, \dots, N - 1$ e o processo se encerra na etapa terminal $t = N$.

2) **Horizonte infinito**: o processo nunca para.

3) **Horizonte indeterminado**: considera-se estados absorvedores, usualmente um conjunto de estados-meta $G$, de tal forma que o processo acaba quando $S_t \in G$.

## Variações da Função Recompensa

Uma variação bastante encontrada nos trabalhos é com relação ao **argumento da função recompensa**.

Nos trabalhos, é bastante comum encontrar as seguintes variações:
- $R : S \times A \rightarrow \mathbb{R}$ (depende apenas do estado atual e da ação); e
- $R : S \rightarrow \mathbb{R}$ (depende apenas do estado).

### Recompensa Estocástica

Finalmente, pode-se considerar uma **recompensa estocástica**. Assumindo recompensas discretas, a recompensa $r_t$ no passo de tempo $t$ vem de uma distribuição de probabilidade:

<br>

```math
\Pr(r_t = x \mid s_t = s, a_t = a, s_{t+1} = s').
```

<br>

*(Para recompensas contínuas, utiliza-se uma função densidade de probabilidade $p(x \mid s, a, s')$.)*

## Retornos e Episódios

De modo geral, buscamos maximizar o retorno esperado, em que o retorno, denotado por $G_t$, é definido como uma função específica da sequência de recompensas.

No caso mais simples, o retorno é a soma das recompensas:

<br>

```math
G_t = R_{t+1} + R_{t+2} + R_{t+3} + \cdots + R_T,
```

<br>

onde $T$ é o passo de tempo final (tarefas episódicas).

### Retorno Descontado para Tarefas Contínuas

A última formulação de retorno é problemática para **tarefas contínuas** porque o passo de tempo final seria $T = \infty$.

Para esse tipo de cenário, o conceito adicional de que precisamos é o de **desconto**:

<br>

```math
G_t = R_{t+1} + \gamma R_{t+2} + \gamma^2 R_{t+3} + \cdots = \sum_{k=0}^{\infty} \gamma^k R_{t+k+1},
```

<br>

onde $\gamma$ é um parâmetro, $0 \le \gamma < 1$, denominado **taxa de desconto**.

Quando $0 \le \gamma < 1$ e as recompensas são limitadas ($|R_t| \le R_{\max}$), o fator de desconto garante a **convergência da série infinita para um valor finito**. (O caso $\gamma = 1$ é usado apenas em tarefas episódicas ou quando a convergência é garantida pela estrutura do problema.)

> **Nota sobre notação:** seguindo *Sutton & Barto*, nesta seção usamos $R_{t+1}$ para a recompensa recebida após a ação tomada em $t$. Na [Pt. 2](RL%20Cl%C3%A1ssico%20e%20DP%20-%20Pt.%202.md), adotaremos $r_t$ para representar a recompensa imediata associada à transição no passo $t$ (de $t = 0$ até $N - 1$), de forma equivalente.

---

## Referências & Agradecimentos

### Referências

- **SUTTON, R. S.; BARTO, A. G.** *Reinforcement Learning: An Introduction*. Second Edition. MIT Press, 2018. (Principal referência teórica para Processos Markovianos de Decisão, interface agente-ambiente, dinâmica de transição e retornos descontados.)
- **DEGROOT, M. H.; SCHERVISH, M. J.** *Probability and Statistics*. 4th edition. Addison Wesley, 2011. (Referência complementar para os conceitos de probabilidade condicional e recompensas estocásticas.)

### Agradecimentos

- Agradecimento especial ao [Professor Doutor Valdinei Freire](https://www.each.usp.br/valdinei/) (EACH-USP), cujo material serviu de apoio para a construção do Ato II deste projeto.
- Aos autores e colaboradores do projeto **Illidan** listados no [README](../../README.md): [Lucas Neves Souza](https://github.com/fatorarpolinomio) e [Letícia Sati](https://github.com/sati-dev2007).
