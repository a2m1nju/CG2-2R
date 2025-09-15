#include <iostream>
#include <cstdlib>
#include <ctime>
#include <GL/glew.h>
#include <GL/freeglut.h>
#include <GL/freeglut_ext.h>

GLvoid drawScene();
GLvoid Reshape(int w, int h);
GLvoid Keyboard(unsigned char key, int x, int y);
GLvoid Mouse(int button, int state, int x, int y);

// 사각형 데이터 구조
struct Rect {
    float x1, y1, x2, y2; // 좌표
    float r, g, b;        // 색상
    float scale;          // 크기 배율
};

Rect rects[4];   // 4개의 전경 사각형
Rect bgRects[4]; // 4개의 배경 영역
float minScale = 0.5f;
float maxScale = 1.0f;

// 랜덤 색상 설정
void setRandomColor(float& r, float& g, float& b) {
    r = (float)rand() / RAND_MAX;
    g = (float)rand() / RAND_MAX;
    b = (float)rand() / RAND_MAX;
}

// 사각형 초기화
void initRects() {
    // 화면 좌표 (-1 ~ 1) 기준 4분할
    rects[0] = { -1.0f, 0.0f, 0.0f, 1.0f, 1, 0, 0, 1.0f };   
    rects[1] = { 0.0f, 0.0f, 1.0f, 1.0f, 0, 1, 0, 1.0f };   
    rects[2] = { -1.0f,-1.0f, 0.0f, 0.0f, 0, 0, 1, 1.0f };   
    rects[3] = { 0.0f,-1.0f, 1.0f, 0.0f, 1, 1, 0, 1.0f };  

    // 배경도 똑같이 4분할
    for (int i = 0; i < 4; i++) {
        bgRects[i] = rects[i];
        setRandomColor(bgRects[i].r, bgRects[i].g, bgRects[i].b);
        bgRects[i].scale = 1.0f; // 배경은 크기 변하지 않음
    }
}

int main(int argc, char** argv)
{
    srand(static_cast<unsigned int>(time(NULL)));

    //--- glut 초기화
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Example1");

    initRects();

    //--- 콜백 함수 등록
    glutDisplayFunc(drawScene);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(Keyboard);
    glutMouseFunc(Mouse);

    glutMainLoop(); // 이벤트 처리 시작
    return 0;
}

GLvoid drawScene()
{
    glClear(GL_COLOR_BUFFER_BIT);

    // 1. 배경 먼저 그리기
    for (int i = 0; i < 4; i++) {
        glColor3f(bgRects[i].r, bgRects[i].g, bgRects[i].b);
        glRectf(bgRects[i].x1, bgRects[i].y1, bgRects[i].x2, bgRects[i].y2);
    }

    // 2. 전경 사각형 그리기
    for (int i = 0; i < 4; i++) {
        glColor3f(rects[i].r, rects[i].g, rects[i].b);

        float cx = (rects[i].x1 + rects[i].x2) / 2.0f;
        float cy = (rects[i].y1 + rects[i].y2) / 2.0f;
        float halfW = (rects[i].x2 - rects[i].x1) / 2.0f * rects[i].scale;
        float halfH = (rects[i].y2 - rects[i].y1) / 2.0f * rects[i].scale;

        glRectf(cx - halfW, cy - halfH, cx + halfW, cy + halfH);
    }

    glutSwapBuffers();
}

GLvoid Reshape(int w, int h)
{
    glViewport(0, 0, w, h);
}

GLvoid Keyboard(unsigned char key, int x, int y)
{
    switch (key) {
    case 'q':
        exit(0);
        break;
    }
    glutPostRedisplay();
}

bool isInsideRect(Rect& r, float x, float y, float scaleApply = true) {
    float cx = (r.x1 + r.x2) / 2.0f;
    float cy = (r.y1 + r.y2) / 2.0f;
    float halfW = (r.x2 - r.x1) / 2.0f;
    float halfH = (r.y2 - r.y1) / 2.0f;

    if (scaleApply) { // 전경 사각형만 scale 적용
        halfW *= r.scale;
        halfH *= r.scale;
    }

    return (x >= cx - halfW && x <= cx + halfW && y >= cy - halfH && y <= cy + halfH);
}

void Mouse(int button, int state, int x, int y)
{
    if (state == GLUT_DOWN) {
        int width = glutGet(GLUT_WINDOW_WIDTH);
        int height = glutGet(GLUT_WINDOW_HEIGHT);

        // 윈도우 좌표 → OpenGL 좌표 (-1~1)
        float fx = (float)x / width * 2.0f - 1.0f;
        float fy = 1.0f - (float)y / height * 2.0f;

        bool clickedInside = false;
        for (int i = 0; i < 4; i++) {
            if (isInsideRect(rects[i], fx, fy, true)) {
                clickedInside = true;
                if (button == GLUT_LEFT_BUTTON) { // 색상 변경
                    setRandomColor(rects[i].r, rects[i].g, rects[i].b);
                }
                else if (button == GLUT_RIGHT_BUTTON) { // 크기 축소
                    rects[i].scale -= 0.1f;
                    if (rects[i].scale < minScale)
                        rects[i].scale = minScale;
                }
                break;
            }
        }

        // 전경 사각형 외부 클릭 → 해당 배경 구역 색상 변경 or 해당 전경 사각형만 확대
        if (!clickedInside) {
            for (int i = 0; i < 4; i++) {
                if (isInsideRect(bgRects[i], fx, fy, false)) {
                    if (button == GLUT_LEFT_BUTTON) {
                        setRandomColor(bgRects[i].r, bgRects[i].g, bgRects[i].b);
                    }
                    else if (button == GLUT_RIGHT_BUTTON) {
                        rects[i].scale += 0.1f;
                        if (rects[i].scale > maxScale)
                            rects[i].scale = maxScale;
                    }
                    break;
                }
            }
        }
    }
    glutPostRedisplay();
}

