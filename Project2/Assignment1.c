/*
3161 Assignment 1

Jarod Colbourne
B00956617

2025/10/15
*/

#define _USE_MATH_DEFINES

#include <freeglut.h>
#include <math.h>
#include <stdio.h>

GLfloat jVertices[][2] =
{
	{-0.55f,-0.10f},//v0
	{-0.75f,-0.10f},//v1
	{-0.55f,-0.30f },//v2
	{-0.75f,-0.50f },//v3
	{-0.45f,-0.30f }, //v4
	{-0.25f,-0.50f },//v5
	{-0.45f,0.50f }, //v6
	{-0.25f,0.50f } //v7
};

GLfloat cVertices[][2] =
{
	{0.25f,-0.50f},//v0
	{0.75f,-0.50f },//v1
	{0.75f,-0.30f},//v2
	{0.45f,-0.30f },//v3
	{0.45f,0.30f},//v4
	{0.75f,0.30f },//v5
	{0.75f,0.50f},//v6
	{0.25f, 0.50f }//v7
};

GLfloat star1[][2] =
{
	{-0.5f,0.5f}, //v0
	{-0.4f,0.2f}, //v1
	{-0.6f,0.2f}, //v2
	{-0.9f,0.2f}, //v3
	{-0.7f,0}, //v4
	{-0.75f,-0.3f}, //v5
	{-0.5f,-0.2f}, //v6
	{-0.25f,-0.3f,}, //v7
	{-0.3f,0}, //v8
	{-0.1f,0.2f} //v9
};

GLfloat star2[][2] =
{
	{0.5f,0.5f}, //v0
	{0.4f,0.2f}, //v1
	{0.6f,0.2f}, //v2
	{0.9f,0.2f}, //v3
	{0.7f,0}, //v4
	{0.75f,-0.3f}, //v5
	{0.5f,-0.2f}, //v6
	{0.25f,-0.3f,}, //v7
	{0.3f,0}, //v8
	{0.1f,0.2f} //v9
};

GLfloat interp = 0.0f;
GLfloat interpVal = 0.00005f;

int windowWidth = 500;
int windowHeight = 500;

GLfloat buttonX = -0.55f, buttonY = -0.9f, buttonX2 = 0.05f, buttonY2 = -0.9f, buttonW = 0.5f, buttonH = 0.25f;

int toggle1 = 0, toggle2 = 0;

void initializeGL()
{
	// set background color to be black
	glClearColor(0, 0, 0, 1.0);
	glColor3f(1.0, 1.0, 1.0);

	glMatrixMode(GL_PROJECTION);

	glLoadIdentity();
	// set window mode to 2D orthographic and set the coordinate system
	gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
}

/*
Used for all mouse controls within the program.
Which is only left click on 2 buttons
*/
void myMouseButton(GLint button, GLint state, GLint x, GLint y)
{
	//If the left mouse button is click, handled both by the state of the button interacted with only left click and the state it wanting being pressed down for it to react/do anything
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		GLint windowHeight = glutGet(GLUT_WINDOW_HEIGHT);
		//Does calculation to take the current x and y of the mouse on the full monitor screen and checks where they are specifically in the scheme of the windows camera
		GLfloat mouseX = (float)x / glutGet(GLUT_WINDOW_WIDTH) * 2.0f - 1.0f;
		GLfloat mouseY = 1.0f - (float)y / windowHeight * 2.0f;
	
		if (mouseX >= buttonX && mouseX <= buttonX + buttonW && mouseY >= buttonY && mouseY <= buttonY + buttonH)
		{
			toggle1 = 1;// Toggle the boolean
			glutPostRedisplay(); // Redraw with new color
		}
		
		if (mouseX >= buttonX2 && mouseX <= buttonX2 + buttonW && mouseY >= buttonY2 && mouseY <= buttonY2 + buttonH)
		{
			toggle2 = 1;// Toggle the boolean
			glutPostRedisplay(); // Redraw with new color
		}
	}
}

