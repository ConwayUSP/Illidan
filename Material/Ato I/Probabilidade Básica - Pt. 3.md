# Probabilidade Básica - Pt. 3: Distribuições Típicas de Variáveis Aleatórias Discretas

Com a definição de variável aleatória, f.m.p., esperança e variância da Pt. 2, reunimos abaixo as principais distribuições discretas clássicas como referência rápida antes de avançarmos para o [Ato II](../Ato%20II/RL%20Cl%C3%A1ssico%20e%20DP%20-%20Pt.%201.md) (MDPs e Programação Dinâmica).

## 1. Distribuição de Bernoulli
Uma variável aleatória $X$ que toma apenas dois valores (0 e 1) com $Pr(X=1)=p$ tem a distribuição de Bernoulli com parâmetro $p$.

$$f(x;p) = \begin{cases} 
p & \text{se } x=1 \\ 
1-p & \text{se } x=0 
\end{cases}$$

**Exemplos:** cara ou coroa, filtro de spam, reconhecimento de objetos, diagnóstico de doença, etc.

**Exemplo de distribuição de Bernoulli:**

Suponha que você visita uma livraria e observa se a próxima pessoa irá comprar um romance ou uma HQ. Seja a variável aleatória $X$ tal que $X=1$ se comprar um romance e $X=0$ se comprar uma HQ. Assim, $X$ é uma variável aleatória de Bernoulli.

Se durante a semana, observarmos que a probabilidade de um comprador escolher um romance é de 20% ($p=0,2$), então a distribuição de probabilidade de $X$ será:

$$f(x;p) = \begin{cases} 
0,2 & \text{se } x=1 \\ 
0,8 & \text{se } x=0 
\end{cases}$$

## 2. Distribuição Uniforme sobre Inteiros
Seja $a \le b$ inteiros. Suponha que o valor de uma variável aleatória $X$ é igualmente provável ser cada um dos inteiros $a, a+1, ..., b-1, b$. Então $X$ tem uma distribuição uniforme sobre inteiros $a, a+1, ..., b-1, b$ e a função de probabilidade é dada por:

$$f(x;a,b) = \begin{cases} 
\frac{1}{b-a+1} & \text{se } x \in \{a,...,b\} \\ 
0 & \text{caso contrário} 
\end{cases}$$

**Exemplo de distribuição uniforme sobre inteiros:**

Seja $X$ o valor obtido no lançamento de um dado honesto de 6 faces, então temos que a probabilidade de sair qualquer uma das 6 faces é a mesma. Assim, $X$ é uma variável aleatória com distribuição uniforme, e cujos parâmetros são $a = 1$ e $b = 6$.

Assim, obtemos que a função de probabilidade de $X$ será:

$$f(x;a,b) = \begin{cases} 
\frac{1}{6} & \text{se } x \in \{1,...,6\} \\ 
0 & \text{caso contrário} 
\end{cases}$$

## 3. Distribuição Binomial
$x$ é a quantidade de acertos em $n$ tentativas com chance de sucesso $p$. A função de probabilidade com parâmetros $n$ e $p$ é:

$$f(x;n,p) = \begin{cases} 
\binom{n}{x}p^x(1-p)^{n-x} & \text{se } x \in \{0,1,...,n\} \\ 
0 & \text{caso contrário} 
\end{cases}$$

Imagine que repetimos um ensaio de Bernoulli $n$ vezes, e que são independentes entre si. Uma amostra particular será constituída de sucessos (com probabilidade de ocorrência $p$) e de fracassos (com probabilidade de ocorrência $1-p$). Como estamos interessados apenas no número total de sucessos, e não na ordem em que ocorrem, então fazemos uma combinação para englobar cada uma das sequências de $x$ sucessos e $n-x$ fracassos possíveis.

**Exemplo de distribuição Binomial:**

Considere que uma moeda é lançada três vezes ($n=3$), sendo definida a variável aleatória $X$ = número de caras, e que sabemos que a moeda é honesta ($P(S)=p=0,5$). Como cada lançamento consiste em um experimento de Bernoulli, e o resultado de cada um não influencia os demais, então temos que $X$ possui a seguinte distribuição Binomial:

