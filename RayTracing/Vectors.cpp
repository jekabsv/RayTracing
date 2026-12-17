#include "Vectors.h"
#include "Transform.h"
#include <cmath>
#include <ostream>



template<typename T>
inline Vec3<T> Vec3<T>::GetTransformed(const Transform& transform) const
{
	Vec3<T> transformedPoint = *this;
	transformedPoint *= Vec3<T>(transform.Scale);
	// rotation
	transformedPoint += Vec3<T>(transform.Position);
	return transformedPoint;
}


template Vec3<float> Vec3<float>::GetTransformed(const Transform& transform) const;
template Vec3<double> Vec3<double>::GetTransformed(const Transform& transform) const;
template Vec3<int> Vec3<int>::GetTransformed(const Transform& transform) const;
