/*
 * Q3: Geometry toolkit using void* and structs
 * Programmer: Mohib Haider
 * Date : 28 - 11 - 26
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DOT        0
#define LINE       1
#define TRIANGLE   2
#define SQUARE     3
#define RECTANGLE  4

#define AREA       0
#define PERIMETER  1
#define DISTANCE   2

typedef struct{
    int type;
    float x, y;
} Dot;

typedef struct{
    int type;
    float x1, y1, x2, y2;
} Line;

typedef struct{
    int type;
    float x1, y1, x2, y2, x3, y3;
} Triangle;

typedef struct{
    int type;
    float x, y, side;
} Square;

typedef struct{
    int type;
    float x, y, width, height;
} Rectangle;

//finding distance between two points
float distanceBetween(float x1, float y1, float x2, float y2){
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

float calculateProperty(void *shapePtr, int propertyType){
    int type = *(int *)shapePtr;      
    switch (type) {
    case DOT:{
        Dot *dot = (Dot *)shapePtr;
        if (propertyType == AREA){
            return 0;
        }
        if (propertyType == PERIMETER){
            return 0;
        }
        return distanceBetween(0, 0, dot->x, dot->y);
    }

    case LINE: {
        Line *line = (Line *)shapePtr;
        if (propertyType == AREA){
            return 0;
        }
        if (propertyType == PERIMETER){
            return distanceBetween(line->x1, line->y1, line->x2, line->y2);
        }
        float midX = (line->x1 + line->x2) / 2;
        float midY = (line->y1 + line->y2) / 2;
        return distanceBetween(0, 0, midX, midY);
    }

    case TRIANGLE:{
        Triangle *tri = (Triangle *)shapePtr;
        if (propertyType == AREA){
            float area = tri->x1 * (tri->y2 - tri->y3)
                       + tri->x2 * (tri->y3 - tri->y1)
                       + tri->x3 * (tri->y1 - tri->y2);
            if (area < 0){
                area = -area;
            }
            return area / 2;
        }
        if (propertyType == PERIMETER){
            float side1 = distanceBetween(tri->x1, tri->y1, tri->x2, tri->y2);
            float side2 = distanceBetween(tri->x2, tri->y2, tri->x3, tri->y3);
            float side3 = distanceBetween(tri->x3, tri->y3, tri->x1, tri->y1);
            return side1 + side2 + side3;
        }
        float centerX = (tri->x1 + tri->x2 + tri->x3) / 3;
        float centerY = (tri->y1 + tri->y2 + tri->y3) / 3;
        return distanceBetween(0, 0, centerX, centerY);
    }

    case SQUARE:{
        Square *sq = (Square *)shapePtr;
        if (propertyType == AREA){
            return sq->side * sq->side;
        }
        if (propertyType == PERIMETER){
            return 4 * sq->side;
        }
        return distanceBetween(0, 0, sq->x + sq->side / 2, sq->y + sq->side / 2);
    }

    case RECTANGLE: {
        Rectangle *rect = (Rectangle *)shapePtr;
        if (propertyType == AREA){
            return rect->width * rect->height;
        }
        if (propertyType == PERIMETER){
            return 2 * (rect->width + rect->height);
        }
        return distanceBetween(0, 0, rect->x + rect->width / 2,
                                     rect->y + rect->height / 2);
    }
    }

    return -1;
}

// Giving name of a shape for printing
char *shapeName(int type)
{
    if (type == DOT) return "Dot";
    if (type == LINE) return "Line";
    if (type == TRIANGLE) return "Triangle";
    if (type == SQUARE) return "Square";
    if (type == RECTANGLE) return "Rectangle";
    return "Unknown";
}

int main(int argc, char *argv[]){
	int i;
    float scale = 1;
    if (argc >= 2){
        scale = atof(argv[1]);
    }
    if (scale <= 0){
        printf("Usage: %s [scale bigger than 0]\n", argv[0]);
        return 1;
    }

    Dot *dot = (Dot *)malloc(sizeof(Dot));
    dot->type = DOT;
    dot->x = 3 * scale;
    dot->y = 4 * scale;

    Line *line = (Line *)malloc(sizeof(Line));
    line->type = LINE;
    line->x1 = 0;
    line->y1 = 0;
    line->x2 = 6 * scale;
    line->y2 = 8 * scale;

    Triangle *triangle = (Triangle *)malloc(sizeof(Triangle));
    triangle->type = TRIANGLE;
    triangle->x1 = 0;
    triangle->y1 = 0;
    triangle->x2 = 4 * scale;
    triangle->y2 = 0;
    triangle->x3 = 0;
    triangle->y3 = 3 * scale;

    Square *square = (Square *)malloc(sizeof(Square));
    square->type = SQUARE;
    square->x = 1 * scale;
    square->y = 1 * scale;
    square->side = 5 * scale;

    Rectangle *rect1 = (Rectangle *)malloc(sizeof(Rectangle));
    rect1->type = RECTANGLE;
    rect1->x = 2 * scale;
    rect1->y = 2 * scale;
    rect1->width = 4 * scale;
    rect1->height = 3 * scale;

    Rectangle *rect2 = (Rectangle *)malloc(sizeof(Rectangle));
    rect2->type = RECTANGLE;
    rect2->x = -3 * scale;
    rect2->y = 0;
    rect2->width = 6 * scale;
    rect2->height = 2 * scale;

    void *shapes[6];
    shapes[0] = dot;
    shapes[1] = line;
    shapes[2] = triangle;
    shapes[3] = square;
    shapes[4] = rect1;
    shapes[5] = rect2;

    // prints a table
    printf("%-10s %10s %12s %12s\n", "Shape", "Area", "Perimeter", "DistOrigin");
    for (i = 0; i < 6; i++){
        int type = *(int *)shapes[i];
        printf("%-10s %10.3f %12.3f %12.3f\n",
               shapeName(type),
               calculateProperty(shapes[i], AREA),
               calculateProperty(shapes[i], PERIMETER),
               calculateProperty(shapes[i], DISTANCE));
    }

    // free the memory
    for (i = 0; i < 6; i++){
        free(shapes[i]);
    }

    return 0;
}
