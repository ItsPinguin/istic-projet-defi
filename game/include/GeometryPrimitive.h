#pragma once

#include <raylib.h>
#include <raymath.h>

/*
 * Concepts géométriques
 */

// Rectangle

typedef struct {
	int remplaceMoi; // TODO
} RectangleV;

//float left(RectangleV r); // A DECOMMENTER
//float right(RectangleV r); // A DECOMMENTER
//float top(RectangleV r); // A DECOMMENTER
//float bottom(RectangleV r); // A DECOMMENTER
//Vector2 topLeft(RectangleV r); // A DECOMMENTER
//Vector2 topRight(RectangleV r); // A DECOMMENTER
//Vector2 bottomLeft(RectangleV r); // A DECOMMENTER
//Vector2 bottomRight(RectangleV r); // A DECOMMENTER
//Vector2 centre(RectangleV r); // A DECOMMENTER

// Transforme un RectangleV en Rectangle equivalent
//Rectangle toRaylibRec(RectangleV r); // A DECOMMENTER
// Transforme un Rectangle en RectangleV equivalent
//RectangleV fromRaylibRec(Rectangle r); // A DECOMMENTER
// Créer un RectangleV à partir de son centre et de sa taille.
//RectangleV recVCentre(Vector2 centre, Vector2 size); // A DECOMMENTER

// Segments (murs, briques)

typedef struct {
	Vector2 start; // point du segment avec l'ordonné (y) la plus petite
	float length;
} VerticalSegment;

//VerticalSegment createVerticalSegmentVf(Vector2 start, float length); // A DECOMMENTER
//VerticalSegment createVerticalSegmentfff(float x, float startY, float length); // A DECOMMENTER

typedef struct {
	Vector2 start; // point du segment avec l'abscisse (x) la plus petite
	float length;
} HorizontalSegment;

//HorizontalSegment createHorizontalSegmentVf(Vector2 start, float length); // A DECOMMENTER
//HorizontalSegment createHorizontalSegmentfff(float startX, float y, float length); // A DECOMMENTER


// Rectangle décomposé en segments

typedef struct {
	VerticalSegment left;
	VerticalSegment right;
	HorizontalSegment top;
	HorizontalSegment bottom;
} SegmentedRectangle;

// Calcule les quatres segments correspondant à un rectangle.
//SegmentedRectangle getSegments(RectangleV r); // A DECOMMENTER

// Arc de cercle (paddle)

typedef struct {
	Vector2 center;
	float radius;
	float startAngleDegree;
	float endAngleDegree;
} CircularArc;

/*
 * Objets se déplaçants
 */

typedef struct {
	Vector2 position;
	Vector2 direction;
} MovingPoint;

typedef struct {
	Vector2 position;
	float radius;
	Vector2 direction;
} MovingCircle;