$$f(x;3,0,5) = \binom{3}{x}(0,5)^x(0,5)^{3-x}$$

A imagem a seguir ilustra as diferentes combinações possíveis de sucessos e fracassos para um experimento com 3 repetições (considere $q=1-p$), e a probabilidade de ocorrência de cada um dos resultados.

<img src="assets/Distribuicao_Binomial.png" width=700>

## 4. Distribuição Hipergeométrica
Considere $A$ elementos de um tipo e $B$ elementos de um segundo tipo, então $x$ é a quantidade de elementos dentre os $A$ elementos, quando realizados $n$ sorteios sem reposição nos $A+B$ elementos. A função de probabilidade com parâmetros $A$, $B$ e $n$ (para $A+B \ge n$) é:

$$f(x;A,B,n) = \begin{cases} 
\frac{\binom{A}{x}\binom{B}{n-x}}{\binom{A+B}{n}} & \text{se } \max\{0,n-B\} \le x \le \min\{n,A\} \\ 
0 & \text{caso contrário} 
\end{cases}$$

**Nota:** A distribuição binomial é o limite da distribuição hipergeométrica quando $A \rightarrow \infty$, $B \rightarrow \infty$ e $\frac{A}{A+B} \rightarrow p$.

**Exemplo de distribuição Hipergeométrica**

Suponha que em um lote de $N=100$ peças, $A=10$ sejam defeituosas e $B=90$ não sejam defeituosas. Escolhendo $n=5$ peças sem reposição, a probabilidade de não se obter peças defeituosas ($x=0$) é dada por:

$$f(0;10,90,5) =
\frac{\binom{10}{0}\binom{90}{5}}{\binom{100}{5}} \approx 0,584$$

## 5. Distribuição Geométrica
$x$ é a quantidade de tentativas até obter um sucesso, sendo que a chance de obter sucesso em uma tentativa é $p$. A função de probabilidade com parâmetro $p$ é:

$$f(x;p) = \begin{cases} 
(1-p)^{x-1}p & \text{se } x \in \{1,2,...\} \\ 
0 & \text{caso contrário} 
\end{cases}$$

*Propriedade de Falta de Memória:* Deixe $X$ ter a distribuição geométrica com parâmetro $p$ e seja $k \ge 0$. Então, para todo inteiro $t \ge 1$:

$$\Pr(X=k+t \mid X>k) = \Pr(X=t)$$

**Exemplo de distribuição Geométrica**

Em um determinado hospital, é observado o sexo da criança até que nasça uma menina. Seja $p=P(G)=0,4$, assuma que nascimentos sucessivos sejam independentes e defina a variável aleatória $X$ = número de nascimentos observados até (e incluindo) o primeiro nascimento de menina. A probabilidade de que a primeira menina seja exatamente a 10ª criança observada ($x=10$) é dada por:

$f(10;0,4) = (0,6)^{9}(0,4) \approx 0,00403$

A distribuição Geométrica é o caso particular da distribuição Binomial Negativa (apresentada na seção seguinte) em que $k = 1$.

## 6. Distribuição Binomial Negativa
$x$ é a quantidade de tentativas até obter $k$ sucessos, sendo que a chance de obter sucesso em uma tentativa é $p$. A função de probabilidade com parâmetros $p$ e $k$ é:

$$f(x;k,p) = \begin{cases} 
\binom{x-1}{k-1}(1-p)^{x-k}p^k & \text{se } x \in \{k,k+1,...\} \\ 
0 & \text{caso contrário} 
\end{cases}$$

**Exemplo de distribuição Binomial Negativa**

Suponha que um pesquisador quer convocar cinco pessoas para testarem um produto. Seja $p = P$(uma pessoa selecionada aleatoriamente concorda em participar). Se $p=0,2$, a probabilidade de a quinta pessoa ($k=5$) que concorda em participar ser encontrada exatamente na 15ª solicitação ($x=15$) é dada por:

