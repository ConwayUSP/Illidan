# Probabilidade Básica - Pt. 2

## Variável Aleatória

Vamos considerar que $Ω$ é o conjunto de todos os resultados possíveis para um dado experimento, e cada resultado obtido desse experimento é representado por $ω$.

Uma variável aleatória $X$ é uma **função** que atribui um valor numérico real $x = X(ω)$ a cada resultado $ω ∈ Ω$. Vale lembrar que uma função é uma regra que deve atribuir um valor numérico a todos os elementos de um conjunto, e que dois elementos podem ter a mesma representação numérica.

Formalmente, uma variável aleatória $X$ é uma função real definida no espaço amostral $Ω$, associado a um experimento aleatório.

<img src="assets/Variaveis_Aleatorias_Funcao.png" width=700>

Para ilustrar esse conceito, vamos a um exemplo.

Imagine que uma moeda é lançada 3 vezes. Então, $Ω$ consiste em $2^3 = 8$ sequências diferentes de 3 caras e coroas, e o espaço amostral pode ser representado da seguinte forma:

<img src="assets/Espaco_Amostral_Moeda.png" width=700>

E uma variável aleatória (v.a.) $X$ poderia ser definida como: 

```
X = número de caras nos 3 lançamentos
```
Para cada possível sequência $ω$ que consiste de 3 caras e coroas, esta v.a. teria um número $X(ω)$ igual ao número de caras na sequência. Se $ω_1 = (HHT)$, então $X(ω) = 2$.

<img src="assets/Variavel_Aleatoria_Moeda.png" width=700>

### Variáveis Aleatórias Discretas

Existem dois tipos de variáveis aleatórias:

- **Discretas:** uma v.a. $X$ cujos valores possíveis constituem um **conjunto finito** ou uma **sequência infinita enumerável**.
- **Contínuas:** uma v.a. $X$ é contínua se o seu conjunto de valores possíveis é um **intervalo de números** (se $A < B$, então qualquer número $X$ entre $A$ e $B$ é um valor possível).

Vamos focar neste primeiro momento nas variáveis aleatórias discretas. O exemplo de $X$ ser o número de caras nos 3 lançamentos de uma moeda é uma v.a. discreta.

### Função de Probabilidade

Dada uma v.a., podemos querer saber a probabilidade de ela assumir um determinado valor. E se quisermos saber a probabilidade de saírem 2 caras nesses três lançamentos? 

Dando uma olhada no nosso espaço amostral, vemos que há 3 resultados possíveis que levam a 2 caras. Como no total temos 8 resultados possíveis para esse experimento, uma conta simples de probabilidade nos fornece:

$P(X=2) = \frac{3}{8} = 0,375$

Ou seja, a probabilidade de que saiam duas caras em três lançamentos de moeda ($X=2$) é de **0,375** (37,5%).

A função que fornece a probabilidade para cada valor possível da variável aleatória é chamada **função de probabilidade** (ou **distribuição de probabilidades**). No caso das variáveis aleatórias discretas, chamamos de **função de massa de probabilidade (f.m.p.)**.

Para uma v.a. discreta $X$, definimos a f.m.p. $p(x)$ de $X$ como:

$$p(x) = \Pr(X = x)$$

Importante não confundir: $X$ é a variável aleatória e $x$ é um número real específico.

### Propriedades da Função de Massa de Probabilidade

Quando é especificada uma distribuição de probabilidade em um espaço amostral, pode-se determinar a distribuição de probabilidade para todos os possíveis valores da v.a. $X$.

A f.m.p. $p(x)$ possui as seguintes propriedades:

1. $p(x_i) \ge 0$ para todo $x_i$ no suporte de $X$;
2. $\sum_{x_i} p(x_i) = 1$ (a soma sobre todos os valores possíveis — finita ou infinita enumerável — é igual a 1);
3. $p(x) = 0$ para todos os demais valores de $x$.

Assim, para nosso clássico exemplo das moedas, a f.m.p. ficaria:

$$
P(X = x) = \begin{cases} 
0,125, & \text{se } x = 0 \text{ ou } x = 3 \\ 
0,375, & \text{se } x = 1 \text{ ou } x = 2 \\ 
0, & \text{caso contrário} 
\end{cases}
$$

Imagino que o caso mais confuso seja a probabilidade 0 para quaisquer outros valores, mas é basicamente imaginar que se você lança três moedas, não tem como saírem mais de 3 caras e nem menos de 0 caras.

Como já foi exigido pela propriedade 2, a soma das probabilidades para cada valor possível de $X$ resulta em 1. No caso geral (suporte enumerável), escrevemos:

$$\sum_{i=1}^{\infty} p(x_i) = 1$$

> **Nota:** Quando o conjunto de valores possíveis é finito, como no exemplo das moedas, a soma percorre apenas esses valores: $0,125 + 0,375 + 0,375 + 0,125 = 1$.

Imagine que você tem uma quantidade 1 (que é a probabilidade do espaço amostral). A função de probabilidade **distribui** essa quantidade (ou essas probabilidades) entre os valores possíveis da variável aleatória.

