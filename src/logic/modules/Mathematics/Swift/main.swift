@_cdecl("swift_math_add")
public func swift_math_add(_ lhs: Double, _ rhs: Double) -> Double {
    lhs + rhs
}

@_cdecl("swift_math_subtract")
public func swift_math_subtract(_ lhs: Double, _ rhs: Double) -> Double {
    lhs - rhs
}

@_cdecl("swift_math_multiply")
public func swift_math_multiply(_ lhs: Double, _ rhs: Double) -> Double {
    lhs * rhs
}

@_cdecl("swift_math_divide")
public func swift_math_divide(_ lhs: Double, _ rhs: Double) -> Double {
    lhs / rhs
}

@_cdecl("swift_math_modulo")
public func swift_math_modulo(_ lhs: Int, _ rhs: Int) -> Int {
    lhs % rhs
}