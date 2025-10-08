# 3. Utilizando a câmera 2D do exercício anterior, desenhe algo na tela  
**O que acontece quando posicionamos os objetos? Por que é útil essa configuração?**

## O que acontece ao posicionar objetos
- Cada objeto é levado do seu **espaço local** ao **espaço do mundo** pela *model matrix*  
  → Translações movem; rotações mudam a orientação; escalas alteram o tamanho.  
- A **câmera 2D** aplica a *view matrix* (inverso da posição/rotação da câmera), convertendo o mundo em **espaço da câmera**.  
- A **projeção ortográfica** mapeia para o **espaço NDC (−1..1)** e o **viewport** converte para **pixels da tela**.  
- Em 2D ortográfico, não há perspectiva — mover no mundo muda a posição na tela de forma linear e previsível.

## Por que essa configuração é útil
- **Separação de responsabilidades:** geometria/transformações no objeto; enquadramento/zoom/pan na câmera.  
- **Escala previsível (pixel-perfect):** ideal para UI, HUDs, jogos 2D e *tilemaps* sem distorção.  
- **Consistência entre resoluções:** define-se a área ortográfica em unidades de mundo, mantendo o enquadramento entre diferentes tamanhos e proporções de tela.  
- **Suporte a múltiplos viewports:** facilita *split-screen*, mini-mapas e editores de nível.  

