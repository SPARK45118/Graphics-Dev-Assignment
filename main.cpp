
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <algorithm>
#include <cmath>

#include <GL/freeglut.h>

#define STB_IMAGE_IMPLEMENTATION
#include "external/stb_image.h"

using namespace std;

struct Point {
    float x, y;
};

struct Vertex {
    float x, y, z;
};

vector<Point> controlPoints;
vector<Point> splinePoints;
vector<Vertex> leftVertices, rightVertices;

GLuint textureID;

float ribbonWidth = 0.5f;
float minX, maxX, minY, maxY;

// ------------------------------------
// CATMULL-ROM SPLINE
// ------------------------------------

Point catmullRom(Point p0, Point p1, Point p2,
                 Point p3, float t) {

    float t2 = t * t;
    float t3 = t2 * t;

    Point result;

    result.x = 0.5f * (
        2*p1.x +
        (-p0.x+p2.x)*t +
        (2*p0.x-5*p1.x+4*p2.x-p3.x)*t2 +
        (-p0.x+3*p1.x-3*p2.x+p3.x)*t3
    );

    result.y = 0.5f * (
        2*p1.y +
        (-p0.y+p2.y)*t +
        (2*p0.y-5*p1.y+4*p2.y-p3.y)*t2 +
        (-p0.y+3*p1.y-3*p2.y+p3.y)*t3
    );

    return result;
}

// ------------------------------------
// READ CONTROL POINTS
// ------------------------------------

bool loadControlPoints() {

    ifstream file("data/points.txt");

    if (!file.is_open()) {
        cout << "Cannot open data/points.txt\n";
        return false;
    }

    string line;

    while (getline(file, line)) {

        stringstream ss(line);

        Point p;
        char comma;

        if (ss >> p.x >> comma >> p.y && comma == ',') {
            controlPoints.push_back(p);
        }
    }

    file.close();

    return controlPoints.size() >= 2;
}

// ------------------------------------
// GENERATE SPLINE
// ------------------------------------

void generateSpline() {

    const int steps = 20;

    for (int i = 0; i < (int)controlPoints.size()-1; i++) {

        Point p0 = controlPoints[max(0, i-1)];
        Point p1 = controlPoints[i];
        Point p2 = controlPoints[i+1];

        Point p3 = controlPoints[
            min((int)controlPoints.size()-1, i+2)
        ];

        for (int j = 0; j < steps; j++) {

            float t = (float)j / steps;

            splinePoints.push_back(
                catmullRom(p0, p1, p2, p3, t)
            );
        }
    }

    splinePoints.push_back(controlPoints.back());
}

// ------------------------------------
// GENERATE RIBBON GEOMETRY
// ------------------------------------

bool generateRibbon() {

    float halfWidth = ribbonWidth / 2.0f;

    for (int i = 0; i < (int)splinePoints.size(); i++) {

        Point tangent;

        if (i == 0) {

            tangent.x = splinePoints[1].x - splinePoints[0].x;
            tangent.y = splinePoints[1].y - splinePoints[0].y;

        } else if (i == (int)splinePoints.size()-1) {

            tangent.x = splinePoints[i].x - splinePoints[i-1].x;
            tangent.y = splinePoints[i].y - splinePoints[i-1].y;

        } else {

            tangent.x = splinePoints[i+1].x - splinePoints[i-1].x;
            tangent.y = splinePoints[i+1].y - splinePoints[i-1].y;
        }

        float len = sqrt(
            tangent.x*tangent.x + tangent.y*tangent.y
        );

        if (len < 0.00001f) {
            cout << "Invalid tangent detected.\n";
            return false;
        }

        tangent.x /= len;
        tangent.y /= len;

        float nx = -tangent.y;
        float ny = tangent.x;

        Vertex left, right;

        left.x = splinePoints[i].x + nx * halfWidth;
        left.y = splinePoints[i].y + ny * halfWidth;
        left.z = 0.0f;

        right.x = splinePoints[i].x - nx * halfWidth;
        right.y = splinePoints[i].y - ny * halfWidth;
        right.z = 0.0f;

        leftVertices.push_back(left);
        rightVertices.push_back(right);
    }

    return true;
}

// ------------------------------------
// LOAD TEXTURE
// ------------------------------------

