#pragma once

#include <variant>
#include <optional>
#include <functional>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include <string>

namespace velaryon::core {

// ---------------------------------------------------------------------------
// Tags de construction — permettent la désambiguïsation lorsque T et E
// seraient de types convertibles entre eux.
// ---------------------------------------------------------------------------
struct ok_tag_t {
    explicit constexpr ok_tag_t() = default;
};
struct err_tag_t {
    explicit constexpr err_tag_t() = default;
};

inline constexpr ok_tag_t ok_tag{};
inline constexpr err_tag_t err_tag{};

// ---------------------------------------------------------------------------
// Exception levée en cas de déréférencement illégitime (unwrap sur Err,
// unwrap_err sur Ok). Analogue au panic! de Rust.
// ---------------------------------------------------------------------------
class bad_result_access : public std::logic_error {
   public:
    using std::logic_error::logic_error;
};

// ---------------------------------------------------------------------------
// Wrappers légers Ok<T> et Err<E> — facilitent la construction fluide :
//   return Ok(42);
//   return Err(std::string{"échec"});
// ---------------------------------------------------------------------------
template <typename T>
struct Ok {
    T value;
    template <typename U = T>
    explicit constexpr Ok(U&& v) : value(std::forward<U>(v)) {}
};

template <typename E>
struct Err {
    E value;
    template <typename U = E>
    explicit constexpr Err(U&& v) : value(std::forward<U>(v)) {}
};

// Déduction d'arguments (CTAD, C++17)
template <typename T>
Ok(T) -> Ok<std::decay_t<T>>;
template <typename E>
Err(E) -> Err<std::decay_t<E>>;

// ---------------------------------------------------------------------------
// Result<T, E>
// ---------------------------------------------------------------------------
template <typename T, typename E>
class Result {
    static_assert(!std::is_same_v<T, E>,
                  "T et E doivent différer afin de garantir la "
                  "désambiguïsation du variant discriminant.");

   public:
    using value_type = T;
    using error_type = E;

    // --- Constructeurs ----------------------------------------------------
    constexpr Result(Ok<T> ok) : storage_(std::in_place_index<0>,
                                          std::move(ok.value)) {}
    constexpr Result(Err<E> err) : storage_(std::in_place_index<1>,
                                            std::move(err.value)) {}

    template <typename... Args>
    constexpr Result(ok_tag_t, Args&&... args)
        : storage_(std::in_place_index<0>, std::forward<Args>(args)...) {}

    template <typename... Args>
    constexpr Result(err_tag_t, Args&&... args)
        : storage_(std::in_place_index<1>, std::forward<Args>(args)...) {}

    // --- Interrogation d'état --------------------------------------------
    [[nodiscard]] constexpr bool is_ok() const noexcept {
        return storage_.index() == 0;
    }
    [[nodiscard]] constexpr bool is_err() const noexcept {
        return storage_.index() == 1;
    }
    explicit constexpr operator bool() const noexcept { return is_ok(); }

    // --- Accès checké (lève bad_result_access si incohérence) ------------
    constexpr const T& unwrap() const& {
        if (is_err())
            throw bad_result_access("unwrap() appelé sur une variante Err");
        return std::get<0>(storage_);
    }
    constexpr T&& unwrap() && {
        if (is_err())
            throw bad_result_access("unwrap() appelé sur une variante Err");
        return std::get<0>(std::move(storage_));
    }

    constexpr const E& unwrap_err() const& {
        if (is_ok())
            throw bad_result_access("unwrap_err() appelé sur une variante Ok");
        return std::get<1>(storage_);
    }

    // --- Accès avec valeur par défaut ------------------------------------
    template <typename U>
    constexpr T unwrap_or(U&& fallback) const& {
        return is_ok() ? std::get<0>(storage_)
                       : static_cast<T>(std::forward<U>(fallback));
    }

