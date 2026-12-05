{-# LANGUAGE ForeignFunctionInterface #-}
{-# LANGUAGE Safe #-}

module ArithmeticFFI where

import Foreign.C
import Foreign.Ptr

-- Four basic arithmetic operations for C interoperability
-- All functions use Float (C float) for compatibility

-- Addition: a + b
foreign export ccall haskell_add :: CFloat -> CFloat -> IO CFloat
haskell_add :: CFloat -> CFloat -> IO CFloat
haskell_add a b = return (a + b)

-- Subtraction: a - b
foreign export ccall haskell_subtract :: CFloat -> CFloat -> IO CFloat
haskell_subtract :: CFloat -> CFloat -> IO CFloat
haskell_subtract a b = return (a - b)

-- Multiplication: a * b
foreign export ccall haskell_multiply :: CFloat -> CFloat -> IO CFloat
haskell_multiply :: CFloat -> CFloat -> IO CFloat
haskell_multiply a b = return (a * b)

-- Division: a / b
foreign export ccall haskell_divide :: CFloat -> CFloat -> IO CFloat
haskell_divide :: CFloat -> CFloat -> IO CFloat
haskell_divide a b = return (a / b)

-- Pure C-compatible functions (non-IO versions)
-- These return CFloat directly for simpler C interop
foreign export ccall haskell_add_pure :: CFloat -> CFloat -> CFloat
haskell_add_pure :: CFloat -> CFloat -> CFloat
haskell_add_pure a b = a + b

foreign export ccall haskell_subtract_pure :: CFloat -> CFloat -> CFloat
haskell_subtract_pure :: CFloat -> CFloat -> CFloat
haskell_subtract_pure a b = a - b

foreign export ccall haskell_multiply_pure :: CFloat -> CFloat -> CFloat
haskell_multiply_pure :: CFloat -> CFloat -> CFloat
haskell_multiply_pure a b = a * b

foreign export ccall haskell_divide_pure :: CFloat -> CFloat -> CFloat
haskell_divide_pure :: CFloat -> CFloat -> CFloat
haskell_divide_pure a b = a / b
