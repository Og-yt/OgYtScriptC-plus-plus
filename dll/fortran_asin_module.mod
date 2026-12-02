!mod$ v1 sum:80cb3ad1d6d25bf7
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_asin_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_asin_func(a) bind(c,name="fortran_asin_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
