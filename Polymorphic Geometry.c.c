
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define AREA 1
#define PERIMETER 2
#define DISTANCE 3

struct Dot { int type; float x, y; };
struct Line { int type; float x1, y1, x2, y2; };
struct Triangle { int type; float x1, y1, x2, y2, x3, y3; };
struct Square { int type; float x, y, side; };
struct Rectangle { int type; float x, y, width, height; };

float calculateProperty(void *shapePtr, int propertyType)
{
    switch (*(int *)shapePtr)
    {
        case 0:
        {
            struct Dot *d = shapePtr;
            if (propertyType == DISTANCE)
                return sqrt(d->x * d->x + d->y * d->y);
            break;
        }

        case 1:
        {
            struct Line *l = shapePtr;
            if (propertyType == PERIMETER)
                return sqrt(pow(l->x2 - l->x1, 2) +
                            pow(l->y2 - l->y1, 2));
            break;
        }

        case 2:
        {
            struct Triangle *t = shapePtr;
            float a = sqrt(pow(t->x2-t->x1, 2) + pow(t->y2-t->y1, 2));
            float b = sqrt(pow(t->x3-t->x2, 2) + pow(t->y3-t->y2, 2));
            float c = sqrt(pow(t->x1-t->x3, 2) + pow(t->y1-t->y3, 2));
            float s = (a + b + c) / 2;

            if (propertyType == AREA)
                return sqrt(s * (s-a) * (s-b) * (s-c));
            if (propertyType == PERIMETER)
                return a + b + c;
            break;
        }

        case 3:
        {
            struct Square *s = shapePtr;
            if (propertyType == AREA)
                return s->side * s->side;
            if (propertyType == PERIMETER)
                return 4 * s->side;
            break;
        }

        case 4:
        {
            struct Rectangle *r = shapePtr;
            if (propertyType == AREA)
                return r->width * r->height;
            if (propertyType == PERIMETER)
                return 2 * (r->width + r->height);
            break;
        }
    }

    return -1;
}

int main()
{
    struct Dot *d = malloc(sizeof(struct Dot));
    struct Line *l = malloc(sizeof(struct Line));
    struct Triangle *t = malloc(sizeof(struct Triangle));
    struct Square *s = malloc(sizeof(struct Square));
    struct Rectangle *r = malloc(sizeof(struct Rectangle));

    if (!d || !l || !t || !s || !r)
    {
        printf("Memory allocation failed!\n");
        free(d); free(l); free(t); free(s); free(r);
        return 1;
    }

    *d = (struct Dot){0, 3, 4};
    *l = (struct Line){1, 0, 0, 3, 4};
    *t = (struct Triangle){2, 0, 0, 4, 0, 0, 3};
    *s = (struct Square){3, 0, 0, 5};
    *r = (struct Rectangle){4, 0, 0, 6, 4};

    void *shapes[] = {d, l, t, s, r};

    printf("Dot Distance: %.2f\n", calculateProperty(shapes[0], DISTANCE));
    printf("Line Length: %.2f\n", calculateProperty(shapes[1], PERIMETER));
    printf("Triangle Area: %.2f\n", calculateProperty(shapes[2], AREA));
    printf("Triangle Perimeter: %.2f\n", calculateProperty(shapes[2], PERIMETER));
    printf("Square Area: %.2f\n", calculateProperty(shapes[3], AREA));
    printf("Square Perimeter: %.2f\n", calculateProperty(shapes[3], PERIMETER));
    printf("Rectangle Area: %.2f\n", calculateProperty(shapes[4], AREA));
    printf("Rectangle Perimeter: %.2f\n", calculateProperty(shapes[4], PERIMETER));

    free(d); free(l); free(t); free(s); free(r);
    return 0;
}
