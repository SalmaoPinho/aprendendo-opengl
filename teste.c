/* programa linha.c */

/* Este programa tem como objetivo desenhar dois pontos na tela e ligá-los
*  com uma linha.
* Objetivos:
	- Entender como abrir uma janela;
	- Definir sistemas de coordenadas;
	- Limpar a tela;
	- Especificar cores de desenho.

    gcc teste.c -o teste.exe -lopengl32 -lglu32 -lfreeglut -lwinmm -lgdi32
    .\teste.exe
	*/

#include <windows.h>
#include <GL\glut.h>
#include <stdlib.h>

// prototipos das funcoes
void init(void);
void display(void);
void keyboard(unsigned char key, int x, int y);

// funcao principal
int main(int argc, char** argv){
  glutInit(&argc, argv);                                  // inicializa o glut
  glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);           // especifica o uso de cores e buffers
  glutInitWindowSize (256, 256);                          // especifica as dimensoes da janela
  glutInitWindowPosition (100, 100);                      // especifica aonde a janela aparece na tela
  glutCreateWindow ("Desenhando uma linha");              // cria a janela
  init();												  // define o estado inicial da janela antes de que qualquer desenho seja feito
  glutDisplayFunc(display);                               // funcao que sera redesenhada pelo GLUT
  glutKeyboardFunc(keyboard);                             // funcoes de teclado
  glutMainLoop();                                         // mostra todas as janelas criadas
  return 0;
}

// definicao de cada funcao

void init(void){
  glClearColor(1.0, 1.0, 1.0, 1.0);    // cor de fundo (R, G, B, Alfa (transparência))
  glOrtho (0, 256, 0, 256, -1 ,1);     // modo de projecao ortogonal (ortográfica)
} 
int offx=0,offy=0;
void drawline(int x1, int y1, int x2, int y2){
  glBegin(GL_LINES);
  glVertex2i(x1+offx,y1+offy);  glVertex2i(x2+offx,y2+offy);    // coordenadas inicial e final da linha
  glEnd();
}
int points[10][2] = {{10,90}, {10,50}, {40,50}, {40,10}, {90,10}, {90,50}, {70,50}, {70,70}, {100,70},{100,90}};
int bpoints[6][2] = {{10,90}, {10,50}, {60,80}, {10,10}, {60,10}, {90,90}};
int cpoints[12][2] ={{10,10},{40,40}, {20,40}, {40,60}, {30,60}, {50,80}, {60,80}, {80,60},
 {70,60}, {90,40}, {70,40}, {100,10}};
 int dpoints[5][2] = {{35,10}, {75,10}, {20,50}, {90,50}, {55,75}};
void display(void){
  glClear(GL_COLOR_BUFFER_BIT);               // limpa a janela
  glColor3f (0.0, 0.0, 0.0);                  // cor da linha
  int i=0,e=0;
  for (; i < 10; i++)
  {
    e = i+1;
    if (e==10)
    {
      e=0;
    }
    drawline(points[i][0], points[i][1], points[e][0], points[e][1]);
  }
  offx=150;
    for (i=0; i < 3; i++)
  {
    int e = i+1;
    if (e==3)
    {
      e=0;
    }
    drawline(bpoints[i][0], bpoints[i][1], bpoints[e][0], bpoints[e][1]);
  }
  for (; i < 6; i++)
  {
    int e = i+1;
    if (e==6)
    {
      e=3;
    }
    drawline(bpoints[i][0], bpoints[i][1], bpoints[e][0], bpoints[e][1]);
  }
  offx=0; offy=150;
  for (i=0; i < 12; i++)
  {
    int e = i+1;
    if (e==12)
    {
      e=0;
    }
    drawline(cpoints[i][0], cpoints[i][1], cpoints[e][0], cpoints[e][1]);
  }
  offx=150; offy=150;
    for (i=0; i < 5; i++)
  {
    for (e=0; e < 5; e++)
    {
      drawline(dpoints[i][0], dpoints[i][1], dpoints[e][0], dpoints[e][1]);
    }
  }
  glFlush();

}
void keyboard(unsigned char key, int x, int y){
  switch (key) {
  case 27:                                         // tecla Esc (encerra o programa)
	exit(0);
	break;
  }
}