bool loadTexture() {

    int width, height, channels;

    stbi_set_flip_vertically_on_load(true);

    unsigned char* image = stbi_load(
        "textures/texture.png",
        &width,
        &height,
        &channels,
        3
    );

    if (!image) {

        cout << "Texture loading failed!\n";
        cout << stbi_failure_reason() << endl;

        return false;
    }

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(
        GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR
    );

    glTexParameteri(
        GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT
    );

    glTexParameteri(
        GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT
    );

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glTexImage2D(
        GL_TEXTURE_2D,
        0,
        GL_RGB,
        width,
        height,
        0,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        image
    );

    stbi_image_free(image);

    cout << "Texture loaded: "
         << width << " x " << height << endl;

    return true;
}

// ------------------------------------
// SAVE RIBBON GEOMETRY
// ------------------------------------

void saveGeometry() {

    ofstream output("ribbon_geometry.txt");

    for (int i = 0; i < (int)leftVertices.size(); i++) {

        output << leftVertices[i].x << ","
               << leftVertices[i].y << ","
               << leftVertices[i].z << " | ";

        output << rightVertices[i].x << ","
               << rightVertices[i].y << ","
               << rightVertices[i].z << endl;
    }

    output.close();
}

// ------------------------------------
// OPENGL DISPLAY
// ------------------------------------

void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    glEnable(GL_TEXTURE_2D);

    glBindTexture(GL_TEXTURE_2D, textureID);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_QUAD_STRIP);

    float distance = 0.0f;

    for (int i = 0; i < (int)leftVertices.size(); i++) {

        if (i > 0) {

            float dx = splinePoints[i].x - splinePoints[i-1].x;
            float dy = splinePoints[i].y - splinePoints[i-1].y;

            distance += sqrt(dx*dx + dy*dy);
        }

        float u = distance / 2.0f;

        glTexCoord2f(u, 0.0f);

        glVertex3f(
            leftVertices[i].x,
            leftVertices[i].y,
            leftVertices[i].z
        );

        glTexCoord2f(u, 1.0f);

        glVertex3f(
            rightVertices[i].x,
            rightVertices[i].y,
            rightVertices[i].z
        );
    }

    glEnd();

    glDisable(GL_TEXTURE_2D);

    glutSwapBuffers();
}

// ------------------------------------
// WINDOW RESHAPE
// ------------------------------------

void reshape(int width, int height) {

    if (height == 0) height = 1;

    glViewport(0, 0, width, height);

    float aspect = (float)width / height;

    float centerX = (minX + maxX) / 2.0f;
    float centerY = (minY + maxY) / 2.0f;

    float halfX = (maxX - minX) / 2.0f + ribbonWidth;
    float halfY = (maxY - minY) / 2.0f + ribbonWidth;

    halfX = max(halfX, 1.0f);
    halfY = max(halfY, 1.0f);

    if (halfX / halfY < aspect) {
        halfX = halfY * aspect;
    } else {
        halfY = halfX / aspect;
    }

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(
        centerX-halfX, centerX+halfX,
        centerY-halfY, centerY+halfY,
        -1.0, 1.0
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ------------------------------------
// MAIN
// ------------------------------------

int main(int argc, char** argv) {

    cout << "Enter ribbon width: ";
    cin >> ribbonWidth;

    if (!cin || ribbonWidth <= 0.0f) {
        cout << "Invalid ribbon width.\n";
        return 1;
    }

    if (!loadControlPoints()) {
        cout << "Could not load control points.\n";
        return 1;
    }

    cout << "Control points loaded: "
         << controlPoints.size() << endl;

    generateSpline();

    cout << "Spline generated: "
         << splinePoints.size() << " points\n";

    if (!generateRibbon()) {
        return 1;
    }

    cout << "Ribbon geometry generated successfully!\n";

    saveGeometry();

    // Calculate viewing boundaries
    minX = maxX = splinePoints[0].x;
    minY = maxY = splinePoints[0].y;

    for (const Point& p : splinePoints) {

        minX = min(minX, p.x);
        maxX = max(maxX, p.x);

        minY = min(minY, p.y);
        maxY = max(maxY, p.y);
    }

    // Initialize OpenGL
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(1000, 700);

    glutCreateWindow("Catmull-Rom Textured Ribbon");

    glClearColor(0.12f, 0.12f, 0.15f, 1.0f);

    if (!loadTexture()) {
        return 1;
    }

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    cout << "\nOpenGL window initialized!\n";
    cout << "Close the graphics window to exit.\n";

    glutMainLoop();

    return 0;
}