$$f(15;5,0,2) =
\binom{14}{4}(0,8)^{10}(0,2)^5 \approx 0,034$$

Note que, em contraste com a variável aleatória binomial, o número de sucessos é fixo e o de tentativas é aleatório. 

## 7. Distribuição de Poisson
$x$ é a quantidade de ocorrências em um intervalo de tempo. $\lambda$ é a esperança (média) de eventos nesse intervalo. A função de probabilidade com parâmetro $\lambda$ é:

$$f(x;\lambda) = \begin{cases} 
\frac{e^{-\lambda}\lambda^x}{x!} & \text{se } x \in \{0,1,...\} \\ 
0 & \text{caso contrário} 
\end{cases}$$

*Propriedades:*
* Em um processo de Poisson, o número de chegadas em toda coleção de intervalos de tempo disjuntos são independentes.
* Considere $N$ variáveis aleatórias $X_i$ que seguem a distribuição de Poisson com respectivo parâmetro $\lambda_i$, então a variável aleatória $Y = \sum_{i=1}^N X_i$ também é uma distribuição de Poisson com $\lambda = \sum_{i=1}^N \lambda_i$.
* A distribuição de Poisson é o limite da distribuição binomial quando $n \rightarrow \infty$ e $pn \rightarrow \lambda$.

**Exemplo de distribuição de Poisson**

Um telefone recebe, em média, cinco chamadas por minuto ($\lambda = 5$). Seja a variável aleatória de Poisson $X$ = número de chamadas recebidas por minuto, a probabilidade de que o telefone não receba chamadas durante um intervalo de um minuto é dado por:

$$f(0;5) = \frac{e^{-5}5^0}{0!} = e^{-5} = 0,0067 $$

---

# Resumo das Distribuições

| Distribuição | Função distribuição $f(x)$ | Esperança $E[X]$ | Variância $Var[X]$ |
| :--- | :--- | :--- | :--- |
| **Uniforme** | $f(x)=\frac{1}{b-a+1}$ | $E[X]=\frac{a+b}{2}$ | $Var[X]=\frac{(b-a)(b-a+2)}{12}$ |
| **Bernoulli** | $f(x)=p^x(1-p)^{1-x}$ | $E[X]=p$ | $Var[X]=p(1-p)$ |
| **Binomial** | $f(x)=\binom{n}{x}p^x(1-p)^{n-x}$ | $E[X]=np$ | $Var[X]=np(1-p)$ |
| **Hipergeométrica** | $f(x)=\frac{\binom{A}{x}\binom{B}{n-x}}{\binom{A+B}{n}}$ | $E[X]=n\frac{A}{A+B}$ | $Var[X]=n\frac{AB}{(A+B)^2}\frac{A+B-n}{A+B-1}$ |
| **Geométrica** | $f(x)=(1-p)^{x-1}p$ | $E[X]=\frac{1}{p}$ | $Var[X]=\frac{1-p}{p^2}$ |
| **Binomial Negativa** | $f(x)=\binom{x-1}{k-1}(1-p)^{x-k}p^k$ | $E[X]=k\frac{1}{p}$ | $Var[X]=k\frac{1-p}{p^2}$ |
| **Poisson** | $f(x)=e^{-\lambda}\frac{\lambda^x}{x!}$ | $E[X]=\lambda$ | $Var[X]=\lambda$ |

---

## Referências & Agradecimentos

### Referências

- **DEGROOT, M. H.; SCHERVISH, M. J.** *Probability and Statistics*. 4th edition. Addison Wesley, 2011. (Referência bibliográfica principal para distribuições discretas de probabilidade.)

### Agradecimentos

- Este capítulo foi baseado no material das aulas de **Introdução à Estatística** do [Professor Doutor Valdinei Freire](https://www.each.usp.br/valdinei/) (EACH-USP), com sua permissão concedida diretamente.
- Aos autores e colaboradores do projeto **Illidan** listados no [README](../../README.md).
