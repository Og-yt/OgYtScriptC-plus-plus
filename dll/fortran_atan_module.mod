!mod$ v1 sum:3cc0dab2dd3a50fc
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_atan_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_atan_func(a) bind(c,name="fortran_atan_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
