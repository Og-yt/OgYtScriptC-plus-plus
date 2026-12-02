!mod$ v1 sum:433aa4d1740ffba3
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_log10_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_log10_func(a) bind(c,name="fortran_log10_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
