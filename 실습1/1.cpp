#include <iostream>
#include <cstdlib>
#include <ctime>
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <GL/freeglut_ext.h>

GLvoid drawScene();
GLvoid Reshape(int w, int h);
GLvoid Keyboard(unsigned char key, int x, int y);

float bgColor[3] = { 1.0f, 1.0f, 1.0f };
bool timerOn = false;

void Timer(int value);

void setRandomColor() {
    bgColor[0] = (float)rand() / RAND_MAX;
    bgColor[1] = (float)rand() / RAND_MAX;
    bgColor[2] = (float)rand() / RAND_MAX;
}

int main(int argc, char** argv)
{
    srand(static_cast<unsigned int>(time(NULL)));

    //--- glut 초기화
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(0, 0);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Example1");

    //--- glew 초기화
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "Unable to initialize GLEW" << std::endl;
        exit(EXIT_FAILURE);
    }
    else {
        std::cout << "GLEW Initialized\n";
    }

    //--- 콜백 함수 등록
    glutDisplayFunc(drawScene);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(Keyboard);
    glutMainLoop(); // 이벤트 처리 시작
    return 0;
}

GLvoid drawScene()
{
    //--- 변경된 배경색 설정
    glClearColor(bgColor[0], bgColor[1], bgColor[2], 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glutSwapBuffers();
}

GLvoid Reshape(int w, int h)
{
    glViewport(0, 0, w, h);
}

GLvoid Keyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 'c':
        bgColor[0] = 0.0f; bgColor[1] = 1.0f; bgColor[2] = 1.0f;
        break;
    case 'm':
        bgColor[0] = 1.0f; bgColor[1] = 0.0f; bgColor[2] = 1.0f;
        break;
    case 'y':
        bgColor[0] = 1.0f; bgColor[1] = 1.0f; bgColor[2] = 0.0f;
        break;
    case 'a':
        setRandomColor();
        break;
    case 'w':
        bgColor[0] = 1.0f; bgColor[1] = 1.0f; bgColor[2] = 1.0f;
        break;
    case 'k':
        bgColor[0] = 0.0f; bgColor[1] = 0.0f; bgColor[2] = 0.0f;
        break;
    case 't':
        timerOn = true;
        glutTimerFunc(500, Timer, 0);
        break;
    case 's':
        timerOn = false;
        break;
    case 'q':
        exit(0);
        break;
    }
    glutPostRedisplay();
}

void Timer(int value)
{
    if (timerOn) {
        setRandomColor();
        glutPostRedisplay();
        glutTimerFunc(500, Timer, 0);
    }
}
