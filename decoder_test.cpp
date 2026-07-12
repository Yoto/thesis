#define main decoder_example_main
#include "decoder.cpp"
#undef main

#include <iostream>
#include <string>
#include <vector>

namespace {

int failures = 0;

void expect(bool condition, const string& message)
{
	if (!condition) {
		cerr << "FAIL: " << message << endl;
		failures++;
	}
}

} // namespace

int main()
{
	const Point p1(1, 2, 1);       // [1 : a : 1]
	const Point p22(1, 0, 0);      // P = [1 : 0 : 0]
	const Point p23(0, 0, 1);      // O = [0 : 0 : 1]

	expect(Term(2, 3).function(p1).a == 4,
		"the coefficient of a nonconstant term must be evaluated");
	expect(Term(1, 5).function(p1).a == 2,
		"z_5 must be evaluated as xy");
	expect(Term(3, 5).function(p1).a == 6,
		"a coefficient and the z_5 basis value must both be applied");

	expect(Term(3, 7).function(p22).a == 3,
		"z_7 must evaluate to 1 at the point at infinity");
	expect(Term(1, 3).function(p22).IsZero(),
		"z_3 must vanish at the point at infinity");
	expect(Term(1, 7).function(p23).IsZero(),
		"z_7 must vanish at O");

	expect(y_power(F_8(0), 0).a == 1, "zero to the zeroth power must be 1");

	Differential differential;
	differential.diff.push_back(D_Term(1, 0));
	const Differential product = differential * Term(1, -1);
	expect(product.diff.size() == 1 && product.diff[0].v == 1,
		"negative series indices must use the lambda_2=5 branch");

	vector<F_8> values;
	values.push_back(F_8(1));
	values.push_back(F_8(2));
	values.push_back(F_8(3));
	expect(show_F_8_vector(values) == "( 1, a, a+1 )",
		"all vector components must be displayed");

	bool division_by_zero_rejected = false;
	try {
		(void)(F_8(1) / F_8(0));
	}
	catch (const domain_error&) {
		division_by_zero_rejected = true;
	}
	expect(division_by_zero_rejected, "division by zero in F_8 must be rejected");

	if (failures != 0) {
		return 1;
	}

	cout << "decoder unit tests passed" << endl;
	return 0;
}
