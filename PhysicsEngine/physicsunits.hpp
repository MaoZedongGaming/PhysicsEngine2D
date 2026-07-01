#pragma once
#include <ratio>

namespace PhysicsUnits {

	template <typename T, typename FromSys, typename ToSys, int M, int L, int Time, int A, int Temp, int Lum, int Mol, typename Scale = std::ratio<1>>
	struct UnitConversion {
		static constexpr double factor = 1;
	};

	template <typename BaseType, typename UnitSystem, int Mass, int Length, int Time, int Current, int Temperature, int Luminosity, int Mole, typename Scale = std::ratio<1>>
	struct Quantity {
		using value_type = BaseType; //who knows member types might be useful
		using unit_system = UnitSystem;
		using scale_ratio = Scale;
		BaseType value;

		constexpr explicit Quantity(BaseType v) : value(v) {}

		constexpr Quantity operator + (Quantity other) const {
			return Quantity(value + other.value);
		}

		constexpr Quantity operator += (Quantity other) {
			value += other.value;
			return *this;
		}

		constexpr Quantity operator - (Quantity other) const {
			return Quantity(value - other.value);
		}

		constexpr Quantity operator -= (Quantity other) {
			value -= other.value;
			return *this;
		}

		constexpr bool operator == (Quantity other) const {
			return value == other.value;
		}

		constexpr bool operator <= (Quantity other) const {
			return value <= other.value;
		}

		constexpr bool operator >= (Quantity other) const {
			return value >= other.value;
		}

		constexpr bool operator < (Quantity other) const {
			return value < other.value;
		}

		constexpr bool operator > (Quantity other) const {
			return value > other.value;
		}

		constexpr bool operator != (Quantity other) const {
			return value != other.value;
		}

		//C++17, no spaceship operator sad

		constexpr auto operator *= (BaseType scalar) {
			value *= scalar;
			return *this;
		}

		constexpr auto operator /= (BaseType scalar) {
			value /= scalar;
			return *this;
		}

		constexpr auto operator * (BaseType scalar) const {
			return Quantity(value * scalar);
		}

		constexpr auto operator / (BaseType scalar) const {
			return Quantity(value / scalar);
		}

		template <typename US>
		constexpr auto operator / (Quantity<BaseType, US, 0, 0, 0, 0, 0, 0, 0> scalar) const {
			return Quantity(value / scalar);
		}

		template <int M2, int L2, int T2, int C2, int Temp2, int Lum2, int Mol2, typename S2>
		constexpr auto operator * (Quantity <BaseType, UnitSystem, M2, L2, T2, C2, Temp2, Lum2, Mol2, S2> other) const {
			return Quantity<BaseType, UnitSystem, Mass + M2, Length + L2, Time + T2, Current + C2, Temperature + Temp2, Luminosity + Lum2, Mole + Mol2, std::ratio_multiply<Scale, S2>>(value * other.value);
		}

		template <int M2, int L2, int T2, int C2, int Temp2, int Lum2, int Mol2, typename S2>
		constexpr auto operator / (Quantity <BaseType, UnitSystem, M2, L2, T2, C2, Temp2, Lum2, Mol2, S2> other) const {
			return Quantity<BaseType, UnitSystem, Mass - M2, Length - L2, Time - T2, Current - C2, Temperature - Temp2, Luminosity - Lum2, Mole - Mol2, std::ratio_divide<Scale, S2>>(value / other.value);
		}

		template <typename TargetUnit>
		constexpr auto as() const {
			double factor = UnitConversion<BaseType, UnitSystem, TargetUnit, Mass, Length, Time, Current, Temperature, Luminosity, Mole>::factor;
			if constexpr (Temperature == 1) {
				return Quantity<BaseType, TargetUnit, Mass, Length, Time, Current, Temperature, Luminosity, Mole>(value * factor) - 459.67;
			}
			return Quantity<BaseType, TargetUnit, Mass, Length, Time, Current, Temperature, Luminosity, Mole>(value * factor);
		}

		template<typename NewScale>
		constexpr auto in_scale() const {
			using factor = std::ratio_divide<Scale, NewScale>;
			return Quantity<T, System, Mass, Length, Time, Current, Temp, Lum, Mol, NewScale>(
				value * factor::num / factor::den
			);
		}
	};

