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
void reshape(int w, int h);

// funcao principal
int main(int argc, char** argv){
  glutInit(&argc, argv);                                  // inicializa o glut
  glutInitDisplayMode (GLUT_SINGLE | GLUT_RGB);           // especifica o uso de cores e buffers
  glutInitWindowSize(1024, 768); // 1024x768
  glutInitWindowPosition (100, 100);                      // especifica aonde a janela aparece na tela
  glutCreateWindow ("Desenhando uma linha");              // cria a janela
  init();												  // define o estado inicial da janela antes de que qualquer desenho seja feito
  glutDisplayFunc(display);                               // funcao que sera redesenhada pelo GLUT
  glutKeyboardFunc(keyboard);                             // funcoes de teclado
  glutReshapeFunc(reshape);                              // adicione antes de glutMainLoop()
  glutMainLoop();                                         // mostra todas as janelas criadas
  return 0;
}

// definicao de cada funcao

void init(void){
  glClearColor(1.0, 1.0, 1.0, 1.0);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, 1024, 0, 768, -1, 1);
  glMatrixMode(GL_MODELVIEW);
}

void reshape(int w, int h){
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  glOrtho(0, w, 0, h, -1, 1);
  glMatrixMode(GL_MODELVIEW);
}

int offx=0,offy=0;
void drawline(int x1, int y1, int x2, int y2){
  glBegin(GL_LINES);
  glVertex2i(x1+offx,y1+offy);  glVertex2i(x2+offx,y2+offy);    // coordenadas inicial e final da linha
  glEnd();
}
void drawlineloop(int n, int v[][2]){
  glBegin(GL_LINE_LOOP);
  for (int i=0; i < n; i++)
  {
    glVertex2i(v[i][0]+offx,v[i][1]+offy);    // coordenadas inicial e final da linha
  }
  glEnd();
}
void drawtriangles(int v[][2]){
  glBegin(GL_TRIANGLES);
  for (int i=0; i < 6; i++)
  {
    glVertex2i(v[i][0]+offx,v[i][1]+offy);    // coordenadas inicial e final da linha
  }
  glEnd();
}

void drawpoly (int n, int v[][2]){
  glBegin(GL_POLYGON);
  for (int i=0; i < n; i++)
  {
    glVertex2i(v[i][0]+offx,v[i][1]+offy);    // coordenadas inicial e final da linha
  }
  glEnd();
}
int points[10][2] = {{10,90}, {10,50}, {40,50}, {40,10}, {90,10}, {90,50}, {70,50}, {70,70}, {100,70},{100,90}};
int bpoints[6][2] = {{10,90}, {10,50}, {60,80}, {10,10}, {60,10}, {90,90}};
int cpoints[12][2] ={{10,10},{40,40}, {20,40}, {40,60}, {30,60}, {50,80}, {60,80}, {80,60},
 {70,60}, {90,40}, {70,40}, {100,10}};
 int dpoints[5][2] = {{35,10}, {75,10}, {20,50}, {90,50}, {55,75}};

// Desenha todas as formas centradas na origem (0,0)
// Centro das formas: x=(10+100)/2=55, y=(160+690)/2=425
void formloop()
{
  offx = -55;
  offy = 600 - 425;   // 175
  drawlineloop(10, points);
  offy = 450 - 425;   // 25
  drawtriangles(bpoints);
  offy = 300 - 425;   // -125
  drawlineloop(12, cpoints);
  offy = 150 - 425;   // -275
  for (int i=0; i < 5; i++)
  {
    for (int e=0; e < 5; e++)
    {
      drawline(dpoints[i][0], dpoints[i][1], dpoints[e][0], dpoints[e][1]);
    }
  }
  offx = 0;
  offy = 0;
}

void display(void){
  glClear(GL_COLOR_BUFFER_BIT);               // limpa a janela
  glColor3f (0.0, 0.0, 0.0);

  for (int i=0; i<3; i++)
  {
    glPushMatrix();

    // Posiciona o grupo na tela
    glTranslatef(150 + i*300, 384, 0);

    // Rotaciona (as formas ja estao centradas na origem)
    if (i==1) {
      glColor3f (1.0, 0.0, 0.0);
      glRotatef(60, 0, 0, 1);
    } else if (i==2) {
      glColor3f (0.0, 0.0, 1.0);
      glRotatef(120, 0, 0, 1);
    }

    formloop();
    glPopMatrix();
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
