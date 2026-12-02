!mod$ v1 sum:5d6e9db1f0a3e312
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_sqrt_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_sqrt(a) bind(c,name="fortran_sqrt") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
