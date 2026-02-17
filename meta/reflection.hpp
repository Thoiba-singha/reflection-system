#ifndef REFLECTION_HPP
#define REFLECTION_HPP

#include <type_traits>
#include <string_view>
#include <iostream>
#include <vector>
#include <string>
#include <memory>

#define RF_REMOVE(...) __VA_ARGS__

namespace meta {

    enum class ReflectType { Struct, Class, Enum, Union, Global };

    template<typename Class, typename T>
    struct MemberInfo {
        std::string_view name;
        T Class::* ptr;
        std::string_view type_name;
    };

    template<typename T>
    struct GlobalMemberInfo {
        std::string_view name;
        T* ptr;
        std::string_view type_name;
    };

    struct GlobalScope {};

    template<typename T> struct TypeInfo { static constexpr bool reflected = false; };
    template<> struct TypeInfo<GlobalScope> {
        static constexpr bool reflected = true;
        static constexpr std::string_view name = "Global Namespace";
        static constexpr ReflectType kind = ReflectType::Global;
    };

    namespace detail {
        template<typename T>
        struct Safety {
            static consteval bool check() { return !std::is_pointer_v<T>; }
            static consteval bool check(std::nullptr_t) { return true; }
            template<typename U> static consteval bool check(std::initializer_list<U>) { return !std::is_pointer_v<T>; }
            template<typename U> static consteval bool check(U&&) { return !std::is_pointer_v<T>; }
        };

        // --- Unlimited Search Logic ---

        // Check if a global exists at index I
        template<int I>
        auto get_g_exists(int) -> decltype(_rf_get_g((GlobalScope*)nullptr, std::integral_constant<int, I>{}), std::true_type{});
        template<int I> auto get_g_exists(...) -> std::false_type;

        // Check if a member exists at index I for type T
        template<typename T, int I>
        auto get_m_exists(int) -> decltype(_rf_get_m((T*)nullptr, std::integral_constant<int, I>{}), std::true_type{});
        template<typename T, int I> auto get_m_exists(...) -> std::false_type;
    }

    /**
     * @brief The Unlimited Inspector
     * Uses Tail-Call Template Recursion. It continues as long as discovery returns true.
     */
    template<typename T, int I = 0>
    void inspect() {
        using Info = TypeInfo<T>;

        // Stop if the base type isn't reflected
        if constexpr (!Info::reflected && !std::is_same_v<T, GlobalScope>) return;

        if constexpr (I == 0) {
            std::cout << "\n\033[1;32m[" << Info::name << "]\033[0m\n";
            if constexpr (Info::kind == ReflectType::Enum) {
                std::cout << "  Values: " << Info::enum_body << "\n";
                return;
            }
        }

        if constexpr (std::is_same_v<T, GlobalScope>) {
            if constexpr (decltype(detail::get_g_exists<I>(0))::value) {
                auto m = _rf_get_g((GlobalScope*)nullptr, std::integral_constant<int, I>{});
                std::cout << "  [Global] " << m.name << " (" << m.type_name << ")\n";
                // Continue to next index only because we found one here
                inspect<T, I + 1>();
            }
            // If not found, recursion stops here (End of Globals)
        }
        else {
            if constexpr (decltype(detail::get_m_exists<T, I>(0))::value) {
                auto m = _rf_get_m((T*)nullptr, std::integral_constant<int, I>{});
                std::cout << "  [Member] " << m.name << " : " << m.type_name << "\n";
                // Continue to next index only because we found one here
                inspect<T, I + 1>();
            }
            // If not found, recursion stops here (End of Members)
        }
    }

} // namespace reflection

// ============================================================
// IV. MACROS
// ============================================================

#define SET_GLOBAL_REFLECTION_ANCHOR static constexpr int _rf_global_anchor = __COUNTER__;

#define RF_VALIDATE_SAFETY(Type, Name, ...) \
    static_assert(meta::detail::Safety<RF_REMOVE Type>::check(__VA_ARGS__), \
    "Safety Error: '" #Name "' must be initialized with 'nullptr' if it is a pointer.");

#define REFLECTED_TYPE_HEAD(Tag, Kind, Name) \
    Tag Name; \
    template<> struct meta::TypeInfo<Name> { \
        static constexpr bool reflected = true; \
        static constexpr std::string_view name = #Name; \
        static constexpr meta::ReflectType kind = meta::ReflectType::Kind; \
        static constexpr std::string_view enum_body = ""; \
    };

#define VSTRUCT(Name) REFLECTED_TYPE_HEAD(struct, Struct, Name) struct Name { \
    using self_type = Name; static constexpr int _rf_anchor = __COUNTER__;

#define VCLASS(Name) REFLECTED_TYPE_HEAD(class, Class, Name) class Name { \
    public: using self_type = Name; static constexpr int _rf_anchor = __COUNTER__;

#define VUNION(Name) REFLECTED_TYPE_HEAD(union, Union, Name) union Name { \
    using self_type = Name; static constexpr int _rf_anchor = __COUNTER__;

#define FIELD(Type, Name, ...) \
    RF_REMOVE Type Name __VA_OPT__(= __VA_ARGS__); \
    RF_VALIDATE_SAFETY(Type, Name __VA_OPT__(, __VA_ARGS__)) \
    friend auto _rf_get_m(self_type*, std::integral_constant<int, __COUNTER__ - _rf_anchor - 1>) { \
        return meta::MemberInfo<self_type, RF_REMOVE Type>{ #Name, &self_type::Name, #Type }; \
    }


#define G_FIELD(Type, Name, ...) \
    RF_REMOVE Type Name __VA_OPT__(= __VA_ARGS__); \
    RF_VALIDATE_SAFETY(Type, Name __VA_OPT__(, __VA_ARGS__)) \
    inline auto _rf_get_g(meta::GlobalScope*, std::integral_constant<int, __COUNTER__ - _rf_global_anchor - 1>) { \
        return meta::GlobalMemberInfo<RF_REMOVE Type>{ #Name, &Name, #Type }; \
    }

#define VENUM(Name, ...) \
    enum class Name { __VA_ARGS__ }; \
    template<> struct meta::TypeInfo<Name> { \
        static constexpr bool reflected = true; \
        static constexpr std::string_view name = #Name; \
        static constexpr meta::ReflectType kind = meta::ReflectType::Enum; \
        static constexpr std::string_view enum_body = #__VA_ARGS__; \
    };

#endif