// ---------------------------------- library
#include <GL/freeglut.h>
#include <cmath>
#include <iostream>
#include <cstdlib> 

// ---------------------------------- global variabel
const float PI = 3.14159265f;

const float MOVE_SPEED = 0.002f;      
const float TREE_MOVE_SPEED = 0.02f;   
const float WOOD_ROT_SPEED = 0.5f;     
const float MOUSE_SENSITIVITY = 0.006f;

float cameraPosX = 0.0f, cameraPosY = 3.0f, cameraPosZ = 12.0f; 
float cameraYaw = 0.0f, cameraPitch = -15.0f;

int lastMouseX = 0, lastMouseY = 0;
bool mouseActive = false;
bool keys[256] = {false}; 
bool specialKeys[256] = {false}; 
int windowWidth = 1200, windowHeight = 800;


float fireScale = 1.0f;          
int fireState = 0;               
float treePosX = 3.0f, treePosZ = 0.0f; 
float woodRotation = 0.0f;       


const int MAX_SNOW = 200; 
struct SnowFlake {
    float x, y, z;
    float speed;
};
SnowFlake snowParticles[MAX_SNOW];

// Lighting 
bool lightingEnabled = true;
int lightMode = 1;
bool isDirectional = false;
bool isSpotlight = false;
float spotCutoff = 45.0f;
float spotExponent = 2.0f;
float linearAttenuation = 0.0f;
bool isShiny = true;

// ---------------------------------- fungsi pencahayaan
void initLighting() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);

    GLfloat mat_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat mat_shininess[] = {50.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

void updateLightingLogic() {
    if (!lightingEnabled) {
        glDisable(GL_LIGHTING);
        return;
    }
    glEnable(GL_LIGHTING);

    GLfloat val_ambient[] = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat val_diffuse[] = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat val_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat val_black[] = {0.0f, 0.0f, 0.0f, 1.0f};

    if (lightMode == 1) { 
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
    } else if (lightMode == 2) { 
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_black);
    } else if (lightMode == 3) { 
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_black);
    } else if (lightMode == 4) { 
        glLightfv(GL_LIGHT0, GL_AMBIENT, val_black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, val_black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, val_specular);
    }

    GLfloat w_component = isDirectional ? 0.0f : 1.0f;
    GLfloat light_pos[] = {0.0f, 8.0f, 5.0f, w_component}; 
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    if (isSpotlight) {
        GLfloat spotDir[] = {0.0f, -1.0f, -0.5f}; 
        glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spotDir);
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, spotExponent);
    } else {
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 180.0f);
    }

    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, linearAttenuation);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, 0.0f);

    if (isShiny) {
        GLfloat mat_spec[] = {1.0f, 1.0f, 1.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    } else {
        GLfloat mat_spec[] = {0.0f, 0.0f, 0.0f, 1.0f};
        glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    }
}

//  --------------------------------objek------------------------------------------------
// bambang
void drawIgloo() {
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);

    glPushMatrix();
    
    // iglooo
    glColor3f(0.9f, 0.95f, 1.0f); 
    glPushMatrix();
    glScalef(1.6f, 1.6f, 1.6f);   
    glutSolidSphere(1.0, 40, 40); 
    glPopMatrix();

    // terowongan igloo
    glColor3f(0.9f, 0.95f, 1.0f); 
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.8f); 
    gluCylinder(q, 0.6, 0.6, 1.2, 32, 1); 
    glPopMatrix();

    // lubang (pintu)
    glColor3f(0.1f, 0.1f, 0.15f); 
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 2.0f); 
    gluDisk(q, 0.0, 0.6, 32, 1);
    glPopMatrix();

    // cerobong
    glColor3f(1.0f, 1.0f, 1.0f); 
    glPushMatrix();
    glTranslatef(0.6f, 1.2f, -0.5f); 
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f); 
    gluCylinder(q, 0.15, 0.15, 0.6, 20, 1); 
    glPopMatrix();

    gluDeleteQuadric(q);
    glPopMatrix();
}

void drawCylinder(float radius, float height) {
    int slices = 20;
    glBegin(GL_QUAD_STRIP);
    for(int i = 0; i <= slices; i++) {
        float angle = 2 * PI * i / slices;
        float x = radius * cos(angle);
        float z = radius * sin(angle);
        glNormal3f(cos(angle), 0, sin(angle)); 
        glColor3f(0.55f, 0.27f, 0.07f); 
        glVertex3f(x, 0, z);
        glVertex3f(x, height, z);
    }
    glEnd();
}

