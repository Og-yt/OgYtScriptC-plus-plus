!mod$ v1 sum:ef876645a25d30d5
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_gamma_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_gamma_func(a) bind(c,name="fortran_gamma_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