/*
	Given global coordinates for each star vertex this is used to linearly interpolate between either a Star shape or a J shape
*/
void drawJStar()
{
	//first triangle
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * jVertices[0][0] + interp * star1[2][0],
		(1 - interp) * jVertices[0][1] + interp * star1[2][1]);
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * jVertices[1][0] + interp * star1[3][0],
		(1 - interp) * jVertices[1][1] + interp * star1[3][1]);
	glVertex2f((1 - interp) * jVertices[2][0] + interp * star1[4][0],
		(1 - interp) * jVertices[2][1] + interp * star1[4][1]);

	//second triangle
	glVertex2f((1 - interp) * jVertices[1][0] + interp * star1[4][0],
		(1 - interp) * jVertices[1][1] + interp * star1[4][1]);
	glVertex2f((1 - interp) * jVertices[2][0] + interp * star1[6][0],
		(1 - interp) * jVertices[2][1] + interp * star1[6][1]);
	glVertex2f((1 - interp) * jVertices[3][0] + interp * star1[5][0],
		(1 - interp) * jVertices[3][1] + interp * star1[5][1]);

	//third triangle
	glVertex2f((1 - interp) * jVertices[2][0] + interp * star1[2][0],
		(1 - interp) * jVertices[2][1] + interp * star1[2][1]);
	glVertex2f((1 - interp) * jVertices[3][0] + interp * star1[6][0],
		(1 - interp) * jVertices[3][1] + interp * star1[6][1]);
	glVertex2f((1 - interp) * jVertices[4][0] + interp * star1[1][0],
		(1 - interp) * jVertices[4][1] + interp * star1[1][1]);

	//Fourth triangle
	glVertex2f((1 - interp) * jVertices[3][0] + interp * star1[7][0],
		(1 - interp) * jVertices[3][1] + interp * star1[7][1]);
	glVertex2f((1 - interp) * jVertices[4][0] + interp * star1[6][0],
		(1 - interp) * jVertices[4][1] + interp * star1[6][1]);
	glVertex2f((1 - interp) * jVertices[5][0] + interp * star1[8][0],
		(1 - interp) * jVertices[5][1] + interp * star1[8][1]);

	//Fifth triangle
	glVertex2f((1 - interp) * jVertices[5][0] + interp * star1[8][0],
		(1 - interp) * jVertices[5][1] + interp * star1[8][1]);
	glVertex2f((1 - interp) * jVertices[4][0] + interp * star1[9][0],
		(1 - interp) * jVertices[4][1] + interp * star1[9][1]);
	glVertex2f((1 - interp) * jVertices[6][0] + interp * star1[1][0],
		(1 - interp) * jVertices[6][1] + interp * star1[1][1]);

	//Sixth triangle
	glVertex2f((1 - interp) * jVertices[5][0] + interp * star1[1][0],
		(1 - interp) * jVertices[5][1] + interp * star1[1][1]);
	glVertex2f((1 - interp) * jVertices[6][0] + interp * star1[2][0],
		(1 - interp) * jVertices[6][1] + interp * star1[2][1]);
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * jVertices[7][0] + interp * star1[0][0],
		(1 - interp) * jVertices[7][1] + interp * star1[0][1]);

	//Seventh triangle
	glVertex2f((1 - interp) * jVertices[2][0] + interp * star1[2][0],
		(1 - interp) * jVertices[2][1] + interp * star1[2][1]);
	glVertex2f((1 - interp) * jVertices[3][0] + interp * star1[4][0],
		(1 - interp) * jVertices[3][1] + interp * star1[4][1]);
	glVertex2f((1 - interp) * jVertices[4][0] + interp * star1[6][0],
		(1 - interp) * jVertices[4][1] + interp * star1[6][1]);

	//Eighth triangle
	glVertex2f((1 - interp) * jVertices[3][0] + interp * star1[6][0],
		(1 - interp) * jVertices[3][1] + interp * star1[6][1]);
	glVertex2f((1 - interp) * jVertices[4][0] + interp * star1[8][0],
		(1 - interp) * jVertices[4][1] + interp * star1[8][1]);
	glVertex2f((1 - interp) * jVertices[5][0] + interp * star1[1][0],
		(1 - interp) * jVertices[5][1] + interp * star1[1][1]);
}

