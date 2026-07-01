#pragma once
#include <array>
#include <math.h>

template <typename T, std::size_t D>
class Vector {
	std::array<T, D> _data;
public:
	using value_type = T;
	using size_type = std::size_t;
	Vector() {
		for (std::size_t i = 0; i < D; ++i)
			_data[i] = T{};
	}
	Vector(std::array<T, D>&& arr) : _data(arr) {}
	constexpr std::size_t size() const {
		return D;
	}
	T& operator [] (std::size_t index) {
		return _data[index];
	}
	T const operator [] (std::size_t index) const {
		return _data[index];
	}
	Vector& operator += (Vector const& other) {
		for (std::size_t i = 0; i < size(); ++i)
			_data[i] += other[i];
		return *this;
	}
	Vector& operator -= (Vector const& other) {
		for (std::size_t i = 0; i < size(); ++i)
			_data[i] -= other[i];
		return *this;
	}
	Vector& operator *= (T scalar) {
		for (std::size_t i = 0; i < size(); ++i)
			_data[i] *= scalar;
		return *this;
	}
	Vector& operator /= (T scalar) {
		for (std::size_t i = 0; i < size(); ++i)
			_data[i] /= scalar;
		return *this;
	}
	T length2() const {
		T l2{};
		for (std::size_t i = 0; i < size(); ++i)
			l2 += _data[i] * _data[i];
		return l2;
	}
	decltype(sqrt(T()*T())) length() const {
		return sqrt(length2());
	}
	decltype(sqrtf(T()* T())) lengthf() const {
		return sqrtf(length2());
	}
	Vector normalise() const {
		Vector normal = *this;
		normal /= sqrt(length2());
		return normal;
	}
	T& x() {
		return _data[0];
	}
	T& y() {
		return _data[1];
	}
	T& z() {
		return _data[2];
	}
	T const& x() const {
		return _data[0];
	}
	T const& y() const {
		return _data[1];
	}
	T const& z() const {
		return _data[2];
	}
	bool operator == (Vector const& other) const {
		for (std::size_t i = 0; i < size(); ++i) {
			if (_data[i] != other[i])
				return false;
		}
		return true;
	}
	bool operator != (Vector const& other) const {
		for (std::size_t i = 0; i < size(); ++i) {
			if (abs(_data[i] - other[i]) < 0.001f)
				return false;
		}
		return true;
	}
};

template <typename T, std::size_t D>
T distance2(Vector<T, D> p0, Vector<T, D> const& p1) {
	return (p0 -= p1).length2();
}

template <typename T, std::size_t D>
decltype(sqrt(T())) distance(Vector<T, D> p0, Vector<T, D> const& p1) {
	return (p0 -= p1).length();
}

template <typename T, typename U, std::size_t D>
Vector<decltype(T() + U()), D> operator + (Vector<T, D> lhs, Vector<U, D> const& rhs) {
	lhs += rhs;
	return lhs;
}

template <typename T, typename U, std::size_t D>
Vector<decltype(T() + U()), D> operator + (Vector<T, D> const& lhs, Vector<U, D>&& rhs) {
	rhs += lhs;
	return rhs;
}

template <typename T, typename U, std::size_t D>
Vector<decltype(T() - U()), D> operator - (Vector<T, D> lhs, Vector<U, D> const& rhs) {
	lhs -= rhs;
	return lhs;
}

template <typename T, typename U, std::size_t D>
Vector<decltype(T() - U()), D> operator - (Vector<T, D> const& lhs, Vector<U, D>&& rhs) {
	rhs -= lhs;
	return rhs;
}

template <typename T, std::size_t D>
Vector<T, D> operator * (Vector<T, D> lhs, T scalar) {
	lhs *= scalar;
	return lhs;
}

template <typename T, std::size_t D>
Vector<T, D> operator * (T scalar, Vector<T, D> rhs) {
	rhs *= scalar;
	return rhs;
}

template <typename T, std::size_t D>
Vector<T, D> operator / (Vector<T, D> lhs, T scalar) {
	lhs /= scalar;
	return lhs;
}

using Vec = Vector<float, 2>;