#pragma once
#include "Vectors.h"
#include "Transform.h"
#include "Ray.h"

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

	template<typename T>
	constexpr Vec3<T> InverseTransformPoint(const Vec3<T>& point, const Transform& transform)
	{
		Vec3<T> transformedPoint = point;
		transformedPoint /= Vec3<T>(transform.Scale);
		// rotation
		transformedPoint -= Vec3<T>(transform.Position);
		return transformedPoint;
	}

	constexpr Ray TransformRay(const Ray& ray, const Transform& transform)
	{
		Ray transformedRay = ray;
		transformedRay.Origin = TransformPoint(ray.Origin, transform);
		
		transformedRay.Direction *= transform.Scale;
		return transformedRay;
	}

	constexpr Transform GetInverseTransform(const Transform& transform)
	{
		Transform InverseTransform = transform;
		InverseTransform.Position = -transform.Position;
		InverseTransform.Scale = 1.f / transform.Scale;
		return InverseTransform;
	}
}
