!mod$ v1 sum:4045c1f067d05d1a
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_3power_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_3power_func(a,b,c) bind(c,name="fortran_3power_func") result(answer)
real(4),intent(in)::a
real(4),intent(in)::b
real(4),intent(in)::c
real(4)::answer
end
end
