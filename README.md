# Illidan

O objetivo deste projeto é construir um material teórico, didático e com exemplos de código que abordem **Processos Markovianos de Decisão (PMD ou MDPs)**, **Programação Dinâmica** e **Deep Q-Networks (DQN)** aplicados a ambientes interativos e jogos.

## Ementa

A ementa a respeito deste projeto contém as seguintes seções:

1. Revisão dos pré-requisitos matemáticos em Probabilidade, Álgebra Linear e Cálculo Multivariável;

2. Resumo acerca das ferramentas e bibliotecas utilizadas;

3. Formalismos de Processos Markovianos de Decisão (MDPs), Jogos Estocásticos (*Markov Games*) e Equações de Bellman;

4. Implementações básicas de algoritmos fundamentais de Programação Dinâmica (*Policy Iteration*, *Value Iteration*) e Aprendizado Tabular (TD, SARSA e Q-Learning);

5. Aproximação de funções, Tríade Mortal e fundamentos de **Deep Q-Networks (DQN)** (*Experience Replay* e *Target Network*);

6. API entre C++ e Python, criando *wrappers* com Cython, e aplicabilidade em jogos e simulações.

## APIs e Tecnologias

### [NumPy](https://numpy.org/): "The fundamental package for scientific computing with Python."

### [PyTorch](https://pytorch.org/): "Tensors and Dynamic neural networks in Python with strong GPU acceleration."

### [Cython](https://cython.org/): "Cython is an optimising static compiler for both the Python programming language and the extended Cython programming language (based on Pyrex). It makes writing C extensions for Python as easy as Python itself."

### [Random](https://cplusplus.com/reference/random/?kw=random): "This header introduces random number generation facilities."

## Bibliografia

A base teórica a respeito de MDPs e Aprendizado por Reforço terá como principal referência:

### _Reinforcement Learning, An Introduction. Second Edition - Sutton & Barto_

Fundamentação de Deep Q-Networks (DQN):

### _MNIH, V. et al. Human-level control through deep reinforcement learning. Nature, v. 518, n. 7540, p. 529–533, 2015._

Revisões para Probabilidade, Estatística e Deep Learning:

### _DEGROOT, M.H., SCHERVISH, M.J. Probability and Statistics, Addison Wesley, 4th edition (2011)._

### _GOODFELLOW, I., BENGIO, Y., COURVILLE, A. Deep Learning. MIT Press, 2016._

Estudos a respeito da modularização e interface C++/Python:

### _Cython: A Guide for Python Programmers, Kurt W. Smith._

## Divertissement: "você não está preparado!"

Illidan Stormrage é um personagem do universo de Warcraft. Conhecido por sua força e habilidade, ele é um dos personagens mais icônicos do jogo, além de ser muito estiloso e popular.

<img src="/assets/Illidan.jpg" width=400>

### O Agente Não Treinado

A frase mais icônica do Illidan encaixa como uma luva na definição de um agente de Aprendizado por Reforço no "Episódio 0". Quando um modelo de RL é instanciado em um ambiente, ele não sabe absolutamente nada sobre as regras do jogo, não sabe o que é bom ou ruim. Ele literalmente **não está preparado**. É através de milhares de tentativas, erros e punições que ele aprende a dominar o ambiente.

### Visão Espectral e a Representação de Estado (MDP)

Illidan sacrificou seus olhos normais e ganhou a "Visão Espectral", permitindo que ele visse a magia e a energia bruta do mundo em vez do mundo físico. Em MDPs, o nosso agente de IA também é "cego" para os gráficos do jogo. Ele não vê as texturas ou a iluminação; ele enxerga apenas a matriz de estados, os valores numéricos, as recompensas e as probabilidades de transição. Ele tem a própria visão espectral.

### Sacrifício pelo Objetivo Maior (Maximização de Recompensa a Longo Prazo)

A história do Illidan é marcada por tomar decisões moralmente duvidosas e aceitar perdas no curto prazo (punições imediatas) com o objetivo de derrotar a Legião Ardente no futuro (a grande recompensa final). Esse é o coração do Aprendizado por Reforço: encontrar uma Política Ótima que maximize a recompensa cumulativa a longo prazo, mesmo que isso signifique perder alguns pontos no presente para ganhar o jogo no final.

## Autor

- [Lucas Neves Souza](https://github.com/fatorarpolinomio)

- Com participação especial da queridíssima: [Letícia Sati](https://github.com/sati-dev2007)
