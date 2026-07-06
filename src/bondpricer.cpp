#include <cmath>
#include <vector>

#include "ad.hpp"
#include "bond.hpp"
#include "bondpricer.hpp"

void price_inner(const BondPricer &, Bond &, double, double &);

double BondPricer::price_from_yield(Bond &bond, double y) const {
    double pv{0.0};
    price_inner(*this, bond, y, pv);
    return pv;
}

double BondPricer::mod_dur(Bond &bond, double y) const {
    // Differentiate price_inner directly: the primal pass fills `price`
    // through the duplicated out-argument (shadow seeded to 1.0), so the
    // pricing loop runs only once for both price and dP/dy.
    double price{0.0};
    double d_price{1.0};
    auto dpdy = __enzyme_autodiff<double>(
        (void *)price_inner, enzyme_const, this, enzyme_const, &bond, y,
        enzyme_dup, &price, &d_price);
    return -dpdy / price;
}

void price_inner(const BondPricer &pricer, Bond &bond, double y, double &out) {
    double pv{0.0};
    for (size_t i = 0; i < bond.amt.size(); i++) {
        pv += std::exp(-y * bond.ts[i]) * bond.amt[i];
    }
    out = pv;
}
