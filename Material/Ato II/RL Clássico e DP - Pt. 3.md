# RL Clássico e DP - Pt. 3: Um Exemplo a Ser Modelado

Muito foi dito até aqui a respeito de como os **Markov Decision Processes** são estruturados conceitualmente e matemáticamente.

Finalmente, depois de tanta matemática, poderemos nos concentrar na programação. Então, as coisas poderão ficar um pouco mais com cara de código e desenvolvimento.

Num primeiro momento, é importante que você tente realizar as implementações de maneira autônoma, partindo dos conceitos estabelecidos e pontuados aqui neste capítulo e nos anteriores. **Abra o editor e quebre a cabeça**. Assim, você poderá se aprimorar e acompanhar o ritmo.

Porém, **cuidado para não voar perto demais do sol**. 

<img src="assets/icaro.jpg" width=200>

> A Queda de Ícaro, de Jacob Peter Gowy (1635–1637)

Como assim? 

Dependendo do momento atual de sua formação, você pode querer enxergar as coisas a partir de uma perspectiva mais voltada para construir um sistema utilizando algum paradigma, tipo **orientação a objetos**. Isso é incorreto? Não necessariamente. Mas, muitas vezes, podemos acabar nos empolgando e construindo algo mega complicado e fragmentado que pode acabar atrapalhando nosso entendimento dos conceitos aqui estabelecidos. 

Como estamos trabalhando aqui neste material uma experiência de implementação de IA em jogos/simulações, chegará a hora de construir um sistema. Vou procurar, também, orientar as implementações nesse sentido.

## Chegando o mais rápido possível em algum lugar

Imagine **um jogo de tabuleiro simples**, com casas (posições) e um peão, a partir de uma posição inicial, irá se deslocar através delas. Para isso, você deve escolher entre dois dados, um diferente do outro. A quantidade de casas que o peão andará será o número obtido como resultado no lançamento do dado escolhido. **O objetivo do jogo é chegar o mais rápido possível em uma casa específica pré-definida**.

Caso o valor resultante do dado faça com que **o deslocamento do peão seja superior à posição final**, **o peão deve andar "para trás" o número de casas equivalente à diferença**. Então, por exemplo, caso existam seis casas, o peão esteja na posição cinco e, ao selecionar o dado, o resultado seja dois, a localização final do peão será a casa cinco.

<img src="assets/jogo_tabuleiro.png" width=600>

> Aqui, as posições de chegada seriam aquelas marcadas com "X".

Com a descrição acima, é factível já começar a pensar na modelagem por conta própria. Recomendamos que você tente fazer isso antes de ver a nossa resolução proposta.

Iremos apresentar, paralelamente, a versão em `Python` e em `C++`. Depois, realizaremos a construção de **wrappers** e compararemos os desempenhos dos algoritmos que estruturarmos.

### A Classe MDP

Pensando em uma eventual reutilização do código e em otimizações futuras, é interessante contruirmos uma classe que represente o nosso **MDP**. Programar uma matriz que represente as transições, outra para representar as recompensas e uma variável para o fator de desconto **gamma** é suficiente, dado que teremos uma descrição implícita dos estados e das ações. 

Além disso, é **computacionalmente mais barato** estruturar o nosso **MDP** de maneira prévia, com as informações armazenadas em uma matriz, especialmente se pensarmos na futura implementação de algoritmos importantes para desenvolver políticas ótimas para o nosso agente.

Para a **versão em C++**, teremos a classe no seguinte formato:

```cpp
#pragma once
#include <vector>
#include <Eigen/Dense>

using Matrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;

class MDP {
public:
    std::vector<Matrix> transitions;  // A matrizes (S, S)
    std::vector<Matrix> rewards;  // A matrizes (S, S)
    double gamma;
};
```

Perceba que a linha `using Matrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;` cria um apelido para aquele tipo longo do **Eigen**. Os parâmetros entre `< >` são:

- `double`: o tipo de cada elemento.
- Eigen::Dynamic (o primeiro): o número de linhas é definido em tempo de execução.
- Eigen::Dynamic (o segundo): o número de colunas também.
- Eigen::RowMajor: os elementos são armazenados linha por linha na memória, como no padrão do NumPy. O padrão do Eigen é coluna por coluna.

Repare que, num primeiro momento, poderíamos utilizar uma `struct` no lugar de `class`. Mas, por questão de **sanidade**, vamos manter daquele jeito.

Além disso, tanto `transitions` quanto `rewards` são **vetores de matrizes**, i.e. são *arrays* onde em cada posição teremos um ponteiro para uma matriz. Cada índice dos nossos *arrays* representa uma ação enumerada. 

No caso de `transitions`, as matrizes dentro de cada posição terão as **probabilidades de transição de um estado de partida para um outro tabuladas**. Ou seja, para cada ação tomada, teremos uma tabela desse tipo, onde as linhas representam os estados de partida $s$ e as colunas os estados de chegada $s'$.

