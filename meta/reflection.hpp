#pragma once
/*
        ============= reflection.hpp  —  MSVC / GCC / Clang  (C++17++) ==============

           ================================ COMMA PROBLEM ============================

           The C preprocessor splits macro arguments on commas before it sees <>.
           So example  array<type, size> || map<string, int>  is always two tokens to the preprocessor.
           No macro can shield this — it is a fundamental preprocessor limitation.
          
           Solution: FIELD_T(alias, name, full_type...)
             alias  = the using-name (first arg,  no commas)
             name   = the field name (second arg, no commas)
             ...    = the actual type (everything after — commas are fine here
                      because __VA_ARGS__ gobbles the rest)
          
           Examples:
             FIELD_T(ScoreMap,  scores,  std::map<std::string, int>)
             FIELD_T(Arr,      arr, std::array<float, 4>)
             FIELD(int, hp)                          // single-param types: no alias needed

           ===========================================================================
*/

#include <type_traits>
#include <memory>
#include <vector>
#include <array>
#include <string>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <deque>
#include <list>
#include <forward_list>
#include <cstddef>

// =======================================================
// C++17 ++ PORTABILITY SHIM
// =======================================================
template<typename T>
struct remove_cvref {
    using type = std::remove_cv_t<std::remove_reference_t<T>>;
};
template<typename T>
using remove_cvref_t = typename remove_cvref<T>::type;

// =======================================================
// UNSAFE DETECTION
// =======================================================
template<typename T> constexpr bool is_raw_ptr_v = std::is_pointer_v<T>;
template<typename T> constexpr bool is_ref_v = std::is_reference_v<T>;
template<typename T> constexpr bool is_c_array_v = std::is_array_v<T>;
template<typename T> constexpr bool is_unsafe_type_v = is_ref_v<T> || is_c_array_v<T>;

// =======================================================
// SAFE WRAPPER TRAIT
// =======================================================
template<typename T> struct is_safe_wrapper : std::false_type {};

// ownership
template<typename T> struct is_safe_wrapper<std::unique_ptr<T>> : std::true_type {};
template<typename T> struct is_safe_wrapper<std::shared_ptr<T>> : std::true_type {};

// string
template<>           struct is_safe_wrapper<std::string> : std::true_type {};
template<typename C, typename T, typename A>
struct is_safe_wrapper<std::basic_string<C, T, A>> : std::true_type {};

// sequence
template<typename T, typename A>
struct is_safe_wrapper<std::vector<T, A>> : std::true_type {};
template<typename T, size_t N>
struct is_safe_wrapper<std::array<T, N>> : std::true_type {};
template<typename T, typename A>
struct is_safe_wrapper<std::deque<T, A>> : std::true_type {};
template<typename T, typename A>
struct is_safe_wrapper<std::list<T, A>> : std::true_type {};
template<typename T, typename A>
struct is_safe_wrapper<std::forward_list<T, A>> : std::true_type {};

// ordered associative
template<typename K, typename V, typename C, typename A>
struct is_safe_wrapper<std::map<K, V, C, A>> : std::true_type {};
template<typename K, typename C, typename A>
struct is_safe_wrapper<std::set<K, C, A>> : std::true_type {};
template<typename K, typename V, typename C, typename A>
struct is_safe_wrapper<std::multimap<K, V, C, A>> : std::true_type {};
template<typename K, typename C, typename A>
struct is_safe_wrapper<std::multiset<K, C, A>> : std::true_type {};

// unordered associative
template<typename K, typename V, typename H, typename E, typename A>
struct is_safe_wrapper<std::unordered_map<K, V, H, E, A>> : std::true_type {};
template<typename K, typename H, typename E, typename A>
struct is_safe_wrapper<std::unordered_set<K, H, E, A>> : std::true_type {};
template<typename K, typename V, typename H, typename E, typename A>
struct is_safe_wrapper<std::unordered_multimap<K, V, H, E, A>> : std::true_type {};
template<typename K, typename H, typename E, typename A>
struct is_safe_wrapper<std::unordered_multiset<K, H, E, A>> : std::true_type {};

// =======================================================
// COMPILE-TIME CHECKS
// =======================================================
template<typename T>
constexpr bool check_plain_field_v =
!is_unsafe_type_v<T> || is_safe_wrapper<T>::value;

template<typename T, typename Init>
constexpr bool check_ptr_init_v =
!std::is_pointer_v<T> ||
std::is_same_v<remove_cvref_t<Init>, std::nullptr_t>;

// =======================================================
// FIELD  —  simple types (no comma in the type)
// =======================================================
#define FIELD2(type, name)                                               \
    static_assert(check_plain_field_v<type>,                             \
        "Memory-unsafe field type: " #type " " #name);                   \
    static_assert(!std::is_pointer_v<type>,                              \
        "Raw pointer must be explicitly initialized: " #name);           \
    type name;

#define FIELD3(type, name, init)                                         \
    static_assert(check_plain_field_v<type>,                             \
        "Memory-unsafe field type: " #type " " #name);                   \
    static_assert(check_ptr_init_v<type, decltype(init)>,                \
        "Raw pointer must be initialized with nullptr: " #name);         \
    type name = init;

#define EXPAND(x)                             x
#define _GET_MACRO(_1, _2, _3, NAME, ...)     NAME
#define FIELD(...)                            EXPAND(_GET_MACRO(__VA_ARGS__, FIELD3, FIELD2)(__VA_ARGS__))

// =======================================================
// FIELD_T  —  types that contain commas (map, array, …)
// =======================================================
// Signature:  FIELD_T(alias, name, type_with_commas…)
//   alias  → becomes a using-declaration inside the struct
//   name   → the actual member name
//   …      → the full type (commas land in __VA_ARGS__)
//
// We declare the alias first, then re-use plain FIELD with it.

#define FIELD_T(alias, name, ...)             \
    using alias = __VA_ARGS__;                \
    FIELD(alias, name)
