

## 1. O que é a GLSL? Quais os dois tipos de shaders são obrigatórios no pipeline programável da versão atual que trabalhamos em aula e o que eles processam?

A **GLSL (OpenGL Shading Language)** é a linguagem de programação usada para escrever *shaders* no OpenGL. Baseada em C, ela é executada diretamente na GPU e permite controlar o processamento de vértices, fragmentos e outras etapas do pipeline gráfico programável.

Na versão moderna do OpenGL (core profile, 3.3+), os dois tipos de shaders obrigatórios são:

- **Vertex Shader:** processa cada vértice individualmente. É responsável por aplicar transformações (modelagem, visualização e projeção) e posicionar os vértices corretamente na tela.
- **Fragment Shader:** processa cada fragmento (potencial pixel) gerado após a rasterização. Define a cor final do pixel, podendo incluir efeitos de iluminação, textura, transparência e sombreamento.

Outros tipos de shaders, como *geometry*, *tessellation* e *compute shaders*, são opcionais.

---

## 2. O que são primitivas gráficas? Como fazemos o armazenamento dos vértices na OpenGL?

As **primitivas gráficas** são as formas básicas utilizadas pelo OpenGL para desenhar objetos. Elas são compostas por vértices e podem representar:

- Pontos (`GL_POINTS`)
- Linhas (`GL_LINES`, `GL_LINE_STRIP`)
- Triângulos (`GL_TRIANGLES`, `GL_TRIANGLE_STRIP`, `GL_TRIANGLE_FAN`)

O armazenamento dos vértices é feito diretamente na **memória da GPU**, utilizando **buffers**. Cada vértice contém informações como posição, cor, normal e coordenadas de textura.  
Esses dados são enviados à GPU com comandos como:

```c
glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
```


## 3. Explique o que é VBO, VAO e EBO, e como se relacionam (se achar mais fácil, pode fazer um gráfico representando a relação entre eles). 




### VBO (Vertex Buffer Object)
O **VBO** é um buffer armazenado na memória da GPU que contém os **dados brutos dos vértices**, como posição, cor, normais e coordenadas de textura.  
Ele permite que a GPU acesse rapidamente esses dados durante o processo de renderização, evitando o envio repetido de informações pela CPU.

### EBO (Element Buffer Object)
O **EBO**, também chamado de **Index Buffer Object (IBO)**, armazena **índices** que indicam **a ordem em que os vértices devem ser desenhados**.  
Isso possibilita o **reaproveitamento de vértices**, evitando duplicações e reduzindo o tamanho dos dados.  
Por exemplo, ao desenhar um quadrado formado por dois triângulos, é possível referenciar os mesmos vértices nos dois triângulos.

### VAO (Vertex Array Object)
O **VAO** é um objeto que **guarda as configurações de estado** sobre como os vértices estão organizados.  
Ele registra quais buffers (VBO e EBO) estão vinculados e como os atributos dos vértices (posição, cor, textura) estão definidos.  
Assim, basta ativar o VAO para renderizar o objeto novamente, sem precisar reconfigurar tudo manualmente.

---

## Relação entre eles

1. O **VBO** contém os dados dos vértices.
2. O **EBO** contém os índices que definem a ordem de desenho dos vértices.
3. O **VAO** é o objeto que conecta e organiza o uso do VBO e do EBO.

Quando um VAO é vinculado, ele ativa automaticamente o VBO e o EBO configurados, e o OpenGL sabe exatamente onde buscar os dados para renderizar as primitivas gráficas.

