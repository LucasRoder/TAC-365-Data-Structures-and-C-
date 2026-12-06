//
// Created by Barrett Koster on 11/13/26.
//

#include "Nummy.h"
#include <GLUT/glut.h>
#include <string>
using std::string;

// draws a string of letters, smaller
void Nummy::drs( string s )
{
    float down = 0.03;
    for ( unsigned i=0; i<s.length(); i++ )
    {
        glPushMatrix();
        glTranslatef( i*down, 0, 0 );
        glScalef(down, down, down); 
        dr( s[i] );               // Your rendering function
        glPopMatrix();
    }
}

void Nummy::drsxy( std::string s, float x, float y )
{
    glPushMatrix();
    glTranslatef( x, y, 0 );
    drs(s);
    glPopMatrix();
}


void drA()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.4, -0.7, 0 );
    glVertex3f(  0.0,  0.7, 0 );
    glVertex3f(  0.4, -0.7, 0 );
    glEnd(); 
    glBegin( GL_LINES );
    glVertex3f( -0.3, -0.2, 0.0);
    glVertex3f( 0.3,  -0.2, 0.0);
    glEnd();
    glFlush();
}

void drB()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3,  0.4, 0 );
    glVertex3f( -0.3,  0.1, 0 );
    glVertex3f(  0.3, -0.3, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void drC()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void drD()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3,  0.0, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glEnd(); 
    glFlush();
}
void drE()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glBegin(GL_LINES);
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.3,  0.0, 0 );
    glEnd();
    glFlush();
}
void drF()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glEnd(); 
    glBegin(GL_LINES);
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.3,  0.0, 0 );
    glEnd();
    glFlush();
}
void drG()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glVertex3f(  0.3, -0.3, 0 );
    glVertex3f(  0.2, -0.3, 0 );
    glEnd(); 
    glFlush();
}
void drH()
{   glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINES );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.3,  0.0, 0 );
    glEnd(); 
    glFlush();
}
void drI()
{   glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINES );
    glVertex3f(  0.0,  0.7, 0 );
    glVertex3f(  0.0, -0.7, 0 );
    glVertex3f( -0.1,  0.7, 0 );
    glVertex3f(  0.1,  0.7, 0 );
    glVertex3f( -0.1, -0.7, 0 );
    glVertex3f(  0.1, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void drJ()
{glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f(  0.0, -0.7, 0 );
    glVertex3f( -0.3, -0.2, 0 );
    glEnd(); 
    glFlush();
}
void drK()
{ glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glBegin(GL_LINES);
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glEnd();
    glFlush();
}
void drL()
{ glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void drM()
{glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.0,  0.2, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void drN()
{glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );

    glVertex3f(  0.3,  -0.7, 0 );
    glVertex3f(  0.3, 0.7, 0 );
    glEnd(); 
    glFlush();
}
void drO()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.0, -0.7, 0 );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.0,  0.7, 0 );
    glVertex3f(  0.3, 0.0, 0 );
    glVertex3f(  0.0, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void drP()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3,  0.3, 0 );
    glVertex3f( -0.3, -0.1, 0 );
    glEnd(); 
    glFlush();
}
void drQ()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.0, -0.7, 0 );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.0,  0.7, 0 );
    glVertex3f(  0.3, 0.0, 0 );
    glVertex3f(  0.0, -0.7, 0 );
    glEnd(); 
    glBegin(GL_LINES);
    glVertex3f( 0.0, -0.2, 0 );
    glVertex3f( 0.3, -0.7, 0 );
    glEnd();
    glFlush();
}
void drR()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3,  0.3, 0 );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void drS()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.2, 0 );
    glVertex3f(  0.3, -0.2, 0 );
    glVertex3f( -0.3, -0.7, 0 );

    glEnd(); 
    glFlush();
}
void drT()
{ glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINES );
    glVertex3f(  0.0,  0.7, 0 );
    glVertex3f(  0.0, -0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glEnd(); 
    glFlush();
}
void drU()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glEnd(); 
    glFlush();
}
void drV()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.0, -0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glEnd(); 
    glFlush();
}
void drW()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.2, -0.7, 0 );
    glVertex3f(  0.0, -0.1, 0 );
    glVertex3f(  0.2, -0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glEnd(); 
    glFlush();
}
void drX()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINES );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glEnd(); 
    glFlush();
}
void drY()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.0,  0.2, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glEnd(); 
    glBegin(GL_LINES);
    glVertex3f( 0.0,  0.2, 0 );
    glVertex3f( 0.0, -0.7, 0 );
    glEnd();
    glFlush();
}
void drZ()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glFlush();
}
void dr_()
{    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3, -0.7, 0 );
    glVertex3f(  0.3, -0.7, 0 );
    glEnd(); 
    glFlush();
}


// draws one letter, size +/- 0.7 , +/- 0.4
void Nummy::dr(char x )
{
    switch (x)
    {
        case '0': dr0(); break;
        case '1': dr1(); break;
        case '2': dr2(); break;
        case '3': dr3(); break;
        case '4': dr4(); break;
        case '5': dr5(); break;
        case '6': dr6(); break;
        case '7': dr7(); break;
        case '8': dr8(); break;
        case '9': dr9(); break;
        case 'A': drA(); break;
        case 'B': drB(); break;
        case 'C': drC(); break;
        case 'D': drD(); break;
        case 'E': drE(); break;
        case 'F': drF(); break;
        case 'G': drG(); break;
        case 'H': drH(); break;
        case 'I': drI(); break;
        case 'J': drJ(); break;
        case 'K': drK(); break;
        case 'L': drL(); break;
        case 'M': drM(); break;
        case 'N': drN(); break;
        case 'O': drO(); break;
        case 'P': drP(); break;
        case 'Q': drQ(); break;
        case 'R': drR(); break;
        case 'S': drS(); break;
        case 'T': drT(); break;
        case 'U': drU(); break;
        case 'V': drV(); break;
        case 'W': drW(); break;
        case 'X': drX(); break;
        case 'Y': drY(); break;
        case 'Z': drZ(); break;
        case '_': dr_(); break;
        
    }
}

