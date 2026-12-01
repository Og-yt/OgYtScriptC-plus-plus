!mod$ v1 sum:366522369b4cd887
!need$ 6c48fedb4f0c98f8 i iso_c_binding
module fortran_product_module
use,intrinsic::iso_c_binding,only:c_float
contains
function fortran_product_func(a,b) bind(c,name="fortran_multiply_func") result(answer)
real(4),intent(in)::a
real(4),intent(in)::b
real(4)::answer
end
end