void drawPyramid(float base, float height) {
    float half = base / 2;
    glBegin(GL_TRIANGLES);
    glColor3f(0.0f, 0.4f, 0.0f); 
    
    glNormal3f(0, 0.5, 0.5); glVertex3f(0, height, 0); glVertex3f(-half, 0, half); glVertex3f(half, 0, half);
    glNormal3f(0.5, 0.5, 0); glVertex3f(0, height, 0); glVertex3f(half, 0, half); glVertex3f(half, 0, -half);
    glNormal3f(0, 0.5, -0.5); glVertex3f(0, height, 0); glVertex3f(half, 0, -half); glVertex3f(-half, 0, -half);
    glNormal3f(-0.5, 0.5, 0); glVertex3f(0, height, 0); glVertex3f(-half, 0, -half); glVertex3f(-half, 0, half);
    glEnd();

    glBegin(GL_QUADS);
    glNormal3f(0, -1, 0);
    glColor3f(0.0f, 0.3f, 0.0f);
    glVertex3f(-half, 0, half);
    glVertex3f(half, 0, half);
    glVertex3f(half, 0, -half);
    glVertex3f(-half, 0, -half);
    glEnd();
}

// ramzy
void drawSnowman() {
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);

    glPushMatrix();
    glColor3f(1.0f, 1.0f, 1.0f);
    
    // Badan
    glPushMatrix(); glTranslatef(0, 0.75f, 0); gluSphere(q, 0.75, 32, 32); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 1.55f, 0); gluSphere(q, 0.55, 32, 32); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 2.25f, 0); gluSphere(q, 0.40, 32, 32); glPopMatrix();
    
    // Mata
    glColor3f(0, 0, 0);
    glPushMatrix(); glTranslatef(-0.13, 2.32, 0.35); gluSphere(q, 0.05, 10, 10); glPopMatrix();
    glPushMatrix(); glTranslatef(0.13, 2.32, 0.35); gluSphere(q, 0.05, 10, 10); glPopMatrix();
    
    // Hidung
    glColor3f(1.0f, 0.5f, 0.0f);
    glPushMatrix();
    glTranslatef(0, 2.25, 0.39);
    glRotatef(0, 0, 0, 1);
    gluCylinder(q, 0.05, 0.0, 0.25, 10, 1);
    glPopMatrix();
    
    glColor3f(0.55f, 0.27f, 0.07f); 

    // Tangan Kanan
    glPushMatrix();
    glTranslatef(0.45f, 1.6f, 0.0f);     
    glRotatef(60.0f, 0.0f, 0.0f, 1.0f);  
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);  
    
    // Lengan utama
    gluCylinder(q, 0.04, 0.02, 0.7, 10, 1); 

    // Ranting kecil (jari)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.4f);      
    glRotatef(-45.0f, 1.0f, 0.0f, 0.0f); 
    gluCylinder(q, 0.02, 0.01, 0.25, 8, 1);
    glPopMatrix();
    
    glPopMatrix();

    // Tangan Kiri 
    glPushMatrix();
    glTranslatef(-0.45f, 1.6f, 0.0f);    
    glRotatef(-60.0f, 0.0f, 0.0f, 1.0f); 
    glRotatef(-90.0f, 0.0f, 1.0f, 0.0f); 
    
    // Lengan utama
    gluCylinder(q, 0.04, 0.02, 0.7, 10, 1);

    // Ranting kecil (jari)
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.4f);      
    glRotatef(45.0f, 1.0f, 0.0f, 0.0f);  
    gluCylinder(q, 0.02, 0.01, 0.25, 8, 1);
    glPopMatrix();
    
    glPopMatrix();
   

    gluDeleteQuadric(q);
    glPopMatrix();
}
// yusuf
void apiUnggun() {
    float radiusKayu = 0.08f; 
    float panjangKayu = 1.2f; 
    
    glColor3f(0.6f, 0.3f, 0.1f); 

    
    glPushMatrix();
    glRotatef(woodRotation, 0.0f, 1.0f, 0.0f); 

    // Kayu 1
    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.0f); 
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f); 
    glTranslatef(0.0f, 0.0f, -panjangKayu / 2.0f); 
    glutSolidCylinder(radiusKayu, panjangKayu, 10, 10);
    glPopMatrix();

    // Kayu 2
    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.0f);
    glRotatef(45.0f, 0.0f, 1.0f, 0.0f); 
    glTranslatef(0.0f, 0.0f, -panjangKayu / 2.0f); 
    glutSolidCylinder(radiusKayu, panjangKayu, 10, 10);
    glPopMatrix();

    // Kayu 3
    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.0f);
    glRotatef(-45.0f, 0.0f, 1.0f, 0.0f); 
    glTranslatef(0.0f, 0.0f, -panjangKayu / 2.0f);
    glutSolidCylinder(radiusKayu, panjangKayu, 10, 10);
    glPopMatrix();

    glPopMatrix(); 
}
// bulan template
void drawLightSource() {
    if (!lightingEnabled) return;
    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(0.0f, 8.0f, 5.0f);
    glColor3f(1.0f, 1.0f, 0.8f);
    glutSolidSphere(0.2, 10, 10);
    glPopMatrix();
    if (lightingEnabled) glEnable(GL_LIGHTING);
}
// template
void drawFloor() {
    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glColor3f(0.8f, 0.8f, 0.85f); 
    glVertex3f(-20.0f, 0.0f, -20.0f);
    glVertex3f(-20.0f, 0.0f, 20.0f);
    glVertex3f(20.0f, 0.0f, 20.0f);
    glVertex3f(20.0f, 0.0f, -20.0f);
    glEnd();
}
// bambang
void drawLargeWireDome() {
    glPushMatrix();
    glColor3f(0.0f, 0.0f, 0.05f);
    glDisable(GL_LIGHTING);

    double clipEq[] = {0.0, 1.0, 0.0, 0.0}; 
    glEnable(GL_CLIP_PLANE0);
    glClipPlane(GL_CLIP_PLANE0, clipEq);

    glScalef(15.0f, 25.0f, 15.0f); 
    glutSolidSphere(1.0, 50, 50);

    glDisable(GL_CLIP_PLANE0);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}
