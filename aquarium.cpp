/*
=========================================================
        ADVANCED INTERACTIVE OPENGL AQUARIUM
=========================================================

FEATURES:
✔ Aquarium with colorful fishes
✔ Plants and herbs
✔ 2 auto moving fishes
✔ 1 user controlled fish
✔ Bubble generation using mouse pointer
✔ Multiple bubbles
✔ Bubble auto disappearance
✔ Time increasing/decreasing bar
✔ Water purity warning popup
✔ Right click menu:
      - Change Water
      - Oxygen Quantity
      - Add Food
✔ Random oxygen values
✔ Food particles

---------------------------------------------------------
CONTROLS
---------------------------------------------------------
W -> Move Fish Up
S -> Move Fish Down
A -> Move Fish Left
D -> Move Fish Right

B -> Create bubbles at mouse pointer

+ -> Increase Time
- -> Decrease Time

RIGHT CLICK -> Open Menu

ESC -> Exit
=========================================================
*/

#include <GL/glut.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <cstdio>

float fishX = 0;
float fishY = 0;

float autoFish1X = -0.5;
float autoFish2X = 0.2;

float timeBar = 20;

bool warningPopup = false;

float waterR = 0.0f;
float waterG = 0.5f;
float waterB = 0.8f;

bool showFood = false;

char oxygenText[50] = "Oxygen: 80%";

// Mouse position
float mouseX = 0;
float mouseY = 0;

// Bubble system
float bubbles[100][2];
float bubbleLife[100];

int bubbleCount = 0;

void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    for(int i = 0; text[i] != '\0'; i++)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

void drawFish(float x, float y,
              float r, float g, float b,
              float scale)
{
    glColor3f(r,g,b);

    // Body
    glBegin(GL_POLYGON);

    for(int i=0;i<360;i++)
    {
        float angle = i * 3.1416 / 180;

        glVertex2f(
            x + cos(angle)*0.08*scale,
            y + sin(angle)*0.04*scale
        );
    }

    glEnd();

    // Tail
    glBegin(GL_TRIANGLES);

    glVertex2f(x-0.08*scale,y);
    glVertex2f(x-0.14*scale,y+0.05*scale);
    glVertex2f(x-0.14*scale,y-0.05*scale);

    glEnd();

    // Eye
    glColor3f(0,0,0);

    glPointSize(5);

    glBegin(GL_POINTS);

    glVertex2f(x+0.04*scale,y+0.01*scale);

    glEnd();
}

void drawPlants()
{
    for(float x=-0.7; x<=0.7; x+=0.25)
    {
        // Stem
        glColor3f(0.0,0.6,0.0);

        glLineWidth(4);

        glBegin(GL_LINES);

        glVertex2f(x,-0.8);
        glVertex2f(x,-0.4);

        glEnd();

        // Leaves
        glColor3f(0.0,0.9,0.2);

        glBegin(GL_TRIANGLES);

        glVertex2f(x,-0.55);
        glVertex2f(x-0.05,-0.48);
        glVertex2f(x+0.05,-0.48);

        glVertex2f(x,-0.65);
        glVertex2f(x-0.05,-0.58);
        glVertex2f(x+0.05,-0.58);

        glEnd();
    }
}

void drawFood()
{
    if(showFood)
    {
        glColor3f(1,0.5,0);

        for(float x=-0.2; x<=0.2; x+=0.05)
        {
            glBegin(GL_POLYGON);

            glVertex2f(x,0.2);
            glVertex2f(x+0.01,0.18);
            glVertex2f(x-0.01,0.18);

            glEnd();
        }
    }
}

void drawBubbles()
{
    glColor3f(1,1,1);

    for(int i=0;i<bubbleCount;i++)
    {
        glBegin(GL_LINE_LOOP);

        for(int j=0;j<360;j++)
        {
            float angle = j * 3.1416 / 180;

            glVertex2f(
                bubbles[i][0] + cos(angle)*0.015,
                bubbles[i][1] + sin(angle)*0.015
            );
        }

        glEnd();
    }
}

