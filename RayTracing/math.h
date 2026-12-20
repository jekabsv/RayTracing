#pragma once
#include "Vectors.h"
#include "Transform.h"


namespace math
{

	template<typename T>
	constexpr Vec3<T> TransformPoint(const Vec3<T>& point, const Transform& transform)
	{
		Vec3<T> transformedPoint = point;
		transformedPoint *= Vec3<T>(transform.Scale);
		// rotation
		transformedPoint += Vec3<T>(transform.Position);
		return transformedPoint;
	}

}
