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
	return (Vector2){ left(r), top(r) };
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

VerticalSegment offsetVerticalSegment(VerticalSegment segment, Vector2 offset)
{
	segment.start = Vector2Add(segment.start, offset);
	return segment;
}


HorizontalSegment createHorizontalSegmentfff(float startX, float y, float length)
{
	HorizontalSegment hs = { { startX, y }, length };
	return hs;
}

HorizontalSegment createHorizontalSegmentVf(Vector2 start, float length)
{
	HorizontalSegment hs = { start, length };
	return hs;
}

HorizontalSegment offsetHorizontalSegment(HorizontalSegment segment, Vector2 offset)
{
	segment.start = Vector2Add(segment.start, offset);
	return segment;
}


SegmentedRectangle getSegments(RectangleV r)
{
	SegmentedRectangle out = (SegmentedRectangle){
		.left = createVerticalSegmentVf(topLeft(r), r.dimension.y),
		.right = createVerticalSegmentVf(topRight(r), r.dimension.y),
		.top = createHorizontalSegmentVf(topLeft(r), r.dimension.x),
		.bottom = createHorizontalSegmentVf(bottomLeft(r), r.dimension.x)
	};
	return out;
}



