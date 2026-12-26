# Probabilidade Básica - Pt. 1

Aqui, vamos tratar da base para começar a entender as modelagens que poderemos fazer.

As escolhas ótimas a serem definidas pelos algoritmos que vamos aprender no futuro são todas baseadas em probabilidade e em alguns conceitos levemente mais abstratos que não são aprendidos normalmente no ensino médio.

A ideia é apresentar os tópicos com rigor matemático de forma clara e direta, preparando a base teórica para os próximos capítulos e implementações computacionais.

Para aprofundamento efetivo, buscar diretamente da fonte, como os materiais deixados nas referências, é uma escolha adequada.

Caso você já tenha afinidade com probabilidade básica, é provável que você não precise ler essa parte. Haverá um pequeno **mapa mental** no final deste capítulo para que você **refresque seus miolos** sempre que necessário. 

(Apesar de que, para seu aprendizado, é muito mais válido que você mesmo(a) faça seu próprio mapa mental)

## O que é Probabilidade?

Primeiro, para entender probabilidade, é necessário pensar em **experimentos**.


### Experimento e Evento

De acordo com o livro **Probability And Statistics**, de DeGroot e Schervish,

Um **experimento** é qualquer processo, **real ou hipotético**, onde os possíveis resultados podem ser identificados a princípio. 

A partir disso, podemos abstrair o conceito de **evento**, que é um conjunto bem definido de possíveis resultados de um experimento.

A coleção dos possíveis resultados de um experimento é chamada de **Espaço Amostral** do experimento.

Por exemplo, para o lançamento de um dado comum de 6 faces (**D6**), o espaço amostral é $S = \{1, 2, 3, 4, 5, 6\}$. Para o lançamento de uma moeda, $S = \{\text{cara}, \text{coroa}\}$.

## Probabilidade

Em um experimento, é necessário associar para cada **Evento A** no **Espaço Amostral S** um número **Pr(A)** que indica a probabilidade de **A** acontecer.

O número **Pr(A)** deve satisfazer três axiomas básicos para satisfazer a definição matemática de probabilidade:

1) Para todo **Evento A**, $\Pr(A) \ge 0$;
2) $\Pr(S) = 1$;
3) Para toda sequência finita ou infinita enumerável de **eventos disjuntos** $A_1, A_2, \dots$ (aditividade contável),

$$ \Pr \left( \bigcup_{i=1}^{\infty} A_i \right) = \sum_{i=1}^{\infty} \Pr(A_i) $$

> **Nota:** Para uma coleção finita $A_1, \dots, A_n$, basta considerar $A_i = \emptyset$ para $i > n$, obtendo $\Pr\left(\bigcup_{i=1}^{n} A_i\right) = \sum_{i=1}^{n} \Pr(A_i)$.

A **interpretação clássica** de probabilidade é baseada no conceito de **resultados equiprováveis**. 

Por exemplo, quando uma moeda é lançada, temos duas possíveis saídas: **cara** ou **coroa**. Assumindo que esses resultados têm chances iguais de acontecer, eles devem ter a mesma probabilidade. Como a soma das probabilidades deve ser 1, a probabilidade de ser cara e a probabilidade de ser coroa devem ser 1/2.

No caso, se os resultados dos experimentos são **equiprováveis**, calcular probabilidades se reduz a uma contagem.

Temos que: $\Pr(A) = \frac{|A|}{|S|}$

**Exemplo 1: rolando dado**

É nítido que, dentre as seis possibilidades com chances iguais, a probabilidade de sair um resultado em específico é $\frac{1}{6}$. Isso porque dividimos o nosso **Espaço Amostral** em seis partes iguais!

Bacana! Mas, e se quisermos saber a probabilidade de obtermos resultados específicos em dois lançamentos sequenciais do dado?

É intuitivo que, quando jogamos o mesmo dado duas vezes, os dois lançamentos são independentes, correto? Pelo menos, em condições normais de temperatura e pressão.

Ao levar em conta que o acontecimento de B não interfere em nada na probabilidade de acontecer A, dizemos que A e B são **independentes**.

## Independência

Dois eventos A e B são independentes se $\Pr(A \cap B) = \Pr(A) \Pr(B)$.

De maneira um pouco simplista, a intersecção $A \cap B$ diz respeito, justamente, a quando **duas coisas acontecem simultaneamente**. $\Pr(A \cap B)$ é a probabilidade de acontecer A **E** acontecer B. Ela é traduzida matematicamente na forma de multiplicação.

**Exemplo 2: uma coisa E outra**

