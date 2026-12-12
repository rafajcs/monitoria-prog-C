# Material de Monitoria de Programação C

Este repositório reúne o material complementar utilizado para as monitorias da disciplina de Programação C. O projeto foi elaborado para auxiliar alunos que já possuem experiência prévia com programação (especialmente Python) na transição para a linguagem C.

A proposta pedagógica deste repositório não é apenas ensinar a sintaxe do C, mas também instigar os alunos a entenderem o que acontece por baixo dos panos (representação em memória, alocação, etc).

> **Aviso:** Este projeto está em **desenvolvimento contínuo**. A apostila completa (Partes I a VII) e os guias rápidos (Capítulos 1 a 17) estão concluídos, enquanto slides, códigos de exemplo e listas de exercícios continuam sendo expandidos ao longo do semestre conforme o andamento das monitorias.

## Estrutura do Repositório

O repositório é organizado para separar o material mais detalhado (apostila) do material mais conciso (slides) e dos materiais práticos (códigos e exercícios).

- **`apostila/`**: Contém o código-fonte em LaTeX da apostila, que é o material principal e mais aprofundado.
- **`guias/`**: Guias rápidos e práticos em Markdown para lembrar rapidamente o assunto e programar (estilo cheatsheet).
- **`slides/`**: Contém os slides de apoio usados durante as sessões de monitoria, sendo mais focados, visuais e concisos.
- **`codigos/`**: Contém exemplos de código C referentes a cada capítulo. Os códigos são organizados por assunto para fácil compilação e teste.
- **`exercicios/`**: Exercícios separados por capítulo. Cada capítulo tem exercícios com progressão: fixação, aplicação e desafio.
- **`docs/`**: Documentos de apoio, planejamento da monitoria e guias de contribuição.

## Como utilizar

- **Onde encontrar a Apostila**: O arquivo PDF da apostila pode ser gerado a partir do diretório `apostila/` (ver instruções abaixo) ou baixado caso disponibilizado nas releases.
- **Guias Rápidos em Markdown**: Acesse a pasta `guias/` para resumos práticos orientados à programação, ideais para visualizar direto no GitHub.
  - [1. Introdução](guias/01-introducao.md)
  - [2. Variáveis, Tipos e Operadores](guias/02-variaveis-tipos-operadores.md)
  - [3. Controle de Fluxo](guias/03-controle-de-fluxo.md)
  - [4. Funções](guias/04-funcoes.md)
  - [5. Vetores](guias/05-vetores.md)
  - [6. Strings](guias/06-strings.md)
  - [7. Arrays Multidimensionais](guias/07-arrays-multidimensionais.md)
  - [8. Ponteiros](guias/08-ponteiros.md)
  - [9. Organização da Memória](guias/09-organizacao-da-memoria.md)
  - [10. Alocação Dinâmica](guias/10-alocacao-dinamica.md)
  - [11. Structs e Enums](guias/11-structs-e-enums.md)
  - [12. Modularização](guias/12-modularizacao.md)
  - [13. Estruturas de Dados Básicas](guias/13-estruturas-de-dados.md)
  - [14. Manipulação Bit a Bit](guias/14-manipulacao-bit-a-bit.md)
  - [15. Recursão](guias/15-recursao.md)
  - [16. Depuração](guias/16-depuracao.md)
  - [17. Algoritmos de Ordenação](guias/17-algoritmos-de-ordenacao.md)

- **Onde encontrar os Slides**: Acesse a pasta `slides/` e procure o diretório do capítulo correspondente.
- **Onde encontrar Exercícios e Códigos**: Navegue em `exercicios/` para testar seus conhecimentos e em `codigos/` para ler e executar os exemplos em C abordados nos capítulos.

## Como compilar a Apostila

A apostila foi escrita em LaTeX. Para compilar o documento em PDF (usando **XeLaTeX** ou **LuaLaTeX**, necessários devido ao pacote `fontspec` e ao suporte completo a Unicode):

```bash
cd apostila
lualatex main.tex
# ou
xelatex main.tex
```

## Como compilar os códigos em C

Para compilar e executar os códigos de exemplo (assumindo o GCC):

```bash
cd codigos/01-introducao
gcc hello.c -o hello
./hello
```

## Estado Atual do Desenvolvimento

- **Parte I — Fundamentos de C (Caps. 1 a 4):** Concluída (apostila + guias)
- **Parte II — Organização dos Dados (Caps. 5 a 7):** Concluída (apostila + guias)
- **Parte III — Gerenciamento de Memória (Caps. 8 a 10):** Concluída (apostila + guias)
- **Parte IV — Programação Modular (Caps. 11 a 13):** Concluída (apostila + guias)
- **Parte V — Tópicos Avançados (Caps. 14 a 16):** Concluída (apostila + guias)
- **Parte VI — Para ir além (Cap. 17 + Representação de Texto):** Concluída (apostila + guia Cap. 17)
- **Parte VII — Apêndices (A, B e C):** Concluída (apostila)
