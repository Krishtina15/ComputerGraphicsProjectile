#include <GL/glut.h>
#include <cmath>
#include <sstream>
#include <string>

using namespace std;

/* GLOBAL VARIABLES */
float angle = 45.0f;
float velocity = 50.0f;
float g = 9.8f;          // Earth gravity by default
float t = 0.0f;
float dt = 0.05f;
float x = 0.0f, y = 0.0f;

bool paused = false;

float maxHeight = 0.0f;
float rangeVal = 0.0f;
float timeOfFlight = 0.0f;

int winW = 800, winH = 600;
float scale = 10.0f;     // pixels per meter

/* TEXT FUNCTION */
void drawText(float x, float y, string text) {
    glRasterPos2f(x, y);
    for (char c : text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
}

/* GRID */
void drawGrid() {
    glColor3f(0.85, 0.85, 0.85);
    glLineWidth(1);

    glBegin(GL_LINES);
    for (int i = 0; i <= winW; i += 50) {
        glVertex2f(i, 0);
        glVertex2f(i, winH);
    }
    for (int i = 0; i <= winH; i += 50) {
        glVertex2f(0, i);
        glVertex2f(winW, i);
    }
    glEnd();
}

/* AXES */
void drawAxes() {
    glColor3f(0, 0, 0);
    glLineWidth(2);

    glBegin(GL_LINES);
    glVertex2f(0, 0); glVertex2f(winW, 0);   // X-axis
    glVertex2f(0, 0); glVertex2f(0, winH);   // Y-axis
    glEnd();
}

/* UPDATE */
void update(int) {
    if (!paused) {
        t += dt;
        float rad = angle * M_PI / 180.0;

        x = velocity * cos(rad) * t;
        y = velocity * sin(rad) * t - 0.5 * g * t * t;

        if (y > maxHeight)
            maxHeight = y;

        if (y < 0) {
            rangeVal = x;
            t = 0;
            x = y = 0;
            maxHeight = 0;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(20, update, 0);
}

/* DISPLAY */
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawGrid();
    drawAxes();

    /* Trajectory */
    glColor3f(0, 0, 1);
    glBegin(GL_LINE_STRIP);
    float tt = 0;
    while (true) {
        float rad = angle * M_PI / 180.0;
        float tx = velocity * cos(rad) * tt;
        float ty = velocity * sin(rad) * tt - 0.5 * g * tt * tt;
        if (ty < 0) break;
        glVertex2f(tx * scale, ty * scale);
        tt += dt;
    }
    glEnd();

    /* Max Height Line */
    glColor3f(0, 1, 0);
    glBegin(GL_LINES);
    glVertex2f(0, maxHeight * scale);
    glVertex2f(winW, maxHeight * scale);
    glEnd();

    /* Range Line */
    glColor3f(1, 0, 1);
    glBegin(GL_LINES);
    glVertex2f(rangeVal * scale, 0);
    glVertex2f(rangeVal * scale, winH);
    glEnd();

    /* Projectile */
    glColor3f(1, 0, 0);
    glPointSize(8);
    glBegin(GL_POINTS);
    glVertex2f(x * scale, y * scale);
    glEnd();

    /* Time of Flight */
    timeOfFlight = (2 * velocity * sin(angle * M_PI / 180.0)) / g;

    /* Info Text */
    drawText(10, winH - 20, "Angle: " + to_string((int)angle) + " deg");
    drawText(10, winH - 40, "Velocity: " + to_string((int)velocity) + " m/s");
    drawText(10, winH - 60, "Gravity: " + to_string(g) + " m/s^2");
    drawText(10, winH - 80, "Time of Flight: " + to_string(timeOfFlight) + " s");

    drawText(10, 20, "A/Z Angle  S/X Velocity  P Pause  R Reset");
    drawText(10, 35, "1 Earth  2 Moon  3 Mars  Q Quit");

    glutSwapBuffers();
}

/* KEYBOARD */
void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 'a': angle += 5; break;
        case 'z': angle -= 5; break;
        case 's': velocity += 5; break;
        case 'x': velocity -= 5; break;
        case 'p': paused = !paused; break;
        case 'r': t = x = y = maxHeight = 0; break;
        case '1': g = 9.8; break;   // Earth
        case '2': g = 1.62; break;  // Moon
        case '3': g = 3.7; break;   // Mars
        case 'q': exit(0);
    }
}

/* RESHAPE */
void reshape(int w, int h) {
    winW = w; winH = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, w, 0, h);
    glMatrixMode(GL_MODELVIEW);
}

/* MAIN */
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Projectile Motion Simulation");

    glClearColor(1, 1, 1, 1);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(20, update, 0);

    glutMainLoop();
    return 0;
}
