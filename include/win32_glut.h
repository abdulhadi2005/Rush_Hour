#ifndef WIN32_GLUT_H_
#define WIN32_GLUT_H_

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>

#define GLUT_RGBA           0x0000
#define GLUT_DOUBLE         0x0002

#define GLUT_LEFT_BUTTON    0x0000
#define GLUT_MIDDLE_BUTTON  0x0001
#define GLUT_RIGHT_BUTTON   0x0002
#define GLUT_DOWN           0x0000
#define GLUT_UP             0x0001

#define GLUT_KEY_LEFT       0x0064
#define GLUT_KEY_UP         0x0065
#define GLUT_KEY_RIGHT      0x0066
#define GLUT_KEY_DOWN       0x0067

#define GLUT_BITMAP_8_BY_13        ((void*)1)
#define GLUT_BITMAP_9_BY_15        ((void*)2)
#define GLUT_BITMAP_TIMES_ROMAN_10 ((void*)3)
#define GLUT_BITMAP_TIMES_ROMAN_24 ((void*)4)
#define GLUT_BITMAP_HELVETICA_10   ((void*)5)
#define GLUT_BITMAP_HELVETICA_12   ((void*)6)
#define GLUT_BITMAP_HELVETICA_18   ((void*)7)

void glutInit(int* argc, char** argv);
void glutInitDisplayMode(unsigned int mode);
void glutInitWindowPosition(int x, int y);
void glutInitWindowSize(int width, int height);
int  glutCreateWindow(const char* title);

void glutDisplayFunc(void (*func)(void));
void glutSpecialFunc(void (*func)(int key, int x, int y));
void glutKeyboardFunc(void (*func)(unsigned char key, int x, int y));
void glutTimerFunc(unsigned int millis, void (*func)(int value), int value);
void glutMouseFunc(void (*func)(int button, int state, int x, int y));
void glutPassiveMotionFunc(void (*func)(int x, int y));
void glutMotionFunc(void (*func)(int x, int y));

void glutPostRedisplay(void);
void glutSwapBuffers(void);
void glutMainLoop(void);
void glutBitmapCharacter(void* font, int character);

#endif /* _WIN32 */
#endif /* WIN32_GLUT_H_ */
