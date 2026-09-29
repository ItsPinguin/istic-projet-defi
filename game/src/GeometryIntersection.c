#include "GeometryIntersection.h"


// -----------------

IntersectionData createIntersectionData() {
	IntersectionData interData = (IntersectionData){
		.hasIntersection = false,
	};
	return interData;
}

IntersectionData closestCollisionData(IntersectionData a, IntersectionData b) {
	if (!a.hasIntersection && !b.hasIntersection) return  createIntersectionData();
	if (a.hasIntersection && !b.hasIntersection) return a;
	if (!a.hasIntersection && b.hasIntersection) return b;
	if (a.intersectionDistance > b.intersectionDistance) return b;
	return a;
}


// -----------------

IntersectionData computeIntersectionVerticalSegment(MovingPoint ball, VerticalSegment segment)
{
	IntersectionData interData = createIntersectionData();

	if (ball.direction.x == 0 && ball.direction.x != segment.start.x) return interData;

	float mp = segment.start.x - ball.position.x;
	float D = mp / ball.direction.x;
	
	if (D < 0.0001) return interData;

	Vector2 I = Vector2Add(ball.position, Vector2Scale(ball.direction, D));

	if (segment.start.y <= I.y && I.y <= segment.start.y + segment.length) {
		interData.hasIntersection = true;
		interData.intersectionPoint = I;
		interData.intersectionDistance = Vector2Length(Vector2Subtract(I, ball.position));
		interData.reflectedDirection = ball.direction;
		interData.reflectedDirection.x = -interData.reflectedDirection.x;
		interData.intersectionDistance = D;
		return interData;
	}

	return interData;
}

IntersectionData computeIntersectionHorizontalSegment(MovingPoint ball, HorizontalSegment segment)
{
	IntersectionData interData = createIntersectionData();

	if (ball.direction.y == 0 && ball.direction.y != segment.start.y) return interData;

	float mp = segment.start.y - ball.position.y;
	float D = mp / ball.direction.y;

	if (D < 0.0001) return interData;

	Vector2 I = Vector2Add(ball.position, Vector2Scale(ball.direction, D));

	if (segment.start.x <= I.x && I.x <= segment.start.x + segment.length) {
		interData.hasIntersection = true;
		interData.intersectionPoint = I;
		interData.intersectionDistance = Vector2Length(Vector2Subtract(I, ball.position));
		interData.reflectedDirection = ball.direction;
		interData.reflectedDirection.y = -interData.reflectedDirection.y;
		interData.intersectionDistance = D;
		return interData;
	}

	return interData;
}

IntersectionData computeIntersectionRectangle(MovingPoint ball, RectangleV r)
{
	IntersectionData interData = createIntersectionData();

	SegmentedRectangle segRect = getSegments(r);

	interData = computeIntersectionVerticalSegment(ball, segRect.left);
	//printf("left: %s", interData.hasIntersection ? "true " : "false ");
	interData = closestCollisionData(interData, computeIntersectionVerticalSegment(ball, segRect.right));
	//printf("right: %s", interData.hasIntersection ? "true " : "false ");
	interData = closestCollisionData(interData, computeIntersectionHorizontalSegment(ball, segRect.top));
	//printf("top: %s", interData.hasIntersection ? "true " : "false ");
	interData = closestCollisionData(interData, computeIntersectionHorizontalSegment(ball, segRect.bottom));
	//printf("bottom: %s\n", interData.hasIntersection ? "true " : "false ");

	return interData;
}

IntersectionData computeIntersectionCircularArc(MovingPoint ball, CircularArc arc)
{
	IntersectionData interData = createIntersectionData();

	// projection du centre de l'arc sur la droite du movement
	float d_proj = Vector2DotProduct(Vector2Subtract(arc.center, ball.position), ball.direction);
	Vector2 projectionPoint = Vector2Add(ball.position, Vector2Scale(ball.direction, d_proj));

	float distanceProjCenter = Vector2Distance(arc.center, projectionPoint);
	if (d_proj < 0 || distanceProjCenter > arc.radius) {
		return interData; // NO HIT
	}

	// Phytagore
	float distanceProjHit = sqrtf(arc.radius * arc.radius - distanceProjCenter * distanceProjCenter);

	// Distance entre balle et point d'intersection
	float d_hit = d_proj - distanceProjHit / Vector2Length(ball.direction);
	Vector2 intersectionPoint = Vector2Add(ball.position, Vector2Scale(ball.direction, d_hit));

	// Vecteur normal à l'arc de cercle en le point d'intersection
	Vector2 normal = Vector2Normalize(Vector2Subtract(intersectionPoint, arc.center));

	float angleInterPoint = angleFromVector2(Vector2Subtract(intersectionPoint, arc.center));
	if (!isAngleBetween(angleInterPoint, arc.startAngleDegree, arc.endAngleDegree)) {
		return interData; // NO HIT
	}

	interData.hasIntersection = true;
	interData.intersectionDistance = d_hit;
	interData.intersectionPoint = intersectionPoint;
	interData.reflectedDirection = normal;

	return interData;
}






// -----------------

IntersectionData computeIntersectionVerticalSegmentCircle(MovingCircle ball, VerticalSegment segment) {
	return createIntersectionData(); // TODO
}

IntersectionData computeIntersectionHorizontalSegmentCircle(MovingCircle ball, HorizontalSegment segment) {
	return createIntersectionData(); // TODO
}

IntersectionData computeIntersectionRectangleCircle(MovingCircle ball, RectangleV r)
{
	return createIntersectionData(); // TODO
}

IntersectionData computeIntersectionCircularArcCircle(MovingCircle ball, CircularArc arc)
{
	return createIntersectionData(); // TODO
}


// ----------------- 

float angleFromVector2(Vector2 v)
{
	return Vector2Angle((Vector2) { 1, 0 }, v) / PI * 180;
}

float normalizeAngle(float angle)
{
	float angleMod360 = fmod(angle, 360);
	if (angle < 0) angle += 360;
	return angle;

}

bool isAngleBetween(float angle, float startAngle, float endAngle)
{
	float angleNorm = normalizeAngle(angle);
	float sAngleNorm = normalizeAngle(startAngle);
	float eAngleNorm = normalizeAngle(endAngle);

	if (sAngleNorm <= eAngleNorm) {
		return sAngleNorm <= angleNorm && angleNorm <= eAngleNorm;
	}
	else {
		return !(eAngleNorm <= angleNorm && angleNorm <= sAngleNorm);
	}
}
