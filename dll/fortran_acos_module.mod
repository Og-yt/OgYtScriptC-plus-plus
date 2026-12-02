!mod$ v1 sum:bffb52317778b85c
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_acos_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_acos_func(a) bind(c,name="fortran_acos_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
