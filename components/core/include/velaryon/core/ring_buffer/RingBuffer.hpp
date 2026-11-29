#pragma once

#include <array>
#include <cstddef>
#include <string>
#include <utility>

#include "velaryon/core/result.hpp"

namespace velaryon::core::ring_buffer {

/**
 * @brief Buffer circulaire de capacité fixe.
 *
 * Les N emplacements sont alloués une fois (std::array) : push() n'alloue
 * jamais. Une fois plein, push() écrase l'élément le plus ancien.
 * L'index 0 désigne l'élément le plus ancien, size() - 1 le plus récent.
 *
 * Pas de synchronisation interne : le propriétaire protège l'accès si le
 * buffer est partagé entre threads.
 * C++ standard uniquement (aucune dépendance Qt).
 *
 * @tparam T Type des éléments (constructible par défaut).
 * @tparam N Capacité (strictement positive).
 */
template <typename T, std::size_t N>
class RingBuffer {
    static_assert(N > 0, "La capacité d'un RingBuffer doit être strictement positive.");

public:
    /// @brief Ajoute un élément ; écrase le plus ancien si le buffer est plein.
    void push(T value)
    {
        m_slots[m_next] = std::move(value);
        m_next = (m_next + 1) % N;
        if (m_size < N) {
            ++m_size;
        }
    }

    /// @brief Nombre d'éléments présents.
    std::size_t size() const { return m_size; }

    /// @brief Indique si le buffer est vide.
    bool empty() const { return m_size == 0; }

    /// @brief Capacité maximale.
    static constexpr std::size_t capacity() { return N; }

    /**
     * @brief Élément d'index donné (0 = plus ancien).
     * @return Ok(copie de l'élément) ou Err si l'index est hors limites.
     */
    Result<T, std::string> at(std::size_t index) const
    {
        if (index >= m_size) {
            return Result<T, std::string>(err_tag, std::string("Index hors du buffer circulaire."));
        }
        return Result<T, std::string>(ok_tag, m_slots[slotOf(index)]);
    }

    /// @brief Élément le plus récent. @return Ok(copie) ou Err si le buffer est vide.
    Result<T, std::string> latest() const
    {
        if (m_size == 0) {
            return Result<T, std::string>(err_tag, std::string("Buffer circulaire vide."));
        }
        return at(m_size - 1);
    }

    /// @brief Appelle f sur chaque élément, du plus ancien au plus récent.
    template <typename F>
    void forEach(F&& f) const
    {
        for (std::size_t i = 0; i < m_size; ++i) {
            f(m_slots[slotOf(i)]);
        }
    }

    /// @brief Vide le buffer (les emplacements restent alloués).
    void clear()
    {
        m_next = 0;
        m_size = 0;
    }

private:
    std::size_t slotOf(std::size_t index) const { return (m_next + N - m_size + index) % N; }

    /// Possède les N éléments par valeur (alloués une fois, jamais réalloués).
    std::array<T, N> m_slots{};
    std::size_t m_next = 0;
    std::size_t m_size = 0;
};

} // namespace velaryon::core::ring_buffer