/*
	Given global coordinates for each star vertex this is used to linearly interpolate between either a Star shape or a C shape
*/
void drawCStar()
{
	//first triangle
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * cVertices[0][0] + interp * star2[5][0],
		(1 - interp) * cVertices[0][1] + interp * star2[5][1]);
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[1][0] + interp * star2[6][0],
		(1 - interp) * cVertices[1][1] + interp * star2[6][1]);
	glVertex2f((1 - interp) * cVertices[3][0] + interp * star2[4][0],
		(1 - interp) * cVertices[3][1] + interp * star2[4][1]);

	//second triangle
	glVertex2f((1 - interp) * cVertices[1][0] + interp * star2[7][0],
		(1 - interp) * cVertices[1][1] + interp * star2[7][1]);
	glColor3f(0.0, 1.0, 0.0);
	glVertex2f((1 - interp) * cVertices[2][0] + interp * star2[8][0],
		(1 - interp) * cVertices[2][1] + interp * star2[8][1]);
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[3][0] + interp * star2[6][0],
		(1 - interp) * cVertices[3][1] + interp * star2[6][1]);

	//third triangle
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * cVertices[0][0] + interp * star2[3][0],
		(1 - interp) * cVertices[0][1] + interp * star2[3][1]);
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[3][0] + interp * star2[4][0],
		(1 - interp) * cVertices[3][1] + interp * star2[4][1]);
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * cVertices[7][0] + interp * star2[2][0],
		(1 - interp) * cVertices[7][1] + interp * star2[2][1]);

	//Fourth triangle
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[3][0] + interp * star2[6][0],
		(1 - interp) * cVertices[3][1] + interp * star2[6][1]);
	glVertex2f((1 - interp) * cVertices[4][0] + interp * star2[1][0],
		(1 - interp) * cVertices[4][1] + interp * star2[1][1]);
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * cVertices[7][0] + interp * star2[2][0],
		(1 - interp) * cVertices[7][1] + interp * star2[2][1]);

	//Fifth triangle
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[4][0] + interp * star2[2][0],
		(1 - interp) * cVertices[4][1] + interp * star2[2][1]);
	glVertex2f((1 - interp) * cVertices[6][0] + interp * star2[1][0],
		(1 - interp) * cVertices[6][1] + interp * star2[1][1]);
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * cVertices[7][0] + interp * star2[0][0],
		(1 - interp) * cVertices[7][1] + interp * star2[0][1]);

	//Sixth triangle
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[4][0] + interp * star2[1][0],
		(1 - interp) * cVertices[4][1] + interp * star2[1][1]);
	glColor3f(0.0, 1.0, 0.0);
	glVertex2f((1 - interp) * cVertices[5][0] + interp * star2[8][0],
		(1 - interp) * cVertices[5][1] + interp * star2[8][1]);
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[6][0] + interp * star2[9][0],
		(1 - interp) * cVertices[6][1] + interp * star2[9][1]);

	//Seventh triangle
	glVertex2f((1 - interp) * cVertices[3][0] + interp * star2[6][0],
		(1 - interp) * cVertices[3][1] + interp * star2[6][1]);
	glVertex2f((1 - interp) * cVertices[4][0] + interp * star2[2][0],
		(1 - interp) * cVertices[4][1] + interp * star2[2][1]);
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * cVertices[7][0] + interp * star2[4][0],
		(1 - interp) * cVertices[7][1] + interp * star2[4][1]);

	//Eighth triangle
	glColor3f(1.0, 1.0, 1.0);
	glVertex2f((1 - interp) * cVertices[3][0] + interp * star2[8][0],
		(1 - interp) * cVertices[3][1] + interp * star2[8][1]);
	glVertex2f((1 - interp) * cVertices[4][0] + interp * star2[6][0],
		(1 - interp) * cVertices[4][1] + interp * star2[6][1]);
	glColor3f(1.0, 0.0, 1.0);
	glVertex2f((1 - interp) * cVertices[7][0] + interp * star2[1][0],
		(1 - interp) * cVertices[7][1] + interp * star2[1][1]);
}

