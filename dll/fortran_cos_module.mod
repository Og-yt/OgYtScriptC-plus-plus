!mod$ v1 sum:57c107a41eb4ec5f
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_cos_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_cos_func(a) bind(c,name="fortran_cos_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
