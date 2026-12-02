!mod$ v1 sum:30a68bbc27a1caa7
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_exp_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_exp_func(a) bind(c,name="fortran_exp_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
