#include <cmath>
#include <cstdio>

#include "bond.hpp"
#include "bondpricer.hpp"

static int failures = 0;

static void check(const char *name, double got, double want, double tol) {
    bool ok = std::fabs(got - want) < tol;
    printf("[%s] %-16s got=%.10f want=%.10f\n", ok ? "PASS" : "FAIL", name, got,
           want);
    if (!ok)
        failures++;
}

// Modified duration under continuous compounding:
//   D = sum(t_i * CF_i * e^{-y t_i}) / P
static double analytic_dur(const Bond &b, double y, double price) {
    double num = 0.0;
    for (size_t i = 0; i < b.ts.size(); i++)
        num += b.ts[i] * b.amt[i] * std::exp(-y * b.ts[i]);
    return num / price;
}

int main() {
    BondPricer p;

    // Coupon bond: 5 / 5 / 105 at t = 1, 2, 3; yield 3%.
    {
        Bond b;
        b.ts = {1.0, 2.0, 3.0};
        b.amt = {5.0, 5.0, 105.0};
        double y = 0.03;

        double price = p.price_from_yield(b, y);
        double md = p.mod_dur(b, y);
        check("coupon_price", price, 105.5238247891, 1e-6);
        check("coupon_dur", md, analytic_dur(b, y, price), 1e-9);
    }

    // Zero-coupon bond: 100 at t = 5. Duration must equal maturity.
    {
        Bond b;
        b.ts = {5.0};
        b.amt = {100.0};
        double y = 0.04;

        double price = p.price_from_yield(b, y);
        double md = p.mod_dur(b, y);
        check("zero_price", price, 100.0 * std::exp(-y * 5.0), 1e-9);
        check("zero_dur", md, 5.0, 1e-9);
    }

    printf("\n%s (%d failure%s)\n", failures == 0 ? "ALL TESTS PASSED"
                                                  : "TESTS FAILED",
           failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
