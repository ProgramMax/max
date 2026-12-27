# max::Algorithms::CountLeadingZeroes and CountTrailingZeroes

API version: [**v0**](../../../Docs/v0.md)

## Note

Include `<max/Algorithms/CountZeroes.hpp>` to use these functions.

This header provides four function families in `max::Algorithms` (via `max::v0::Algorithms`), each overloaded for `uint64_t`, `uint32_t`, `uint16_t`, `uint8_t`, `int64_t`, `int32_t`, `int16_t`, and `int8_t`:

* `CountLeadingZeroes` — counts consecutive `0` bits starting from the most significant bit.
* `CountTrailingZeroes` — counts consecutive `0` bits starting from the least significant bit.
* `CountLeadingZeroesCompileTime` — constexpr-capable leading-zero count.
* `CountTrailingZeroesCompileTime` — constexpr-capable trailing-zero count.

All of these functions are [pure](../Compiling/MAX_PURE.md) (declared with `MAX_PURE_DECLARATION` and defined with `MAX_PURE_DEFINITION`).

### Zero input behavior

**Behavior is undefined if `Value == 0` (no bits are set).** Callers must ensure `Value != 0` before calling any overload:

* On Clang and GCC, the runtime paths call `__builtin_clz` / `__builtin_clzll` and `__builtin_ctz` / `__builtin_ctzll`, which are undefined for an input of `0`.
* On MSVC, the runtime paths call `_BitScanReverse` / `_BitScanReverse64` and `_BitScanForward` / `_BitScanForward64` without checking the return value. Per Microsoft's documentation, the output bit index is undefined when `Value == 0`; even though `Position` is initialized to `0`, the result for zero input is not guaranteed. On 32-bit MSVC (without `MAX_X86_64`), the `uint64_t` and `int64_t` overloads fall back to the recursive bit-check chain described below.
* In the `*CompileTime` functions (and the `#else` fallback path), the recursive bit-check chain ends at the final bit check ([`CheckTrailingBit63`](CountZeroes.inl#L972), [`CheckTrailingBit31`](CountZeroes.inl#L1135), [`CheckTrailingBit15`](CountZeroes.inl#L1218), [`CheckTrailingBit7`](CountZeroes.inl#L1261), and the `CheckLeadingBit0` overloads at [line 1269](CountZeroes.inl#L1269), [line 1592](CountZeroes.inl#L1592), [line 1755](CountZeroes.inl#L1755), and [line 1838](CountZeroes.inl#L1838)). Each terminal case explicitly documents that behavior is undefined when no bits are set and returns `bit_width - 1` (`63`, `31`, `15`, or `7`), not the bit width.

### Signed integer handling

The signed overloads (`int64_t`, `int32_t`, `int16_t`, and `int8_t`) cast `Value` to the unsigned integer type of the same width and count zeroes in its raw bit representation. For negative values, the most significant bit is `1`, so `CountLeadingZeroes` and `CountLeadingZeroesCompileTime` return `0`.

### Compile-time evaluation and macros

* [`MAX_BITSCAN_CONSTEXPR`](CountZeroes.hpp#L20) expands to `constexpr` when `MAX_INTRINSICS_ALLOWED_INSIDE_CONSTEXPR` is defined (currently in [Clang.hpp](../Compiling/Configuration/Compiler/Clang.hpp#L53) and [GCC.hpp](../Compiling/Configuration/Compiler/GCC.hpp#L66), and not defined in [VC.hpp](../Compiling/Configuration/Compiler/VC.hpp)), and expands to empty otherwise. Inside `CountLeadingZeroes` and `CountTrailingZeroes`, [`IsConstantEvaluated()`](../Compiling/Polyfills/IsConstantEvaluated.inl#L20) dispatches to the corresponding `*CompileTime` function during constant evaluation (the polyfill returns `false` when `MAX_IS_CONSTANT_EVALUATED_SUPPORTED` is not defined).
* [`MAX_BITSCAN_CONSTEVAL`](CountZeroes.hpp#L26) expands to `consteval` when `MAX_CONSTEVAL_SUPPORTED` is defined, and falls back to `constexpr` otherwise so compile-time evaluation still works on compilers without `consteval`. Currently `MAX_CONSTEVAL_SUPPORTED` is not defined in the compiler configuration headers, so `MAX_BITSCAN_CONSTEVAL` expands to `constexpr`.
* On Clang and GCC, the 16-bit and 8-bit `CountLeadingZeroes` overloads subtract `16` and `24`, respectively, from `__builtin_clz` (which operates on 32-bit `unsigned int`). On MSVC, `_BitScanReverse64` and `_BitScanReverse` write the zero-based bit index to `Position` (counted from the least significant bit, while the return value indicates whether a set bit was found), so `Position` is subtracted from `bit_width - 1` (`63`, `31`, `15`, or `7`).

## Signature

```c++
// CountTrailingZeroes
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint64_t CountTrailingZeroes( const uint64_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint32_t CountTrailingZeroes( const uint32_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint16_t CountTrailingZeroes( const uint16_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint8_t  CountTrailingZeroes( const uint8_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int64_t  CountTrailingZeroes( const int64_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int32_t  CountTrailingZeroes( const int32_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int16_t  CountTrailingZeroes( const int16_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int8_t   CountTrailingZeroes( const int8_t   Value ) noexcept );

// CountLeadingZeroes
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint64_t CountLeadingZeroes( const uint64_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint32_t CountLeadingZeroes( const uint32_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint16_t CountLeadingZeroes( const uint16_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline uint8_t  CountLeadingZeroes( const uint8_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int64_t  CountLeadingZeroes( const int64_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int32_t  CountLeadingZeroes( const int32_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int16_t  CountLeadingZeroes( const int16_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEXPR inline int8_t   CountLeadingZeroes( const int8_t   Value ) noexcept );

// CountTrailingZeroesCompileTime
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint64_t CountTrailingZeroesCompileTime( const uint64_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint32_t CountTrailingZeroesCompileTime( const uint32_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint16_t CountTrailingZeroesCompileTime( const uint16_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint8_t  CountTrailingZeroesCompileTime( const uint8_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int64_t  CountTrailingZeroesCompileTime( const int64_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int32_t  CountTrailingZeroesCompileTime( const int32_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int16_t  CountTrailingZeroesCompileTime( const int16_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int8_t   CountTrailingZeroesCompileTime( const int8_t   Value ) noexcept );

// CountLeadingZeroesCompileTime
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint64_t CountLeadingZeroesCompileTime( const uint64_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint32_t CountLeadingZeroesCompileTime( const uint32_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint16_t CountLeadingZeroesCompileTime( const uint16_t Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline uint8_t  CountLeadingZeroesCompileTime( const uint8_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int64_t  CountLeadingZeroesCompileTime( const int64_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int32_t  CountLeadingZeroesCompileTime( const int32_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int16_t  CountLeadingZeroesCompileTime( const int16_t  Value ) noexcept );
MAX_PURE_DECLARATION( MAX_BITSCAN_CONSTEVAL inline int8_t   CountLeadingZeroesCompileTime( const int8_t   Value ) noexcept );
```

## Parameters

* **Value**
	* The non-zero integer value whose leading or trailing zero bits are counted (`uint64_t`, `uint32_t`, `uint16_t`, `uint8_t`, `int64_t`, `int32_t`, `int16_t`, or `int8_t`). Passing `0` results in undefined behavior.

## Returns

Returns the number of consecutive zero bits from the most significant bit (`CountLeadingZeroes`, `CountLeadingZeroesCompileTime`) or least significant bit (`CountTrailingZeroes`, `CountTrailingZeroesCompileTime`), using the same integer type as `Value`. For non-zero inputs, the result is in `[0, bit_width - 1]`.

## Example

```c++
#include <max/Algorithms/CountZeroes.hpp>

// Runtime usage
const uint8_t byte_value = 0b0011'1000;
const uint8_t leading    = max::Algorithms::CountLeadingZeroes( byte_value );   // 2
const uint8_t trailing   = max::Algorithms::CountTrailingZeroes( byte_value );  // 3

// Signed values use their raw bit representation (MSB set => 0 leading zeroes)
const int8_t signed_value   = static_cast< int8_t >( uint8_t{ 0b1111'1000 } );
const int8_t signed_leading = max::Algorithms::CountLeadingZeroes( signed_value );   // 0
const int8_t signed_trail   = max::Algorithms::CountTrailingZeroes( signed_value );  // 3

// Compile-time usage
static_assert( max::Algorithms::CountLeadingZeroesCompileTime( uint16_t{ 0b0000'0000'1111'1000 } ) == 8, "Expected 8 leading zeroes." );
static_assert( max::Algorithms::CountTrailingZeroesCompileTime( uint32_t{ 0b0000'0000'0000'0000'1111'1111'1111'1000 } ) == 3, "Expected 3 trailing zeroes." );
```

## Implementation

Declarations in `CountZeroes.hpp`:

* [CountTrailingZeroes](CountZeroes.hpp#L36)
* [CountLeadingZeroes](CountZeroes.hpp#L45)
* [CountTrailingZeroesCompileTime](CountZeroes.hpp#L54)
* [CountLeadingZeroesCompileTime](CountZeroes.hpp#L63)

Definitions in `CountZeroes.inl`:

* [CountTrailingZeroes](CountZeroes.inl#L277)
* [CountLeadingZeroes](CountZeroes.inl#L421)
* [CountTrailingZeroesCompileTime](CountZeroes.inl#L574)
* [CountLeadingZeroesCompileTime](CountZeroes.inl#L614)