Voltando para o exemplo do dado: se jogarmos ele duas vezes seguidas, qual a probabilidade de obtermos o **número 1** no primeiro e o **número 2** no segundo?

Sendo A = obter 1 no primeiro, B = obter 2 no segundo:

$$
\Pr(A \cap B) = \Pr(A) \Pr(B) = \frac{1}{6} \times \frac{1}{6} = \frac{1}{36}
$$

## A Probabilidade da União de Eventos

Para eventos disjuntos A1, A2, ..., sabemos que:

$$ \Pr \left( \bigcup_{i=1}^{n} A_i \right) = \sum_{i=1}^{n} \Pr(A_i) $$

Além disso, para todos os eventos A1 e A2, desconsiderando dependência ou independência, temos que:

**Pr(A1 ∪ A2) = Pr(A1) + Pr(A2) − Pr(A1 ∩ A2).**

Esse resultado pode ser expandido para um número arbitrário finito de eventos (Princípio da Inclusão-Exclusão). Porém, demonstrar isso foge da proposta deste material. Novamente, a consulta das fontes é recomendada para aprofundamento.

**Exemplo 3: uma coisa OU outra**

Retornando para o exemplo do lançamento do dado, como computamos a probabilidade de obtermos um resultado OU outro? Exemplificadamente, qual a probabilidade de lançarmos um dado e obtermos como resultado **o número 1** ou **o número 2**?

Perceba que esse evento o qual estamos descrevendo é a união de dois eventos particulares. Como foi descrito acima, obtemos a probabilidade a partir de:

**Pr(A) = Pr(A1 ∪ A2) = Pr(A1) + Pr(A2) − Pr(A1 ∩ A2).**

Onde:

(i) A = Obter 1 ou 2;
(ii) A1 = Obter 1;
(iii) A2 = Obter 2;

Ora, é intuitivo pensar que não podemos obter 1 e 2 ao mesmo tempo num lançamento de um único dado. Então, $\Pr(A_1 \cap A_2) = 0$.

Assim, 

$$ \Pr(A) = \Pr(A_1 \cup A_2) = \Pr(A_1) + \Pr(A_2) $$

A probabilidade de obter uma das faces de um dado D6 em um lançamento é $1/6$. Logo:

$$ \Pr(A) = \Pr(A_1 \cup A_2) = \Pr(A_1) + \Pr(A_2) = \frac{1}{6} + \frac{1}{6} = \frac{2}{6} = \frac{1}{3} $$

## Probabilidade Condicional

Suponha que temos conhecimento de que um **evento B** aconteceu. Queremos computar a probabilidade de acontecer outro **evento A**, levado em conta que **B** aconteceu.

A nova probabilidade será chamada de **"Probabilidade de um evento A, dado que B aconteceu"**. Ela será denotada por **Pr(A|B)**.

Se $\Pr(B) > 0$, computamos essa probabilidade da seguinte maneira:

$$ \Pr(A|B) = \frac{\Pr(A \cap B)}{\Pr(B)} $$

$\Pr(A|B)$ não é definida se $\Pr(B) = 0$. (Consegue imaginar o porquê?)

**Exemplo 4: Suponha que dois dados D6 foram rolados e foi observado que a soma T dos dois números foi ímpar. Qual a probabilidade de T ser menor do que 8?** 

Seja **A** o evento **"T < 8"** e seja **B** o evento **"T é ímpar"**. Assim, **A ∩ B** é o evento onde T é 3, 5 ou 7.

Podemos chegar nos seguintes valores de $\Pr(A \cap B)$ e $\Pr(B)$:

$$ \Pr(A \cap B) = \frac{2}{36} + \frac{4}{36} + \frac{6}{36} = \frac{12}{36} = \frac{1}{3} $$

$$ \Pr(B) = \frac{2}{36} + \frac{4}{36} + \frac{6}{36} + \frac{4}{36} + \frac{2}{36} = \frac{18}{36} = \frac{1}{2} $$

Logo,

$$ \Pr(A|B) = \frac{\Pr(A \cap B)}{\Pr(B)} = \frac{1/3}{1/2} = \frac{2}{3} $$

## Lei da Probabilidade Total

Suponha que os eventos $B_1, \dots, B_k$ formam uma partição do espaço amostral $S$ e $\Pr(B_j) > 0$ para $j = 1, \dots, k$. Então, para todo evento $A$ em $S$,

$$ \Pr(A) = \sum_{j=1}^{k} \Pr(B_j)\Pr(A|B_j) $$

