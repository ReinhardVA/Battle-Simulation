#pragma once

#include <cmath>
#include <iostream>

namespace Core {

	template<typename T>
	class Vector2 {
		T x, y;
	public:
		Vector2() : x(0), y(0) {}
		Vector2(T x, T y) : x(x), y(y) {}
		
		friend Vector2<T> operator+(const Vector2<T>& left, const Vector2<T>& right) {
			return Vector2<T>(left.x + right.x, left.y + right.y);
		}

		friend Vector2<T> operator-(const Vector2<T>& left, const Vector2<T>& right) {
			return Vector2<T>(left.x - right.x, left.y - right.y);
		}

		friend Vector2<T> operator*(const Vector2<T>& left, double scalar) {
			return Vector2<T>(left.x * scalar, left.y * scalar);
		}

		friend Vector2<T> operator/(const Vector2<T>& left, double scalar) {
			return Vector2<T>(left.x / scalar, left.y / scalar);
		}

		T LengthSquarred() const {
			return x * x + y * y;
		}
		T Length() const {
			return std::sqrt(LengthSquarred());
		}
		Vector2 Normalized() const {
			T len = Length();
			if (len == 0) return Vector2(0, 0);
			return (*this) / len;
		}

		T getX() const {
			return x;
		}
		T getY() const {
			return y;
		}
	};
}