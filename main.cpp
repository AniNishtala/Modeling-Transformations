/*
 * GLUT Shapes Demo
 *
 * Written by Nigel Stewart November 2003
 *
 * This program is test harness for the sphere, cone
 * and torus shapes in GLUT.
 *
 * Spinning wireframe and smooth shaded shapes are
 * displayed until the ESC or q key is pressed.  The
 * number of geometry stacks and slices can be adjusted
 * using the + and - keys.
 */

#include <string.h>

#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

#include <stdlib.h>
#include <iostream>

#include <math.h>
using namespace std;

bool WireFrame= false;

float cubeZoom = 1.0f;     // Cube scaling factor
float sphereZoom = 1.0f;   // Sphere scaling factor
float teapotZoom = 1.0f;   // Teapot scaling factor
float globalRotateY = 0.0f;   // rotate whole scene
float cameraZoom = 10.0f;     // distance from camera (default)
bool globalMode = true;   // true = arrow keys rotate/zoom whole scene


float cubeRotateY = 0.0f;   // Cube rotation around y-axis
float sphereRotateY = 0.0f; // Sphere rotation around y-axis
float teapotRotateY = 0.0f; // Teapot rotation around y-axis

// Flags to select which object is active for transformations
bool controlCube = false;
bool controlSphere = false;
bool controlTeapot = false;

const GLfloat light_ambient[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
const GLfloat light_diffuse[]  = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat light_position[] = { 4.0f, 10.0f, 5.0f, 0.0f };

const GLfloat mat_ambient[]    = { 0.7f, 0.7f, 0.7f, 1.0f };
const GLfloat mat_diffuse[]    = { 0.8f, 0.8f, 0.8f, 1.0f };
const GLfloat mat_specular[]   = { 1.0f, 1.0f, 1.0f, 1.0f };
const GLfloat high_shininess[] = { 100.0f };


/* GLUT callback Handlers */

static void resize(int width, int height)
{
     double Ratio;

   if(width<=height)
            glViewport(0,(GLsizei) (height-width)/2,(GLsizei) width,(GLsizei) width);
    else
          glViewport((GLsizei) (width-height)/2 ,0 ,(GLsizei) height,(GLsizei) height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
	gluPerspective (50.0f,1,0.1f, 100.0f);
 }

static void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(0, 5, cameraZoom, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    glRotatef(globalRotateY, 0.0f, 1.0f, 0.0f); // apply global rotation
    if(WireFrame)
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);		//Draw Our Mesh In Wireframe Mesh
	else
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);		//Toggle WIRE FRAME

    // your code here
    // ===== Sphere =====
    glPushMatrix();
        glTranslatef(-3.5f, 0.0f, -1.0f);              // Place sphere
        glScalef(sphereZoom, sphereZoom, sphereZoom);  // Scale (zoom in/out)
        glRotatef(sphereRotateY, 0.0f, 1.0f, 0.0f);    // Rotate around Y axis
        glColor3f(0.0f, 0.0f, 1.0f);                            // 0 Red, 0 Green, 100% Blue.
        glutSolidSphere(1.3, 30, 30);                  // Draw solid sphere
    glPopMatrix();
    // ===== Cube =====
    glPushMatrix();
        glTranslatef(4.0f, 0.0f, -2.0f);               // Place cube
        glScalef(cubeZoom, cubeZoom, cubeZoom);        // Scale (zoom in/out)
        glRotatef(cubeRotateY, 0.0f, 1.0f, 0.0f);      // Rotate around Y axis
        glColor3f(0.0f, 1.0f, 0.0f);                            // 0 Red, 1 Green, 0 Blue.
        glutSolidCube(2.0);                            // Draw solid cube
    glPopMatrix();

    // ===== Teapot =====
    glPushMatrix();
        glTranslatef(0.0f, 0.0f, -3.0f);               // Place teapot
        glScalef(teapotZoom, teapotZoom, teapotZoom);  // Scale (zoom in/out)
        glRotatef(teapotRotateY, 0.0f, 1.0f, 0.0f);    // Rotate around Y axis
        glColor3f(1.0f, 0.0f, 0.0f);                            // 1 Red, 0 Green, 0 Blue.
        glutSolidTeapot(1.5);                          // Draw solid teapot
    glutSwapBuffers();
}

//keyboard design
static void keyboard(unsigned char key, int x, int y)
{
    // Select which object to control
    if (key == 'c' || key == 'C') {
        controlCube = true;
        controlSphere = false;
        controlTeapot = false;
    }
    else if (key == 's' || key == 'S') {
        controlCube = false;
        controlSphere = true;
        controlTeapot = false;
    }
    else if (key == 't' || key == 'T') {
        controlCube = false;
        controlSphere = false;
        controlTeapot = true;
    }
    else if (key == 'z' || key == 'Z') {
        controlCube = false;
        controlSphere = false;
        controlTeapot = false;
        globalMode = true;
    }
    glutPostRedisplay(); // Redraw after change
}

void specialKeys(int key, int x, int y) {
    //  Rotate Left
    if (key == GLUT_KEY_LEFT) {
        if (controlCube) cubeRotateY += 5.0f;
        else if (controlSphere) sphereRotateY += 5.0f;
        else if (controlTeapot) teapotRotateY += 5.0f;
        else globalRotateY += 5.0f;   // no object selected -> global rotation
    }

    //  Rotate Right
    else if (key == GLUT_KEY_RIGHT) {
        if (controlCube) cubeRotateY -= 5.0f;
        else if (controlSphere) sphereRotateY -= 5.0f;
        else if (controlTeapot) teapotRotateY -= 5.0f;
        else globalRotateY -= 5.0f;   // no object selected -> global rotation
    }

    //  Zoom In
    else if (key == GLUT_KEY_UP) {
        if (controlCube) cubeZoom += 0.5f;
        else if (controlSphere) sphereZoom += 0.5f;
        else if (controlTeapot) teapotZoom += 0.5f;
        else cameraZoom -= 0.5f;      // no object selected -> global zoom
    }

    //  Zoom Out
    else if (key == GLUT_KEY_DOWN) {
        if (controlCube && cubeZoom > 0.5f) cubeZoom -= 0.5f;
        else if (controlSphere && sphereZoom > 0.5f) sphereZoom -= 0.5f;
        else if (controlTeapot && teapotZoom > 0.5f) teapotZoom -= 0.5f;
        else cameraZoom += 0.5f;      // no object selected -> global zoom
    }

    glutPostRedisplay();
}


/*static void key(unsigned char key, int x, int y)
{
    switch (key)
    {
        case 27 :
        case 'q':
            exit(0);
            break;
    }
}
*/
void Specialkeys(int key, int x, int y)
{
    switch(key)
    {
    case GLUT_KEY_UP:
    break;
   }
  glutPostRedisplay();
}

static void idle(void)
{
    glutPostRedisplay();
}

static void init(void)
{
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);

    glEnable(GL_DEPTH_TEST);
    glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glShadeModel(GL_SMOOTH);

    glLightfv(GL_LIGHT0, GL_AMBIENT,  light_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    glMaterialfv(GL_FRONT, GL_AMBIENT,   mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,   mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR,  mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, high_shininess);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);

    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
}


/* Program entry point */

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitWindowSize(800,600);
    glutInitWindowPosition(10,10);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    glutCreateWindow("Project 2");
    init();
    glutReshapeFunc(resize);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard); //keyboard input register
    glutSpecialFunc(specialKeys); // Arrow key register
    glutIdleFunc(idle);
    glutMainLoop();

    return EXIT_SUCCESS;
}