void Nummy::dr0()
{
    glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.2,  0.7, 0 );
    glVertex3f(  0.2,  0.7, 0 );
    glVertex3f(  0.4,  0.0, 0 );
    glVertex3f(  0.2, -0.7, 0 );
    glVertex3f( -0.2, -0.7, 0 );
    glVertex3f( -0.4,  0.0, 0 );
    glVertex3f( -0.2,  0.7, 0 );
    glEnd(); glFlush();
}

void Nummy::dr1()
{   glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.0,  0.7, 0 );
    glVertex3f(  0.0, -0.7, 0 );
    glEnd(); glFlush();
}

void Nummy::dr2()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.6, 0 );
    glVertex3f( -0.2,  0.7, 0 );
    glVertex3f(  0.2,  0.7, 0 );
    glVertex3f(  0.3,  0.6, 0 );
    glVertex3f(  0.3,  0.3, 0 );
    glVertex3f( -0.4, -0.7, 0 );
    glVertex3f(  0.4, -0.7, 0 );
    glEnd(); glFlush();
}

void Nummy::dr3()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.6, 0 );
    glVertex3f( -0.2,  0.7, 0 );
    glVertex3f(  0.2,  0.7, 0 );
    glVertex3f(  0.3,  0.6, 0 );
    glVertex3f(  0.3,  0.3, 0 );
    glVertex3f(  0.0,  0.0, 0 );
    glVertex3f(  0.3, -0.3, 0 );
    glVertex3f(  0.3, -0.6, 0 );
    glVertex3f(  0.2, -0.7, 0 );
    glVertex3f( -0.2, -0.7, 0 );
    glVertex3f(  -0.3, -0.6, 0 );
    glEnd(); glFlush();
}

void Nummy::dr4()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.2, -0.7, 0 );
    glVertex3f(  0.2,  0.7, 0 );
    glVertex3f( -0.4, -0.2, 0 );
    glVertex3f(  0.4, -0.2, 0 );
    glEnd(); glFlush();
}

void Nummy::dr5()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f( -0.3,  0.3, 0 );
    glVertex3f(  0.3, -0.3, 0 );
    glVertex3f(  0.3, -0.6, 0 );
    glVertex3f(  0.2, -0.7, 0 );
    glVertex3f( -0.2, -0.7, 0 );
    glVertex3f(  -0.3, -0.6, 0 );
    glEnd(); glFlush();
}

void Nummy::dr6()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.0, 0 );
    glVertex3f(  0.0,  0.0, 0 );
    glVertex3f(  0.3, -0.3, 0 );
    glVertex3f(  0.3, -0.6, 0 );
    glVertex3f(  0.2, -0.7, 0 );
    glVertex3f( -0.2, -0.7, 0 );
    glVertex3f(  -0.3, -0.6, 0 );
    glVertex3f( -0.3,  0.6, 0 );
    glVertex3f( -0.2,  0.7, 0 );
    glVertex3f(  0.2,  0.7, 0 );
    glVertex3f(  0.3,  0.6, 0 );
    glEnd(); glFlush();
}

void Nummy::dr7()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.7, 0 );
    glVertex3f(  0.3,  0.7, 0 );
    glVertex3f( -0.1, -0.7, 0 );
    glEnd(); glFlush();
}

void Nummy::dr8()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f( -0.3,  0.4, 0 );
    glVertex3f( -0.3,  0.6, 0 );
    glVertex3f( -0.2,  0.7, 0 );
    glVertex3f(  0.2,  0.7, 0 );
    glVertex3f(  0.3,  0.6, 0 );
    glVertex3f(  0.3,  0.4, 0 );
    glVertex3f( -0.3, -0.4, 0 );
    glVertex3f( -0.3, -0.6, 0 );
    glVertex3f( -0.2, -0.7, 0 );
    glVertex3f(  0.2, -0.7, 0 );
    glVertex3f(  0.3, -0.6, 0 );
    glVertex3f(  0.3, -0.4, 0 );
    glVertex3f(  -0.3, 0.4, 0 );
    glEnd(); glFlush();
}

void Nummy::dr9()
{        glColor3f( 0.0f, 0.0f, 0.0f );
    glBegin( GL_LINE_STRIP );
    glVertex3f(  0.3,  0.0, 0 );
    glVertex3f(  0.0,  0.0, 0 );
    glVertex3f(  -0.3, 0.3, 0 );
    glVertex3f(  -0.3, 0.6, 0 );
    glVertex3f(  -0.2, 0.7, 0 );
    glVertex3f( 0.2, 0.7, 0 );
    glVertex3f(  0.3, 0.6, 0 );
    glVertex3f( 0.3,  -0.6, 0 );
    glVertex3f( 0.2,  -0.7, 0 );
    glVertex3f(  -0.2,  -0.7, 0 );
    glVertex3f(  -0.3,  -0.6, 0 );
    glEnd(); glFlush();
}