	template <typename T, typename US, int M, int L, int Time, int C, int Temp, int Lum, int Mol, typename S>
	auto operator / (T scalar, Quantity<T, US, M, L, Time, C, Temp, Lum, Mol> q) {
		return Quantity<T, US, -M, -L, -Time, -C, -Temp, -Lum, -Mol, std::ratio_divide<std::ratio<1>,S>>(scalar / q.value);
	}

	template <typename T, typename US, int M, int L, int Time, int C, int Temp, int Lum, int Mol, typename S>
	auto operator * (T scalar, Quantity<T, US, M, L, Time, C, Temp, Lum, Mol, S> q) {
		return Quantity<T, US, M, L, Time, C, Temp, Lum, Mol, S>(scalar * q.value);
	}

	template <typename T, typename TS, typename US, int M, int L, int Time, int C, int Temp, int Lum, int Mol, typename S>
	auto operator * (Quantity<T, TS, 0, 0, 0, 0, 0, 0, 0> scalar, Quantity<T, US, M, L, Time, C, Temp, Lum, Mol, S> q) {
		return Quantity<T, US, M, L, Time, C, Temp, Lum, Mol, S>(scalar * q.value);
	}

	template<typename BaseType, typename UnitSystem>
	struct Quantity<BaseType, UnitSystem, 0, 0, 0, 0, 0, 0, 0> {
		BaseType value;

		constexpr Quantity(BaseType v) : value(v) {}
		constexpr operator BaseType() const { return value; }
	};

	using SI = struct SITag;

	using Imperial = struct ImperialTag;

	using CGS = struct CGSTag;


	template <typename T, typename Scale = std::ratio<1>>
	using Gram = Quantity<T, SI, 1, 0, 0, 0, 0, 0, 0, Scale>;

	template <typename T>
	using Kilogram = Gram<T, std::kilo>

	template <typename T>
	using Tonne = Gram<T, std::giga>

	template <typename T>
	using Milligram = Gram<T, std::milli>;

	template <typename T>
	using Microgram = Gram<T, std::micro>;

	template <typename T>
	using Nanogram = Gram<T, std::nano>;

	template <typename T>
	using Picogram = Gram<T, std::pico>;

	template <typename T>
	using Femtogram = Gram<T, std::femto>;

	template <typename T>
	using Pounds = Quantity<T, Imperial, 1, 0, 0, 0, 0, 0, 0>;

	template <typename T, typename Scale = std::ratio<1>>
	using Metre = Quantity<T, SI, 0, 1, 0, 0, 0, 0, 0, Scale>;

	template <typename T>
	using Angstrom = Gram < T, std::ratio<1, 10000000000>;

	template <typename T>
	using Nanometre = Metre<T, std::nano>;

	template <typename T>
	using Micrometre = Metre<T, std::micro>;

	template <typename T>
	using Millimetre = Metre<T, std::milli>;

	template <typename T>
	using Centimetre = Metre<T, std::centi>;

	template <typename T>
	using Kilometre = Metre<T, std::kilo>;

	template <typename T>
	using Feet = Quantity<T, Imperial, 0, 1, 0, 0, 0, 0, 0>;

	template <typename T, typename Scale = std::ratio<1>>
	using Second = Quantity<T, SI, 0, 0, 1, 0, 0, 0, 0, Scale>;

	template <typename T>
	using Microsecond = Second<T, std::micro>;

	template <typename T>
	using Millisecond = Second<T, std::milli>;

	template <typename T>
	using Minute = Second<T, std::ratio<60,1>>;

	template <typename T>
	using Hour = Second<T, std::ratio<3600, 1>>;

	template <typename T>
	using Day = Second<T, std::ratio<86400, 1>>;

	template <typename T>
	using Month = Second<T, std::ratio<86400*28, 1>>;

	template <typename T>
	using Year = Second<T, std::ratio<31536000, 1>>;

	template <typename T, typename Scale = std::ratio<1>>
	using Ampere = Quantity <T, SI, 0, 0, 0, 1, 0, 0, 0, Scale>;

	template <typename T>
	using Miliampere = Ampere<T, std::milli>;

	template <typename T>
	using Kiloampere = Ampere<T, std::kilo>;

	template <typename T>
	using Megaampere = Ampere<T, std::mega>;

	template <typename T>
	using Microampere = Ampere<T, std::micro>;

	template <typename T>
	using Coulomb = Quantity <T, SI, 0, 0, 1, 1, 0, 0, 0>;