// yusuf
void api() {
    glDisable(GL_LIGHTING); 

   
    glPushMatrix();
    glScalef(fireScale, fireScale, fireScale); 

    glColor3f(1.0f, 0.5f, 0.0f); 
    glutSolidSphere(0.2f, 10, 10); 

    glColor3f(1.0f, 0.0f, 0.0f); 

    float positions[5][3] = {
        {0.0f, 0.1f, 0.0f},   
        {0.12f, 0.05f, 0.0f}, 
        {-0.12f, 0.05f, 0.0f},
        {0.0f, 0.05f, 0.12f}, 
        {0.0f, 0.05f, -0.12f} 
    };

    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(positions[i][0], positions[i][1], positions[i][2]);
        
        if (i > 0) { 
            float angle = (i % 2 == 0) ? -15.0f : 15.0f;
            glRotatef(angle, (i < 3 ? 0 : 1), 0, (i < 3 ? 1 : 0));
        }

        glScalef(0.15f, 0.4f, 0.15f);

        float half = 0.5f;
        glBegin(GL_TRIANGLES);
            glVertex3f(0, 1, 0); glVertex3f(-half, 0, half); glVertex3f(half, 0, half);
            glVertex3f(0, 1, 0); glVertex3f(half, 0, half); glVertex3f(half, 0, -half);
            glVertex3f(0, 1, 0); glVertex3f(half, 0, -half); glVertex3f(-half, 0, -half);
            glVertex3f(0, 1, 0); glVertex3f(-half, 0, -half); glVertex3f(-half, 0, half);
        glEnd();

        glBegin(GL_QUADS);
            glVertex3f(-half, 0, half);
            glVertex3f(half, 0, half);
            glVertex3f(half, 0, -half);
            glVertex3f(-half, 0, -half);
        glEnd();
        glPopMatrix();
    }
    
    glPopMatrix(); 
    if (lightingEnabled) glEnable(GL_LIGHTING);
}


