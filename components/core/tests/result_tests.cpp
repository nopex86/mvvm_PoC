// Tests de velaryon::core::Result (sans Qt).
// Reprend l'exemple de l'ancien src/core/result/unit-test.cpp (équation du second degré)
// sous forme de vérifications.

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

#include "velaryon/core/result.hpp"

namespace {

int failures = 0;

void check(bool condition, const char* expression, int line)
{
    if (!condition) {
        std::printf("ÉCHEC ligne %d : %s\n", line, expression);
        ++failures;
    }
}

#define CHECK(...) check(static_cast<bool>(__VA_ARGS__), #__VA_ARGS__, __LINE__)

using velaryon::core::Err;
using velaryon::core::Ok;
using velaryon::core::Result;

struct Roots {
    double x1;
    double x2;
};

Result<Roots, std::string> solveQuadratic(double a, double b, double c)
{
    if (std::abs(a) < 1e-12)
        return Err(std::string{"Coefficient dominant nul"});
    const double delta = b * b - 4.0 * a * c;
    if (delta < 0.0)
        return Err(std::string{"Discriminant négatif"});
    const double sqrtDelta = std::sqrt(delta);
    return Ok(Roots{(-b - sqrtDelta) / (2.0 * a), (-b + sqrtDelta) / (2.0 * a)});
}

Result<double, std::string> weightedSum(double a, double b, double c, double w)
{
    return solveQuadratic(a, b, c).map([w](const Roots& r) { return w * (r.x1 + r.x2); });
}

bool near(double lhs, double rhs) { return std::abs(lhs - rhs) < 1e-9; }

} // namespace

int main()
{
    // Succès : x² - 3x + 2 = 0 -> racines 1 et 2.
    const Result<Roots, std::string> roots{solveQuadratic(1.0, -3.0, 2.0)};
    CHECK(roots.is_ok());
    CHECK(static_cast<bool>(roots));
    CHECK(near(roots.unwrap().x1, 1.0));
    CHECK(near(roots.unwrap().x2, 2.0));

    // Erreurs circonstanciées.
    const Result<Roots, std::string> degenerate{solveQuadratic(0.0, 1.0, 1.0)};
    CHECK(degenerate.is_err());
    CHECK(degenerate.unwrap_err() == "Coefficient dominant nul");
    const Result<Roots, std::string> complex{solveQuadratic(1.0, 0.0, 1.0)};
    CHECK(complex.unwrap_err() == "Discriminant négatif");

    // Valeur de repli et transformation.
    CHECK(near(degenerate.map([](const Roots& r) { return r.x1; }).unwrap_or(-1.0), -1.0));
    CHECK(near(weightedSum(1.0, -3.0, 2.0, 0.5).unwrap(), 1.5));
    CHECK(weightedSum(0.0, 1.0, 1.0, 0.5).is_err());

    // match : une seule branche exécutée.
    const int branch = roots.match([](const Roots&) { return 1; }, [](const std::string&) { return 2; });
    CHECK(branch == 1);

    if (failures == 0) {
        std::printf("result_tests : OK\n");
        return EXIT_SUCCESS;
    }
    return EXIT_FAILURE;
}
