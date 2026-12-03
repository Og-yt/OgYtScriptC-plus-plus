!mod$ v1 sum:599ba76a7d1f5808
!need$ 6c48fedb4f0c98f8 i iso_c_binding
!need$ 673afc4aa4b8235b i ieee_arithmetic
module fortran_double_integral_module
use,intrinsic::iso_c_binding,only:c_double
use,intrinsic::iso_c_binding,only:c_int
use,intrinsic::ieee_arithmetic,only:ieee_quiet_nan
use,intrinsic::ieee_arithmetic,only:ieee_value
use,intrinsic::ieee_arithmetic,only:ieee_is_finite
use,intrinsic::ieee_arithmetic,only:ieee_arithmetic$ieee_arithmetic$ieee_is_finite_a8=>ieee_is_finite_a8
use,intrinsic::ieee_arithmetic,only:ieee_arithmetic$ieee_arithmetic$ieee_value_a8=>ieee_value_a8
private::ieee_arithmetic$ieee_arithmetic$ieee_is_finite_a8
private::ieee_arithmetic$ieee_arithmetic$ieee_value_a8
contains
function f(a) result(answer)
real(8),intent(in)::a
real(8)::answer
end
function ff(x,y) result(answer)
real(8),intent(in)::x
real(8),intent(in)::y
real(8)::answer
end
function double_integral_func(minx,maxx,miny,maxy,n) bind(c,name="fortran_double_integral_func") result(answer)
real(8),intent(in)::minx
real(8),intent(in)::maxx
real(8),intent(in)::miny
real(8),intent(in)::maxy
integer(4),intent(in)::n
real(8)::answer
end
end