No caso de `rewards`, as matrizes dentro de cada posição terão as **recompensas obtidas ao transitar de um estado $s$ para um estado $s'$ tomando a ação em questão**.

Como a vida no desenvolvimento em **C++** não é tão simples e ainda fizemos questão de dificultar ainda mais ao futuramente implementar wrappers, precisamos fazer um **construtor** para a nossa classe. Ele ficaria mais ou menos assim:

```cpp
MDP(const double* P_data, const double* R_data,
    Eigen::Index A, Eigen::Index S, double gamma)
    : gamma(gamma)
{
    P.reserve(A);
    R.reserve(A);
    for (Eigen::Index a = 0; a < A; ++a) {
        P.emplace_back(Eigen::Map<const Matrix>(P_data + a * S * S, S, S));
        R.emplace_back(Eigen::Map<const Matrix>(R_data + a * S * S, S, S));
    }
}
```

- `MDP(...)`: é o **construtor**, executado quando um objeto `MDP` é criado.
- `const double* P_data, const double* R_data`: ponteiros para o primeiro elemento das probabilidades e das recompensas. O `const` garante que os dados não serão alterados por eles.
- `Eigen::Index A, Eigen::Index S`: número de ações e de estados. `Eigen::Index` é o tipo inteiro que o Eigen usa para tamanhos e índices.
- `double gamma`: o fator de desconto.
- `: gamma(gamma)`: **lista de inicialização**. O `gamma` de fora dos parênteses é o membro da classe, e o de dentro é o parâmetro.
- `P.reserve(A)` e `R.reserve(A)`: reservam espaço para `A` matrizes, evitando realocações. Os vetores continuam vazios.
- `for (Eigen::Index a = 0; a < A; ++a)`: percorre as ações, uma por vez.
- `P_data + a * S * S`: avança até o início do bloco da ação `a`, já que cada bloco tem `S * S` elementos.
- `Eigen::Map<const Matrix>(..., S, S)`: interpreta esse bloco como uma matriz `S × S`, sem copiar nada.
- `emplace_back(...)`: adiciona ao fim do vetor uma nova `Matrix` construída a partir do `Map`. É aqui que a **cópia** acontece.

Segue abaixo a versão em **Python**, na qual vamos usufruir da biblioteca **numpy**:

```python
from dataclasses import dataclass
import numpy as np

@dataclass
class MDP:
    T: np.ndarray         # (A, S, S)
    R: np.ndarray         # (A, S, S)
    gamma: float

```

Muito simples, né? O `@dataclass` gera o `__init__` automaticamente, então `MDP(P, R, gamma)` já funciona, sem copiar os arrays.

Lembrando que, em **Python**, para programação científica, é uma boa prática utilizar letras maiúsculas para representar essas matrizes.

### Traduzindo o Problema para Código

Precisamos definir o que seria, exatamente, os elementos centrais do nosso **MDP** ($\langle S, A, T, R, \gamma \rangle$) para o problema apresentado. Como a nossa interface de aplicação sempre será um **script em Python**, não precisamos nos preocupar em fazer uma versão em **C++** para esses elementos.

Vamos começar pensando em um caso mais simples, menos genérico, para alinhar o nosso pensamento. 

Pensemos, por exemplo, em um tabuleiro com **seis posições**. Começando na posição mais à esquerda, o local onde queremos chegar o mais rápido possível é, no caso, a **sexta e última posição**. Os dados os quais podemos escolher são um **D2** e um **D3**, ambos não são viciados.

Agora que reduzimos o escopo, vamos lá:

Podemos definir os **estados** como sendo cada uma das casas. Assim, vamos definir uma lista que contenha cada uma delas:

```python
estados = [0, 1, 2, 3, 4, 5]
```

Cada número na lista representa uma das posições. Definir numericamente costuma ser mais simples de descrever estados quando vamos para a programação. Então, poderemos utilizar algo parecido com essa prática em **MDPs mais complexos** no futuro.

No nosso problema, quais seriam as ações que poderíamos tomar? Ora, a decisão que será capaz de alterar o estado em que estamos de maneira probabilística é, justamente, **a escolha de um dado, que será lançado**. Podemos definir, assim, duas listas:

```python
d2 = [1, 2]
d3 = [1, 2, 3]
```

Onde cada valor em cada lista representa uma das faces do dado em questão.

Essas serão as nossas ações. Podemos, para fins de organização, organizá-las da seguinte maneira:

```python
acoes = [d2, d3]
```

É importante, também, definir as recompensas. A nossa lista de recompensas, onde cada índice diz respeito a um estado, será:

```python
recompensas_por_estado = [-1, -1, -1, -1, -1, 0]
```

No caso, as nossas recompensas são -1 em todas as posições, com exceção da última. Essa decisão visa indicar que estar em qualquer estado, que não seja o último, é igualmente ruim no que tange ao objetivo final. 