    template <typename F>
    constexpr T unwrap_or_else(F&& f) const& {
        static_assert(std::is_invocable_r_v<T, F, const E&>,
                      "Le foncteur doit être invocable (const E&) -> T.");
        return is_ok() ? std::get<0>(storage_)
                       : std::invoke(std::forward<F>(f),
                                     std::get<1>(storage_));
    }

    // --- Conversions vers std::optional ----------------------------------
    [[nodiscard]] constexpr std::optional<T> ok() const& {
        return is_ok() ? std::optional<T>(std::get<0>(storage_))
                       : std::nullopt;
    }
    [[nodiscard]] constexpr std::optional<E> err() const& {
        return is_err() ? std::optional<E>(std::get<1>(storage_))
                        : std::nullopt;
    }

    // --- Combinators monadiques ------------------------------------------
    // map : (T -> U) transforme la variante Ok, propage Err inchangée.
    template <typename F>
    constexpr auto map(F&& f) const&
        -> Result<std::invoke_result_t<F, const T&>, E> {
        using U = std::invoke_result_t<F, const T&>;
        if (is_ok())
            return Result<U, E>(ok_tag,
                                std::invoke(std::forward<F>(f),
                                            std::get<0>(storage_)));
        return Result<U, E>(err_tag, std::get<1>(storage_));
    }

    // map_err : (E -> F) transforme la variante Err, propage Ok inchangée.
    template <typename F>
    constexpr auto map_err(F&& f) const&
        -> Result<T, std::invoke_result_t<F, const E&>> {
        using G = std::invoke_result_t<F, const E&>;
        if (is_err())
            return Result<T, G>(err_tag,
                                std::invoke(std::forward<F>(f),
                                            std::get<1>(storage_)));
        return Result<T, G>(ok_tag, std::get<0>(storage_));
    }

    // and_then : (T -> Result<U, E>) — composition monadique (bind).
    template <typename F>
    constexpr auto and_then(F&& f) const&
        -> std::invoke_result_t<F, const T&> {
        using Ret = std::invoke_result_t<F, const T&>;
        static_assert(std::is_same_v<typename Ret::error_type, E>,
                      "and_then doit préserver le type d'erreur E.");
        if (is_ok())
            return std::invoke(std::forward<F>(f), std::get<0>(storage_));
        return Ret(err_tag, std::get<1>(storage_));
    }

    // or_else : (E -> Result<T, F>) — récupération d'erreur.
    template <typename F>
    constexpr auto or_else(F&& f) const&
        -> std::invoke_result_t<F, const E&> {
        using Ret = std::invoke_result_t<F, const E&>;
        static_assert(std::is_same_v<typename Ret::value_type, T>,
                      "or_else doit préserver le type de valeur T.");
        if (is_err())
            return std::invoke(std::forward<F>(f), std::get<1>(storage_));
        return Ret(ok_tag, std::get<0>(storage_));
    }

    // --- Pattern matching (visiteur) -------------------------------------
    template <typename FOk, typename FErr>
    constexpr auto match(FOk&& on_ok, FErr&& on_err) const& {
        return is_ok()
                   ? std::invoke(std::forward<FOk>(on_ok),
                                 std::get<0>(storage_))
                   : std::invoke(std::forward<FErr>(on_err),
                                 std::get<1>(storage_));
    }

   private:
    std::variant<T, E> storage_;
};

// ---------------------------------------------------------------------------
// Macro TRY — pendant de l'opérateur `?` de Rust. Propage l'erreur,
// extrait la valeur. À n'employer qu'au sein de fonctions retournant
// elles-mêmes un Result compatible.
// Nécessite l'extension GNU statement-expressions (GCC/Clang).
// ---------------------------------------------------------------------------
#if defined(__GNUC__) || defined(__clang__)
#define TRY(expr)                                     \
    ({                                                \
        auto&& _tmp_res = (expr);                     \
        if (_tmp_res.is_err())                        \
            return ::core::Err(_tmp_res.unwrap_err());\
        std::move(_tmp_res).unwrap();                 \
    })
#endif

}  // namespace velaryon::core