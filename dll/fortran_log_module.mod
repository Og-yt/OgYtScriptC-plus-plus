!mod$ v1 sum:7e2e9f95d2e2594a
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_log_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_log_func(a) bind(c,name="fortran_log_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
