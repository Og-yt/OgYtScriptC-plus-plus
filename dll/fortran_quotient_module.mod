!mod$ v1 sum:0d078ba6b360c2c2
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_quotient_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_quotient_func(a,b) bind(c,name="fortran_quotient_func") result(answer)
real(4),intent(in)::a
real(4),intent(in)::b
real(4)::answer
end
end