	template <typename T>
	using Kelvin = Quantity<T, SI, 0, 0, 0, 0, 1, 0, 0>;

	template <typename T>
	using Fahrenheit = Quantity<T, Imperial, 0, 0, 0, 0, 1, 0, 0>;

	template <typename T>
	using Candela = Quantity<T, SI, 0, 0, 0, 0, 0, 1, 0>;

	template <typename T>
	using Mole = Quantity<T, SI, 0, 0, 0, 0, 0, 0, 1>;

	template <typename T, typename US>
	using Displacement = Quantity<T, US, 0, 1, 0, 0, 0, 0, 0>;

	template <typename T, typename US>
	using Velocity = Quantity<T, US, 0, 1, -1, 0, 0, 0, 0>;

	template <typename T, typename US>
	using Acceleration = Quantity<T, US, 0, 1, -2, 0, 0, 0, 0>;

	template <typename T, typename US>
	using Momentum = Quantity<T, US, 1, 1, -1, 0, 0, 0, 0>;

	template <typename T, typename US>
	using Force = Quantity<T, US, 1, 1, -2, 0, 0, 0, 0>;

	template <typename T, typename Scale = std::ratio<1>>
	using Newton = Quantity<T, SI, 1, 1, -2, 0, 0, 0, 0, Scale>;

	template <typename T>
	using Kilonewton = Newton<T, std::kilo>;

	template <typename T>
	using Millinewton = Newton<T, std::milli>;

	template <typename T, typename US>
	using Energy = Quantity<T, US, 1, 2, -2, 0, 0, 0, 0>;

	template <typename T, typename Scale = std::ratio<1>>
	using Joule = Quantity<T, SI, 1, 2, -2, 0, 0, 0, 0, Scale>;

	template <typename T>
	using Kilojoule = Joule<T, std::kilo>;

	template <typename T>
	using Megajoule = Joule<T, std::mega>;

	template <typename T>
	using Millijoule = Joule<T, std::milli>;

	template <typename T>
	using Microjoule = Joule<T, std::micro>;

	template <typename T, typename US>
	using Torque = Quantity<T, US, 1, 2, -2, 0, 0, 0, 0>;

	template <typename T, typename US>
	using Power = Quantity<T, US, 1, 2, -3, 0, 0, 0, 0>;

	template <typename T, typename Scale = std::ratio<1>>
	using Watt = Quantity<T, SI, 1, 2, -3, 0, 0, 0, 0, Scale>;

	template <typename T>
	using Kilowatt = Watt<T, std::kilo>;

	template <typename T>
	using Megawatt = Watt<T, std::mega>;

	template <typename T>
	using Milliwatt = Watt<T, std::milli>;

	template <typename T, typename Scale = std::ratio<1>>
	using Pascal = Quantity<T, SI, 1, -1, -2, 0, 0, 0, 0, Scale>;

	template <typename T>
	using Kilopascal = Pascal<T, std::kilo>;

	template <typename T>
	using Hertz = Quantity<T, SI, 0, 0, -1, 0, 0, 0, 0>;

	template <typename T, typename Scale = std::ratio<1>>
	using Volt = Quantity<T, SI, 1, 2, -3, -1, 0, 0, 0, Scale>;

	template <typename T>
	using Megavolt = Volt<T, std::mega>

	template < typename T>
	using Kilovolt = Volt<T, std::kilo>

	template < typename T>
	using Millivolt = Volt<T, std::milli>;

	template < typename T>
	using Microvolt = Volt<T, std::micro>;

	template <typename T, typename Scale = std::ratio<1>>
	using Ohm = Quantity<T, SI, 1, 2, -3, -2, 0, 0, 0, Scale>;

	template <typename T>
	using Megaohm = Ohm<T, std::mega>

		template < typename T>
	using Kiloohm = Ohm<T, std::kilo>

		template < typename T>
	using Milliohm = Ohm<T, std::milli>;

	template < typename T>
	using Microohm = Ohm<T, std::micro>;

	template <typename T>
	using Farad = Quantity<T, SI, -1, -2, 4, 2, 0, 0, 0>;

	template <typename T>
	using Henry = Quantity<T, SI, -1, 2, 4, 2, 0, 0, 0>;

	template <typename T>
	using Tesla = Quantity<T, SI, 1, 0, -2, 1, 0, 0, 0>;

	template <typename T>
	using Weber = Quantity<T, SI, 1, 2, -2, -1, 0, 0, 0>;