void drawTimeBar()
{
    // Border
    glColor3f(1,1,1);

    glBegin(GL_LINE_LOOP);

    glVertex2f(0.85,-0.8);
    glVertex2f(0.95,-0.8);
    glVertex2f(0.95,0.8);
    glVertex2f(0.85,0.8);

    glEnd();

    // Fill
    glColor3f(0,1,0);

    glBegin(GL_QUADS);

    glVertex2f(0.85,-0.8);
    glVertex2f(0.95,-0.8);
    glVertex2f(0.95,-0.8 + (timeBar/100.0)*1.6);
    glVertex2f(0.85,-0.8 + (timeBar/100.0)*1.6);

    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Water
    glColor3f(waterR, waterG, waterB);

    glBegin(GL_QUADS);

    glVertex2f(-0.8,-0.8);
    glVertex2f(0.8,-0.8);
    glVertex2f(0.8,0.8);
    glVertex2f(-0.8,0.8);

    glEnd();

    // Aquarium Border
    glColor3f(1,1,1);

    glBegin(GL_LINE_LOOP);

    glVertex2f(-0.8,-0.8);
    glVertex2f(0.8,-0.8);
    glVertex2f(0.8,0.8);
    glVertex2f(-0.8,0.8);

    glEnd();

    drawPlants();

    // User fish
    drawFish(fishX, fishY, 1,0,0,1.0);

    // Auto fishes
    drawFish(autoFish1X,0.45,1,1,0,0.8);

    drawFish(autoFish2X,-0.35,0,1,1,1.1);

    drawFood();

    drawBubbles();

    // Time text
    glColor3f(1,1,1);

    drawText(0.84,0.83,"TIME");

    drawTimeBar();

    // Oxygen text
    drawText(-0.95,0.9,oxygenText);

    // Warning popup
    if(warningPopup)
    {
        glColor3f(1,0,0);

        glBegin(GL_QUADS);

        glVertex2f(-0.35,-0.1);
        glVertex2f(0.35,-0.1);
        glVertex2f(0.35,0.1);
        glVertex2f(-0.35,0.1);

        glEnd();

        glColor3f(1,1,1);

        drawText(-0.28,0.0,
                 "Purity Of Water Is LOW!");
    }

    glutSwapBuffers();
}

void update(int value)
{
    // Fish movement inside aquarium

    autoFish1X += 0.004;

    autoFish2X += 0.006;

    // Loop inside aquarium

    if(autoFish1X > 0.78)
        autoFish1X = -0.78;

    if(autoFish2X > 0.78)
        autoFish2X = -0.78;

    // Bubble movement

    for(int i=0;i<bubbleCount;i++)
    {
        bubbles[i][1] += 0.002;

        bubbleLife[i] += 0.016;

        // Remove bubbles

        if(bubbleLife[i] > 10 ||
           bubbles[i][1] > 0.78)
        {
            for(int j=i;j<bubbleCount-1;j++)
            {
                bubbles[j][0] =
                    bubbles[j+1][0];

                bubbles[j][1] =
                    bubbles[j+1][1];

                bubbleLife[j] =
                    bubbleLife[j+1];
            }

            bubbleCount--;
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

void mouseMotion(int x, int y)
{
    mouseX = (x / 500.0f) - 1.0f;

    mouseY = 1.0f - (y / 350.0f);
}

void keyboard(unsigned char key,
              int x, int y)
{
    switch(key)
    {
        case 'w':
            fishY += 0.05;
            break;

        case 's':
            fishY -= 0.05;
            break;

        case 'a':
            fishX -= 0.05;
            break;

        case 'd':
            fishX += 0.05;
            break;

        case 'b':

            // Only inside aquarium

            if(mouseX > -0.8 &&
               mouseX < 0.8 &&
               mouseY > -0.8 &&
               mouseY < 0.8)
            {
                for(int i=0;i<5;i++)
                {
                    if(bubbleCount < 100)
                    {
                        bubbles[bubbleCount][0] =
                            mouseX +
                            (rand()%10)/500.0f;

                        bubbles[bubbleCount][1] =
                            mouseY +
                            (rand()%10)/500.0f;

                        bubbleLife[bubbleCount] = 0;

                        bubbleCount++;
                    }
                }
            }

            break;

        case '+':

            timeBar += 10;

            if(timeBar > 70)
            {
                warningPopup = true;
            }

            break;

        case '-':

            timeBar -= 10;

            if(timeBar < 70)
            {
                warningPopup = false;
            }

            break;

        case 27:
            exit(0);
    }

    glutPostRedisplay();
}

void menu(int option)
{
    switch(option)
    {
        case 1:

            // Change water

            waterR = 0;
            waterG = 0.7;
            waterB = 1;

            warningPopup = false;

            break;

        case 2:
        {
            // Oxygen quantity

            int oxygen =
                rand()%41 + 60;

            sprintf(oxygenText,
                    "Oxygen: %d%%",
                    oxygen);

            break;
        }

        case 3:

            // Add food

            showFood = true;

            break;
    }

    glutPostRedisplay();
}

void init()
{
    glClearColor(0,0,0,1);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(-1,1,-1,1);
}

int main(int argc, char** argv)
{
    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1000,700);

    glutCreateWindow(
        "Advanced Interactive Aquarium");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutPassiveMotionFunc(mouseMotion);

    glutTimerFunc(16, update, 0);

    // Right click menu

    glutCreateMenu(menu);

    glutAddMenuEntry("Change Water",1);

    glutAddMenuEntry("Oxygen Quantity",2);

    glutAddMenuEntry("Add Food",3);

    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutMainLoop();

    return 0;
}