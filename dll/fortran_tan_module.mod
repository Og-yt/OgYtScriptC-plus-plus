!mod$ v1 sum:ed92b9315c8dfecf
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_tan_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_tan_func(a) bind(c,name="fortran_tan_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