## Esperança (ou Valor Esperado)

Seja X uma v.a. discreta que assume um conjunto de valores possíveis D e f.m.p. $p(x)$. O **valor esperado** ou a **média da v.a. $X$** denotada por $E(X)$ ou $μ_X$ é:

$E(X) = μ_X = \sum_{x∈D} x * p(x)$

O valor esperado de $X$ é uma **média ponderada** dos possíveis valores que $X$ pode receber, com cada valor sendo ponderado pela probabilidade de que X seja igual a esse valor.

Se $X$ tiver f.m.p. $P(X = 0) = \frac{1}{3}$ e $P(X = 1) = \frac{2}{3}$, então o valor esperado será:

$E(X) = 0 * \frac{1}{3} + 1 * \frac{2}{3} = \frac{2}{3}$

O valor de $x=1$ possui duas vezes mais probabilidade de ocorrer do que $x=0$, o que "puxa" a média ponderada para mais perto de $1$, resultando em $E(X) = \frac{2}{3}$.

> **Atenção:** $E(X)$ **não é uma probabilidade** (inclusive, em geral, pode ser negativa ou maior que $1$, e nem precisa ser um valor que $X$ consiga assumir). Ela representa o valor médio esperado ao repetir o mesmo experimento independentemente muitas vezes (Lei dos Grandes Números).

### Linearidade da Esperança

Uma das propriedades mais úteis em Aprendizado por Reforço (especialmente na derivação das Equações de Bellman) é a **linearidade da esperança**: para quaisquer variáveis aleatórias $X$ e $Y$ (mesmo dependentes!) e constantes $a, b \in \mathbb{R}$,

$$E(aX + bY) = a\,E(X) + b\,E(Y)$$

> **Nota:** Assumindo que $E(X)$ e $E(Y)$ existam e sejam finitas.

## Variância e Desvio Padrão

Enquanto a esperança $E(X) = \mu_X$ mede o "centro" da distribuição, a **variância** mede o quanto os valores de $X$ se espalham em torno dessa média:

$$\mathrm{Var}(X) = E\left[(X - \mu_X)^2\right] = \sum_{x \in D} (x - \mu_X)^2 \cdot p(x)$$

De forma equivalente (e frequentemente mais prática para cálculos), pode-se demonstrar que:

$$\mathrm{Var}(X) = E(X^2) - [E(X)]^2$$

O **desvio padrão** é a raiz quadrada da variância: $\sigma_X = \sqrt{\mathrm{Var}(X)}$. Ele coloca a dispersão na mesma unidade da variável aleatória $X$.

## Mapa Mental (Resumo Visual)

```mermaid
flowchart TD
    VA["Variável Aleatória X<br/>função real X(ω) sobre Ω<br/>Ex.: nº de caras em 3 moedas"]

    DISC["Discreta<br/>conjunto finito ou<br/>infinito enumerável"]
    CONT["Contínua<br/>valores em um<br/>intervalo de números"]

    FMP["Função de Massa de Probabilidade (f.m.p.)<br/>p(x) = Pr(X = x)<br/>1. p(xᵢ) ≥ 0<br/>2. Σ p(xᵢ) = 1<br/>3. p(x) = 0 caso contrário"]

    ESP["Esperança — E(X) ou μₓ<br/>média ponderada dos valores<br/>E(X) = Σ x · p(x)<br/>(não é probabilidade!)"]
    LIN["Linearidade da Esperança<br/>(mesmo se dependentes)<br/>E(aX + bY) = a·E(X) + b·E(Y)"]
    EX_E["Exemplo<br/>P(0) = 1/3, P(1) = 2/3<br/>E(X) = 2/3"]

    VAR["Variância — Var(X)<br/>dispersão em torno da média<br/>Var(X) = E[(X − μₓ)²]"]
    VAR_ALT["Forma Prática<br/>Var(X) = E(X²) − [E(X)]²"]
    DP["Desvio Padrão — σₓ<br/>mesma unidade de X<br/>σₓ = √Var(X)"]

    VA --> DISC
    VA --> CONT
    DISC --> FMP

    FMP --> ESP
    FMP --> VAR

    ESP --> LIN
    ESP --> EX_E

    VAR --> VAR_ALT
    VAR --> DP
```

---

## Referências & Agradecimentos

### Referências

- **DEGROOT, M. H.; SCHERVISH, M. J.** *Probability and Statistics*. 4th edition. Addison Wesley, 2011. (Principal referência teórica utilizada para variáveis aleatórias discretas, função de massa de probabilidade, esperança e variância.)

### Agradecimentos

- Agradecimento especial ao [Professor Doutor Valdinei Freire](https://www.each.usp.br/valdinei/) (EACH-USP), cujo material das aulas de **Introdução à Estatística** serviu de apoio para a construção do Ato I deste projeto.
- Aos autores e colaboradores do projeto **Illidan** listados no [README](../../README.md).
