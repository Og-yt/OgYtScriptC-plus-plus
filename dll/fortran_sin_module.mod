!mod$ v1 sum:81ca9b2e989578ee
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_sin_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_sin_func(a) bind(c,name="fortran_sin_func") result(answer)
real(4),intent(in)::a
real(4)::answer
end
end
