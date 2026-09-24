#include <GeometryPrimitive.h>


float left(RectangleV r)
{
	return r.topLeft.x;
}

float right(RectangleV r)
{
	return r.topLeft.x + r.dimension.x;
}

float top(RectangleV r)
{
	return r.topLeft.y;
}

float bottom(RectangleV r)
{
	return r.topLeft.y + r.dimension.y;
}

Vector2 topLeft(RectangleV r)
{
	return r.topLeft;
}

Vector2 topRight(RectangleV r)
{
	Vector2 res = { right(r), top(r)};
	return res;
}

Vector2 bottomLeft(RectangleV r)
{
	Vector2 res = { left(r), bottom(r) };
	return res;
}

Vector2 bottomRight(RectangleV r)
{
	Vector2 res = { right(r), bottom(r) };
	return res;
}

Vector2 centre(RectangleV r)
{
	Vector2 res = { r.topLeft.x + r.dimension.x / 2.0, r.topLeft.y + r.dimension.y / 2.0};
	return res;
}

Rectangle toRaylibRec(RectangleV r)
{
	Rectangle out = { r.topLeft.x, r.topLeft.y, r.dimension.x, r.dimension.y };
	return out;
}

RectangleV fromRaylibRec(Rectangle r)
{
	RectangleV out = { { r.x, r.y }, { r.width, r.height } };
	return out;
}

RectangleV recVCentre(Vector2 centre, Vector2 size)
{
	RectangleV out = {
		{ centre.x - size.x / 2.0, centre.y - size.y / 2.0 },
		size
	};
	return out;
}

// -----------------

VerticalSegment createVerticalSegmentfff(float x, float startY, float length)
{
	VerticalSegment vs = { { x, startY }, length };
	return vs;
}

VerticalSegment createVerticalSegmentVf(Vector2 start, float length)
{
	VerticalSegment vs = { start, length };
	return vs;
}

HorizontalSegment createHorizontalSegmentfff(float startX, float y, float length)
{
	HorizontalSegment hs; // TODO
	return hs;
}

HorizontalSegment createHorizontalSegmentVf(Vector2 start, float length)
{
	HorizontalSegment hs; // TODO
	return hs;
}


SegmentedRectangle getSegments(RectangleV r)
{
	SegmentedRectangle out = (SegmentedRectangle){
	.left = (VerticalSegment){ .start = topLeft(r), r.dimension.y},
	.right = (VerticalSegment){ .start = topRight(r), r.dimension.y},
	.top = (HorizontalSegment){ .start = topLeft(r), r.dimension.x},
	.bottom = (HorizontalSegment){ .start = bottomLeft(r), r.dimension.x}
	};
	return out;
}



