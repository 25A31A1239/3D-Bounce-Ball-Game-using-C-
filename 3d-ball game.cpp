#include <GL/glut.h>
#include <iostream>
#include <cmath>

float ballX = 0.0f;
float ballZ = 0.0f;

float velocityX = 0.05f;
float velocityZ = 0.04f;

float ballRadius = 0.5f;

float itemX = 3.0f;
float itemZ = 2.0f;

int score = 0;

void drawText(float x, float y, const char* text)
{
    glRasterPos2f(x, y);

    while (*text)
    {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}

void initLighting()
{
    GLfloat lightPos[] = {2.0f, 5.0f, 2.0f, 1.0f};
    GLfloat diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    glEnable(GL_COLOR_MATERIAL);
}

void drawGround()
{
    glColor3f(0.2f, 0.7f, 0.2f);

    glBegin(GL_QUADS);
        glVertex3f(-10, 0, -10);
        glVertex3f(-10, 0, 10);
        glVertex3f(10, 0, 10);
        glVertex3f(10, 0, -10);
    glEnd();
}

void drawBall()
{
    glPushMatrix();

    glTranslatef(ballX, ballRadius, ballZ);
    glColor3f(1.0f, 0.0f, 0.0f);

    glutSolidSphere(ballRadius, 50, 50);

    glPopMatrix();
}

void drawItem()
{
    glPushMatrix();

    glTranslatef(itemX, 0.5f, itemZ);
    glColor3f(1.0f, 1.0f, 0.0f);

    glutSolidCube(0.5);

    glPopMatrix();
}

void checkCollision()
{
    float dx = ballX - itemX;
    float dz = ballZ - itemZ;

    float distance = sqrt(dx * dx + dz * dz);

    if(distance < 0.8f)
    {
        score++;

        itemX = (rand() % 16) - 8;
        itemZ = (rand() % 16) - 8;

        std::cout << "Score: " << score << std::endl;
    }
}

void update(int value)
{
    ballX += velocityX;
    ballZ += velocityZ;

    if(ballX > 9 || ballX < -9)
        velocityX = -velocityX;

    if(ballZ > 9 || ballZ < -9)
        velocityZ = -velocityZ;

    checkCollision();

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    gluLookAt(
        0, 10, 12,
        0, 0, 0,
        0, 1, 0
    );

    drawGround();
    drawBall();
    drawItem();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(
        45.0,
        (double)w / h,
        1.0,
        100.0
    );

    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y)
{
    switch(key)
    {
        case 'w':
            velocityZ -= 0.01f;
            break;

        case 's':
            velocityZ += 0.01f;
            break;

        case 'a':
            velocityX -= 0.01f;
            break;

        case 'd':
            velocityX += 0.01f;
            break;

        case 27:
            exit(0);
    }
}

void init()
{
    glEnable(GL_DEPTH_TEST);
    initLighting();
    glClearColor(0.4f, 0.6f, 0.9f, 1.0f);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH
    );

    glutInitWindowSize(1000, 700);

    glutCreateWindow("3D Bounce Ball Game");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}