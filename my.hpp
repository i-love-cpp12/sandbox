#pragma once

#include<raylib.h>
#include<cmath>

namespace ray
{
	using ::Vector2;
	using ::Rectangle;
};

namespace my
{
	template<typename T>
	struct Vector2
	{
		T x, y;
		Vector2(T x, T y): x(x), y(y){}
		Vector2(T x): x(x), y(x){}

		ray::Vector2 getRaylibVector2() const { return ray::Vector2{ (float)x, (float)y }; }

		float length() const
		{
			return std::hypot(x, y);
		}

		Vector2<T> normalized() const
		{
			float len = length();
			if (len == 0) return Vector2<T>(0, 0);
			return Vector2<T>(x / len, y / len);
		}

		float dot(const Vector2<T>& other) const
		{
			return x * other.x + y * other.y;
		}

		my::Vector2<T> operator+(const my::Vector2<T>& other)
		{
			return my::Vector2<T>{x + other.x, y + other.y};
		}
		my::Vector2<T> operator-(const my::Vector2<T>& other)
		{
			return my::Vector2<T>{x - other.x, y - other.y};
		}
		my::Vector2<T> operator/(const my::Vector2<T>& other)
		{
			return my::Vector2<T>{x / other.x, y / other.y};
		}
		my::Vector2<T> operator*(T scalar)
		{
			return my::Vector2<T>{x * scalar, y * scalar};
		}
	};

	template<typename T>
	struct Dimensions
	{
		T width, height;
	};

	template<typename T>
	ray::Rectangle getRectangle(my::Vector2<T> vec2, my::Dimensions<T> dimensions)
	{
		return ray::Rectangle{ vec2.x, vec2.y, dimensions.width, dimensions.height };
	}
}

template<typename T>
my::Vector2<T>& operator*=(my::Vector2<T>& a, const my::Vector2<T>& b)
{
	a.x *= b.x;
	a.y *= b.y;
	return a;
}

template<typename T, typename U>
void operator*=(my::Vector2<T>& a, U b)
{
	a.x *= b;
	a.y *= b;
}

template<typename T>
void operator+=(my::Vector2<T>& a, const my::Vector2<T>& b)
{
	a.x += b.x;
	a.y += b.y;
}

template<typename T>
void operator-=(my::Vector2<T>& a, const my::Vector2<T>& b)
{
	a.x -= b.x;
	a.y -= b.y;
}