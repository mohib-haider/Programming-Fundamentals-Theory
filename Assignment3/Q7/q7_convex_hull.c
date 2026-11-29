/*
 * Q7: Convex hull
 * Programmer: Mohib Haider
 * Date : 28 - 11 - 26
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define DOT   0
#define LINE  1

#define AREA       0
#define PERIMETER  1
#define DISTANCE   2
//0 for dot
typedef struct {
    int type;
    double x;
    double y;
} Dot;
//1 for line
typedef struct {
    int type;
    double x1, y1;
    double x2, y2;
} Line;

double calculateProperty(void *shapePtr, int propertyType){
    int type = *(int *)shapePtr;
    if (type == DOT){
        Dot *dot = (Dot *)shapePtr;
        if (propertyType == DISTANCE){
            return sqrt(dot->x * dot->x + dot->y * dot->y);
        }
        return 0;
    }

    if (type == LINE){
        Line *line = (Line *)shapePtr;
        double dx = line->x2 - line->x1;
        double dy = line->y2 - line->y1;
        if (propertyType == PERIMETER){
            return sqrt(dx * dx + dy * dy);
        }
        if (propertyType == DISTANCE) {//Distance is from origin
            double midX = (line->x1 + line->x2) / 2;
            double midY = (line->y1 + line->y2) / 2;
            return sqrt(midX * midX + midY * midY);
        }
        return 0;
    }

    return -1;
}

/*
 * Cross product of (b - a) and (c - a)
 */
double cross(Dot a, Dot b, Dot c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

/* returns the squared distance between two dots */
double distanceSquared(Dot a, Dot b)
{
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

/* Finds convex hull then returns a new array of ;line structs
 * and puts the number of edges in *hullEdgeCount.
 * Returns NULL (and 0 edges) if there is no polygon (all points on a line).
 */
Line *computeConvexHull(const Dot *points, int n, int *hullEdgeCount){
    *hullEdgeCount = 0;
    int start = 0;
    for (int i = 1; i < n; i++){
        if (points[i].x < points[start].x ||
            (points[i].x == points[start].x && points[i].y < points[start].y)){
            start = i;
        }
    }

    // hull[] stores index of every corner found 
    int *hull = (int *)malloc(n * sizeof(int));
    if (hull == NULL) {
        return NULL;
    }
    int count = 0;

    /*keep walking around until we are back at the start */
    int current = start;
    do{
        hull[count] = current;
        count++;
        int next = (current + 1) % n;
        for (int i = 0; i < n; i++){
            double c = cross(points[current], points[next], points[i]);
            if (c < 0) {
                // point i is on the right
                next = i;
            } else if (c == 0 &&
                       distanceSquared(points[current], points[i]) >
                       distanceSquared(points[current], points[next])) {
                /* same direction: take the one that is further away */
                next = i;
            }
        }
        current = next;

    } while ((points[current].x != points[start].x ||
              points[current].y != points[start].y) && count < n);

    /* fewer than 3 corners means all points are on one line */
    if (count < 3) {
        free(hull);
        return NULL;
    }

    /* Make edges*/
    Line *edges = (Line *)malloc(count * sizeof(Line));
    if (edges == NULL){
        free(hull);
        return NULL;
    }
    for (int i = 0; i < count; i++){
        Dot from = points[hull[i]];
        Dot to = points[hull[(i + 1) % count]];
        edges[i].type = LINE;
        edges[i].x1 = from.x;
        edges[i].y1 = from.y;
        edges[i].x2 = to.x;
        edges[i].y2 = to.y;
    }

    free(hull);
    *hullEdgeCount = count;
    return edges;
}

int main(int argc, char *argv[]){
    char *fileName = "points.txt";
    if (argc >= 2){
        fileName = argv[1];
    }

    FILE *file = fopen(fileName, "r");
    if (file == NULL){
        printf("Error: cannot open file %s\n", fileName);
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);
    if (n < 3){
        printf("Error: N must be at least 3.\n");
        fclose(file);
        return 1;
    }

    //read points
    Dot *points = (Dot *)malloc(n * sizeof(Dot));
    if (points == NULL) {
        printf("Error: not enough memory.\n");
        fclose(file);
        return 1;
    }
    for (int i = 0; i < n; i++) {
        points[i].type = DOT;
        if (fscanf(file, " %lf , %lf", &points[i].x, &points[i].y) != 2) {
            printf("Error: wrong format on data line %d.\n", i + 1);
            free(points);
            fclose(file);
            return 1;
        }
    }
    fclose(file);

    /* find the hull */
    int edgeCount;
    Line *edges = computeConvexHull(points, n, &edgeCount);
    if (edges == NULL) {
        printf("No convex hull polygon (all points are on one line).\n");
        free(points);
        return 0;
    }

    /* print every edge and add up the perimeter */
    printf("Convex hull has %d edges:\n", edgeCount);
    double perimeter = 0;
    for (int i = 0; i < edgeCount; i++) {
        double length = calculateProperty(&edges[i], PERIMETER);
        perimeter = perimeter + length;
        printf("Edge %d: (%.4f, %.4f) -> (%.4f, %.4f)  length = %.4f\n",
               i + 1, edges[i].x1, edges[i].y1, edges[i].x2, edges[i].y2, length);
    }
    printf("Total perimeter = %.4f\n", perimeter);

    /* free the memory */
    free(edges);
    free(points);

    return 0;
}