void initSnow() {
    
    for(int i = 0; i < MAX_SNOW; i++) {
        
        snowParticles[i].x = ((rand() % 300) / 10.0f) - 15.0f; 
        snowParticles[i].z = ((rand() % 300) / 10.0f) - 15.0f;
        
        snowParticles[i].y = (rand() % 200) / 10.0f + 10.0f; 
       
        snowParticles[i].speed = (rand() % 50 + 20) / 1000.0f; 
    }
}

void updateSnow() {
    for(int i = 0; i < MAX_SNOW; i++) {
        snowParticles[i].y -= snowParticles[i].speed;
        
        
        if (snowParticles[i].y < 0.0f) {
            snowParticles[i].y = 25.0f; 
            snowParticles[i].x = ((rand() % 300) / 10.0f) - 15.0f;
            snowParticles[i].z = ((rand() % 300) / 10.0f) - 15.0f;
        }
    }
}

void drawSnow() {
    glDisable(GL_LIGHTING); 
    glColor3f(1.0f, 1.0f, 1.0f); 
    
    for(int i = 0; i < MAX_SNOW; i++) {
        glPushMatrix();
        glTranslatef(snowParticles[i].x, snowParticles[i].y, snowParticles[i].z);
        glutSolidSphere(0.05, 8, 8); 
        glPopMatrix();
    }
    
    if (lightingEnabled) glEnable(GL_LIGHTING);
}

// ---------------------------------- logika update
void updateInteractions() {
   
    if (specialKeys[GLUT_KEY_UP])    treePosZ -= TREE_MOVE_SPEED;
    if (specialKeys[GLUT_KEY_DOWN])  treePosZ += TREE_MOVE_SPEED;
    if (specialKeys[GLUT_KEY_LEFT])  treePosX -= TREE_MOVE_SPEED;
    if (specialKeys[GLUT_KEY_RIGHT]) treePosX += TREE_MOVE_SPEED;

    //rotasi
    if (keys['n']) woodRotation += WOOD_ROT_SPEED;
    if (keys['N']) woodRotation -= WOOD_ROT_SPEED;
}

void updateCamera() {
    float yawRad = cameraYaw * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;
    
    float forwardX = sin(yawRad) * cos(pitchRad);
    float forwardY = -sin(pitchRad);
    float forwardZ = -cos(yawRad) * cos(pitchRad);
    float rightX = sin(yawRad + PI/2);
    float rightZ = -cos(yawRad + PI/2);

    float nextX = cameraPosX;
    float nextY = cameraPosY;
    float nextZ = cameraPosZ;

    
    if (keys['w'] || keys['W']) { nextX += forwardX * MOVE_SPEED; nextY += forwardY * MOVE_SPEED; nextZ += forwardZ * MOVE_SPEED; }
    if (keys['s'] || keys['S']) { nextX -= forwardX * MOVE_SPEED; nextY -= forwardY * MOVE_SPEED; nextZ -= forwardZ * MOVE_SPEED; }
    if (keys['a'] || keys['A']) { nextX -= rightX * MOVE_SPEED; nextZ -= rightZ * MOVE_SPEED; }
    if (keys['d'] || keys['D']) { nextX += rightX * MOVE_SPEED; nextZ += rightZ * MOVE_SPEED; }
    if (keys[' ']) nextY += MOVE_SPEED;
    if (specialKeys[GLUT_KEY_PAGE_DOWN] || specialKeys[GLUT_KEY_END]) nextY -= MOVE_SPEED;

    float radiusX = 15.0f - 0.5f; 
    float radiusY = 25.0f - 0.5f;
    float radiusZ = 15.0f - 0.5f;

    if (nextY < 0.2f) nextY = 0.2f;

    double equation = (pow(nextX, 2) / pow(radiusX, 2)) + 
                      (pow(nextY, 2) / pow(radiusY, 2)) + 
                      (pow(nextZ, 2) / pow(radiusZ, 2));

//logika kamera lock
    if (equation > 1.0) {
        float scaleBack = 1.0f / sqrt(equation);
        nextX *= scaleBack;
        nextY *= scaleBack;
        nextZ *= scaleBack;
    }

    cameraPosX = nextX;
    cameraPosY = nextY;
    cameraPosZ = nextZ;
}

