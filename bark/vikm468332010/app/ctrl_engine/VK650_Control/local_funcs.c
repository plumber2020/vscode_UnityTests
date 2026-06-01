/*
	Вспомогательные функции для алгоритмов электронной системы управления
	двигателем ВК-650В верхнего уровня для БАРК-5В.
*/

#include "local_funcs.h"
#define unityTest

#define lin_interp(x, x0, x1, f0, f1) ((f0) + ((x)-(x0))*((f1)-(f0))/((x1)-(x0)))

// прототип функции получения значения float по указателю 
// данная функция необходима, поскольку процессор Миландр, используемый
// в БАРК-5В, может корректно разыменовывать указатель на float только
// если адрес кратен 4 байтам, что нельзя гарантировать
#ifdef workMode
static float float_by_ptr(const float * const pf);
#endif

// определение функции lin_spline()
float lin_spline(float x, const float * const X, const float * const F, int n)
{
	int i = 0;

	if (x <= float_by_ptr(X))
		return float_by_ptr(F);

	if (x >= float_by_ptr(X + n - 1))
		return float_by_ptr(F + n - 1);

	for (; !(x > float_by_ptr(X + i) && x <= float_by_ptr(X + i + 1));)
		i++;

	return lin_interp(x,
	                  float_by_ptr(X + i),
	                  float_by_ptr(X + i + 1),
	                  float_by_ptr(F + i),
	                  float_by_ptr(F + i + 1));
}

// определения функций выбора минимального и максимального значений из двух
float min_float(float x1, float x2)
{
	if (x1 < x2)
		return x1;
	return x2;
}
float max_float(float x1, float x2)
{
	if (x1 > x2)
		return x1;
	return x2;
}

// определение функции bell_func() ("колокол")
float bell_func(float x)
{
	if (x > 1.f || x < -1.f)
		return 0.f;
	return 1.f - 2.36003f*x*x*(1 - 0.78668f*x*x*(1 - 0.31467f*x*x*(1 - 0.16857f*x*x))) - max_float(x*0.0108217f, -x*0.0108217);
}

// определение функции dead_zone()
float dead_zone(float x, float eps)
{
	if (x > eps)
		return x - eps;
	if (x < -eps)
		return x + eps;
	return 0;
}

// определение функции float_by_ptr()
#ifndef WorkMode
#ifdef unityTest
float float_by_ptr(const float * const pf)
#else
static float float_by_ptr(const float * const pf)
#endif
{
	float f;
	const char * const pc_in  = (const char * const)pf;
	      char * const pc_out = (      char * const)(&f);

	*pc_out = *pc_in;
	*(pc_out+1) = *(pc_in+1);
	*(pc_out+2) = *(pc_in+2);
	*(pc_out+3) = *(pc_in+3);

	return f;
}
#endif