	template <typename T>
	using Lumen = Quantity<T, SI, 0, 0, 0, 0, 0, 1, 0>; // sometimes * sr but sr is a dimensionless quantity so just for semantics

	template <typename T>
	using Lux = Quantity<T, SI, 0, -2, 0, 0, 0, 1, 0>;

	template <typename T>
	using Action = Quantity<T, SI, 1, 2, -1, 0, 0, 0, 0>;

	template <typename T>
	struct UnitConversion<T, SI, Imperial, 1, 0, 0, 0, 0, 0, 0> {
		constexpr static double factor = 2.205;
	};

	template <typename T>
	struct UnitConversion<T, SI, Imperial, 0, 1, 0, 0, 0, 0, 0> {
		constexpr static double factor = 3.281;
	};

	template <typename T>
	struct UnitConversion<T, SI, Imperial, 0, 0, 0, 0, 1, 0, 0> {
		constexpr static double factor = 1.8;
	};

	template <typename T, typename US, int M, int L, int Time, int C, int Temp, int Lum, int Mol>
	constexpr auto sqrt(Quantity<T, US, M, L, Time, C, Temp, Lum, Mol> q) {
		static_assert(M % 2 == 0 && L % 2 == 0 && Time % 2 == 0 && C % 2 == 0 && Temp % 2 == 0 && Lum % 2 == 0 && Mol % 2 == 0, "Dimension exponents must be even for sqrt");
		return Quantity< T, US, M / 2, L / 2, Time / 2, C / 2, Temp / 2, Lum / 2, Mol / 2>(sqrt(q.value));
	}

	namespace literals {
		constexpr auto operator"" _kg(long double x) {
			return Kilogram<long double>(x);
		}
		constexpr auto operator"" _m(long double x) {
			return Metre<long double>(x);
		}
		constexpr auto operator"" _s(long double x) {
			return Second<long double>(x);
		}
		constexpr auto operator"" _A(long double x) {
			return Ampere<long double>(x);
		}
		constexpr auto operator"" _K(long double x) {
			return Kelvin<long double>(x);
		}
		constexpr auto operator"" _cd(long double x) {
			return Candela<long double>(x);
		}
		constexpr auto operator"" _mol(long double x) {
			return Mole<long double>(x);
		}
		constexpr auto operator"" _N(long double x) {
			return Newton<long double>(x);
		}
		constexpr auto operator"" _J(long double x) {
			return Joule<long double>(x);
		}
		constexpr auto operator"" _W(long double x) {
			return Watt<long double>(x);
		}
		constexpr auto operator"" _Pa(long double x) {
			return Pascal<long double>(x);
		}
		constexpr auto operator"" _Hz(long double x) {
			return Hertz<long double>(x);
		}
		constexpr auto operator"" _C(long double x) {
			return Coulomb<long double>(x);
		}
		constexpr auto operator"" _V(long double x) {
			return Volt<long double>(x);
		}
		constexpr auto operator"" _Ohm(long double x) {
			return Ohm<long double>(x);
		}
		constexpr auto operator"" _F(long double x) {
			return Farad<long double>(x);
		}
		constexpr auto operator"" _H(long double x) {
			return Henry<long double>(x);
		}
		constexpr auto operator"" _T(long double x) {
			return Tesla<long double>(x);
		}
		constexpr auto operator"" _Wb(long double x) {
			return Weber<long double>(x);
		}
		constexpr auto operator"" _lm(long double x) {
			return Lumen<long double>(x);
		}
		constexpr auto operator"" _lx(long double x) {
			return Lux<long double>(x);
		}
	}

	namespace constants {
		template <typename T>
		constexpr Velocity<T, SI> c{ 299792458.0 };
		template <typename T>
		constexpr Quantity<T, SI, -1, 3, -2, 0, 0, 0, 0> G{ 6.6743e-11 };
		template <typename T>
		constexpr Action<T> hbar{ 1.0545718e-34 };
		template <typename T>
		constexpr Quantity<T, SI, 0, 0, 0, 0, 0, 0, -1> N_A{ 602'214'076'000'000'000'000'000.0 };
		template <typename T>
		constexpr Coulomb<T> e{ 1.602176634e-19 };
		template <typename T>
		constexpr decltype(Joule<T>() * Hertz<T>()) k_B{ 1.380649e-23 }; //neat trick
	}
}