Chegamos nesse resultado a partir do seguinte raciocínio:

Os eventos $B_1 \cap A, B_2 \cap A, \dots, B_k \cap A$ formam uma partição de $A$, pois os $B_j$ são mutuamente disjuntos e cobrem todo o espaço amostral $S$. Logo, escrevemos:

$$ A = (B_1 \cap A) \cup (B_2 \cap A) \cup \dots \cup (B_k \cap A) $$

Além disso, dado que os **k eventos** são disjuntos,

$$ \Pr(A) = \sum_{j=1}^{k} \Pr(B_j \cap A) $$

Finalmente, se $\Pr(B_j) > 0$ para $j = 1, \dots, k$, então $\Pr(B_j \cap A) = \Pr(B_j)\Pr(A|B_j)$. Substituindo na equação acima, chegaremos no resultado descrito anteriormente.

**Exemplo 5: escolhendo uma moeda ao acaso**

Suponha que temos duas moedas — $B_1$ (honesta, com $\Pr(\text{cara} \mid B_1) = 0{,}5$) e $B_2$ (viciada, com $\Pr(\text{cara} \mid B_2) = 0{,}8$) — e escolhemos uma delas com igual chance ($\Pr(B_1) = \Pr(B_2) = 0{,}5$). Qual a probabilidade de sair cara ($A$)?

Como $\{B_1, B_2\}$ forma uma partição do espaço amostral, aplicamos a Lei da Probabilidade Total:

$$
\Pr(A) = \Pr(B_1)\Pr(A \mid B_1) + \Pr(B_2)\Pr(A \mid B_2) = (0{,}5)(0{,}5) + (0{,}5)(0{,}8) = 0{,}25 + 0{,}40 = 0{,}65
$$

## Mapa Mental (Resumo Visual)

```mermaid
flowchart TD
    EXP["Experimento Aleatório<br/>processo real ou hipotético"]
    S["Espaço Amostral S<br/>todos os resultados possíveis"]
    E["Evento A ⊆ S<br/>subconjunto bem definido"]
    AX["3 Axiomas de Probabilidade — Pr(A)<br/>1. Pr(A) ≥ 0 (não negatividade)<br/>2. Pr(S) = 1 (normalização)<br/>3. Disjuntos: Pr(⋃ Aᵢ) = Σ Pr(Aᵢ) (aditividade contável)"]

    EXP --> S --> E --> AX

    EQ["Interpretação Clássica<br/>resultados equiprováveis<br/>Pr(A) = |A| / |S|<br/>Ex.: D6 → 1/6"]

    UN["União — 'A OU B'<br/>Pr(A ∪ B) =<br/>Pr(A) + Pr(B) − Pr(A ∩ B)"]
    DISJ["Eventos Disjuntos<br/>Pr(A ∩ B) = 0<br/>Pr(A ∪ B) = Pr(A) + Pr(B)<br/>Ex.: 1 ou 2 no D6 → 1/3"]
    IE["Caso Geral (n eventos)<br/>Inclusão-Exclusão"]

    COND["Probabilidade Condicional<br/>exige Pr(B) > 0<br/>Pr(A | B) = Pr(A ∩ B) / Pr(B)<br/>Ex.: T < 8 | T ímpar → 2/3"]
    IND["Independência — 'A E B'<br/>B não altera Pr(A)<br/>Pr(A ∩ B) = Pr(A) · Pr(B)<br/>Ex.: 1 e 2 no D6 → 1/36"]
    LPT["Lei da Probabilidade Total<br/>partição B₁…Bₖ de S, Pr(Bⱼ) > 0<br/>Pr(A) = Σ Pr(Bⱼ) · Pr(A | Bⱼ)"]

    AX --> EQ
    AX --> UN
    AX --> COND

    UN --> DISJ
    UN --> IE

    COND --> IND
    COND --> LPT
```

---

## Referências & Agradecimentos

### Referências

- **DEGROOT, M. H.; SCHERVISH, M. J.** *Probability and Statistics*. 4th edition. Addison Wesley, 2011. (Principal referência teórica utilizada para axiomas, probabilidade condicional, independência e Lei da Probabilidade Total.)

### Agradecimentos

- Agradecimento especial ao [Professor Doutor Valdinei Freire](https://www.each.usp.br/valdinei/) (EACH-USP), cujo material das aulas de **Introdução à Estatística** serviu de apoio para a construção do Ato I deste projeto.
- Aos autores e colaboradores do projeto **Illidan** listados no [README](../../README.md).
