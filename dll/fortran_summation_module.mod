!mod$ v1 sum:36f65df8b4721d68
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_summation_module
use,intrinsic::iso_c_binding,only:c_int
contains
function fortran_summation_func(a) bind(c,name="fortran_summation_func") result(answer)
integer(4),intent(in)::a
integer(4)::answer
end
end