// ---------------------------------- display
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)windowWidth / windowHeight, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float yawRad = cameraYaw * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;
    float lookX = cameraPosX + sin(yawRad) * cos(pitchRad);
    float lookY = cameraPosY - sin(pitchRad);
    float lookZ = cameraPosZ - cos(yawRad) * cos(pitchRad);

    gluLookAt(cameraPosX, cameraPosY, cameraPosZ, lookX, lookY, lookZ, 0.0f, 1.0f, 0.0f);

    updateLightingLogic();

    drawLargeWireDome();
    drawFloor(); 
    drawIgloo(); 

    
    drawSnow();

    glPushMatrix();
    glTranslatef(-3.0f, 0.0f, 0.0f);
    drawSnowman(); 
    glPopMatrix();

    // Gambar Pohon (ilham)
    glPushMatrix();
    glTranslatef(treePosX, 0.0f, treePosZ); 
        drawCylinder(0.3f, 1.5f);
        glPushMatrix();
        glTranslatef(0.0f, 1.2f, 0.0f);
        drawPyramid(1.8f, 1.5f);
        glPopMatrix();
        glPushMatrix();
        glTranslatef(0.0f, 2.0f, 0.0f);
        drawPyramid(1.4f, 1.5f);
        glPopMatrix();
    glPopMatrix();

    // Gambar Api Unggun (yusuf)
    glPushMatrix();
    glTranslatef(3.0f, 0.0f, 2.0f);
    apiUnggun(); 
    glPopMatrix();

    glPushMatrix();
    glTranslatef(3.0f, 0.25f, 2.0f); 
    api(); 
    glPopMatrix();

    drawLightSource();

    glutSwapBuffers();
}

// ---------------------------------- keyboard & main
void keyboard(unsigned char key, int x, int y) {
    keys[key] = true;
    if (key == 27) exit(0);
    if (key == 'l' || key == 'L') lightingEnabled = !lightingEnabled;
    
    
    if (key == 'k' || key == 'K') {
        fireState++;
        if (fireState > 2) fireState = 0; 

        
        if (fireState == 0) {
            fireScale = 1.0f; 
            std::cout << "Api: Normal" << std::endl;
        } else if (fireState == 1) {
            fireScale = 1.8f; 
            std::cout << "Api: Sedang" << std::endl;
        } else if (fireState == 2) {
            fireScale = 3.0f; 
            std::cout << "Api: Besar" << std::endl;
        }
    }

    if (key == '1') lightMode = 1;
    if (key == '2') lightMode = 2;
    if (key == '3') lightMode = 3;
    if (key == '4') lightMode = 4;
}

void keyboardUp(unsigned char key, int x, int y) { keys[key] = false; }

void specialKey(int key, int x, int y) { 
    if (key < 256) specialKeys[key] = true; 
}
void specialKeyUp(int key, int x, int y) { 
    if (key < 256) specialKeys[key] = false; 
}

void mouseMotion(int x, int y) {
    int centerX = windowWidth / 2;
    int centerY = windowHeight / 2;
    if (x == centerX && y == centerY) return;
    
    if (abs(x - centerX) > 100 || abs(y - centerY) > 100) {
        glutWarpPointer(centerX, centerY);
        return;
    }

    float deltaX = (x - centerX) * MOUSE_SENSITIVITY * 30.0f;
    float deltaY = (y - centerY) * MOUSE_SENSITIVITY * 30.0f;
    cameraYaw += deltaX;
    cameraPitch += deltaY;
    if (cameraPitch > 89.0f) cameraPitch = 89.0f;
    if (cameraPitch < -89.0f) cameraPitch = -89.0f;
    glutWarpPointer(centerX, centerY);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        mouseActive = true;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(windowWidth/2, windowHeight/2);
    }
}

void idle() { 
    updateInteractions(); 
    updateCamera(); 
    updateSnow(); 
    glutPostRedisplay(); 
}

void reshape(int w, int h) { windowWidth = w; windowHeight = h; glViewport(0, 0, w, h); }

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("KELOMPOK 3");

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f); 
    initLighting();

   
    initSnow(); 

    glutSetCursor(GLUT_CURSOR_NONE); 
    glutWarpPointer(windowWidth / 2, windowHeight / 2);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKey);
    glutSpecialUpFunc(specialKeyUp);
    glutPassiveMotionFunc(mouseMotion);
    glutMotionFunc(mouseMotion);
    glutMouseFunc(mouse);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}