/*
This is used to display a button graphic on screen for the user to click, (Only handles the graphical parts)
*/
void drawButton()
{
	if (toggle1) glColor3f(0.5, 0, 0.5);
	else glColor3f(1, 0, 1);
	glBegin(GL_QUADS);
		glVertex2f(buttonX, buttonY);
		glVertex2f(buttonX + buttonW, buttonY);
		glVertex2f(buttonX + buttonW, buttonY + buttonH);
		glVertex2f(buttonX, buttonY + buttonH);
	glEnd();
	
	glLineWidth(5.0f);
	glBegin(GL_LINES);
		glColor3f(0.5, 0, 0.5);
		glVertex2f(buttonX, buttonY);
		glVertex2f(buttonX + buttonW, buttonY);
	glEnd();
	
	glColor3f(1, 1, 1);
	glRasterPos2f(buttonX + (buttonW/3), buttonY + (buttonH/2));
	glutBitmapString(GLUT_BITMAP_9_BY_15, "Morph");

	glLineWidth(1.0f);
	if (toggle2) glColor3f(0.5, 0, 0.5);
	else glColor3f(1, 0, 1);
	glBegin(GL_QUADS);
		glVertex2f(buttonX2, buttonY2);
		glVertex2f(buttonX2 + buttonW, buttonY2);
		glVertex2f(buttonX2 + buttonW, buttonY2 + buttonH);
		glVertex2f(buttonX2, buttonY2 + buttonH);
	glEnd();

	glLineWidth(5.0f);
	glBegin(GL_LINES);
		glColor3f(0.5, 0, 0.5);
		glVertex2f(buttonX2, buttonY2);
		glVertex2f(buttonX2 + buttonW, buttonY2);
	glEnd();

	glColor3f(1, 1, 1);
	glRasterPos2f(buttonX2 + (buttonW/3), buttonY2 + (buttonH/2));
	glutBitmapString(GLUT_BITMAP_9_BY_15, "Reset");

	glLineWidth(1.0f);
}

void myIdle()
{
	if (toggle1)
	{
		interp += interpVal;
		
		if (interp >= 1.0 && interpVal > 0)
		{
			interpVal = -interpVal;
		}
		else if (interp <= 0 && interpVal < 0)
		{
			interpVal = -interpVal;
		}
	}
	
	if (toggle2)
	{
		interp = 0.0f;
		toggle2 = 0;
		toggle1 = 0;
	}
	
	if (interp >= 1.0f || interp <= 0)
	{
		toggle1 = 0;
	}

	glutPostRedisplay();
}

void myDisplay()
{
	glClear(GL_COLOR_BUFFER_BIT);
	
	glBegin(GL_TRIANGLES);
		drawJStar();

		drawCStar();
	glEnd();

	drawButton();

	glutSwapBuffers();
}

void main(int argc, char** argv)
{
	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);

	glutInitWindowSize(windowWidth, windowHeight);
	glutInitWindowPosition(100, 0);
	glutCreateWindow("Assignment 1");

	glutDisplayFunc(myDisplay);

	glutIdleFunc(myIdle);

	glutMouseFunc(myMouseButton);

	initializeGL();

	glutMainLoop();
}