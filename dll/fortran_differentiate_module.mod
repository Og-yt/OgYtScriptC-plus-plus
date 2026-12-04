!mod$ v1 sum:b3818b3d2ac56072
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_differentiate_module
use,intrinsic::iso_c_binding,only:c_double
use,intrinsic::iso_c_binding,only:c_funptr
use,intrinsic::iso_c_binding,only:c_f_procpointer
contains
function fortran_differentiate_func(func,x,h,x1,x2) bind(c,name="fortran_differentiate_func") result(answer)
type(c_funptr),value::func
real(8),value::x
real(8),value::h
real(8),value::x1
real(8),value::x2
real(8)::answer
end
end