É um pouco estranho à primeira vista, especialmente se você levar em consideração que estar em uma posição mais próxima da sexta é melhor do que o contrário. Mas, nosso objetivo não é apenas se aproximar, e sim chegar ao destino. Logo, o nosso agente só deixará de obter prejuízos quando chegar no seu objetivo. O problema que estamos tratando é simples o suficiente para organizarmos desse jeito.

Até então, já definimos três elementos da nossa tupla $\langle \mathcal{S}, \mathcal{A}, T, R \rangle$. Para definir o nosso **MDP** em sua totalidade, precisamos daquilo que define **a dinâmica do problema**: a nossa **função de transição**.

Antes de implementá-la, podemos, por enquanto, construir uma **matriz de transições para cada ação** manualmente. O objetivo aqui é visualizar os valores e, eventualmente, realizar validação quando for possível construir as matrizes de maneira automática.

Lembrando que cada linha diz respeito ao **estado inicial**, enquanto que cada coluna diz respeito ao **estado final**.

Considerando a ação **Escolher e lançar o D2**, como ficaria a primeira linha da matriz?

1) Não é possível transitarmos da posição zero para ela mesma, logo, a probabilidade na **linha 0** e na **coluna 0** será **zero**;
2) No lançamento do dado, a probabilidade de obtermos 1 ou 2 será igual. Assim, poderemos transitar tanto para o **Estado 1** quanto para o **Estado 2** com chances iguais, que será **1/2**;
3) Os demais estados não poderão ser alcançados a partir de um único lançamento.

Teremos, então, a seguinte linha referente ao **Estado de Partida sendo o Estado 0**:

```python
transicao_d2 = [
    [0, 1/2, 1/2, 0, 0, 0]
]
```

Para a segunda, terceira e quarta linha, teremos **basicamente a mesma lógica aplicada acima**. O estado de onde partiremos não poderá ser alcançado a partir de um único lançamento e poderemos alcançar as duas posições seguintes com iguais probabilidades. Assim, nossas linhas ficarão:

```python
transicao_d2 = [
    [0, 1 / 2, 1 / 2,   0,     0,     0],
    [0,   0,   1 / 2, 1 / 2,   0,     0],
    [0,   0,     0,   1 / 2, 1 / 2,   0],
    [0,   0,     0,     0,   1 / 2, 1 / 2],
]
```

Agora, para as linhas seguintes, teremos algumas diferenças. Lembre-se que o nosso peão pode acabar voltando para casas anteriores caso o valor obtido a partir do lançamento faça com que **a posição final dele exceda a última casa**.

Logo, caso o peão esteja na posição cinco e o resultado do lançamento do dado seja 2, **ele poderá retornar para a própria posição 5**. Além disso, ele pode transitar com igual probabilidade para a casa 6. Logo, teremos:

```python
transicao_d2 = [
    [0, 1 / 2, 1 / 2,   0,     0,     0],
    [0,   0,   1 / 2, 1 / 2,   0,     0],
    [0,   0,     0,   1 / 2, 1 / 2,   0],
    [0,   0,     0,     0,   1 / 2, 1 / 2],
    [0,   0,     0,     0,   1 / 2, 1 / 2],
]
```

E se o peão estiver na casa 6? O jogo terá terminado. 

É importante lembrarmos, aqui, sobre os horizontes. Qual o horizonte do processo que estamos trabalhando aqui? 

Como o processo continua a menos que alcancemos a posição final, temos um **horizonte indeterminado**. Nesse cenário, é importante estabelecer **estados absorventes**. Aqui, teremos apenas um.

Representamos isso ao colocar 1 na casa 6:

```python
transicao_d2 = [
    [0, 1 / 2, 1 / 2,   0,     0,     0],
    [0,   0,   1 / 2, 1 / 2,   0,     0],
    [0,   0,     0,   1 / 2, 1 / 2,   0],
    [0,   0,     0,     0,   1 / 2, 1 / 2],
    [0,   0,     0,     0,   1 / 2, 1 / 2],
    [0,   0,     0,     0,     0,     1],
]
```

> Perceba que todas as linhas da matriz somam 1. Esse ponto é um padrão para todas as matrizes de transição e é importante para verificação de erros quando estivermos modelando qualquer problema.

Então, já temos em mãos **a matriz de transição para a ação 0**!

No que diz respeito à matriz para a ação 0, sua construção passo a passo fica como exercício para o leitor. A sua forma final será:

```python
transicao_d3 = [
    [0, 1 / 3, 1 / 3, 1 / 3,   0,     0],
    [0,   0,   1 / 3, 1 / 3, 1 / 3,   0],
    [0,   0,     0,   1 / 3, 1 / 3, 1 / 3],
    [0,   0,     0,     0,   2 / 3, 1 / 3],
    [0,   0,     0,   1 / 3, 1 / 3, 1 / 3],
    [0,   0,     0,     0,     0,     1],
]
```

Temos, enfim, a definição do nosso **MDP** para a versão reduzida que formulamos.
