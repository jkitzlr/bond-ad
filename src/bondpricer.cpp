#include <cmath>
#include <vector>

#include "ad.hpp"
#include "bond.hpp"
#include "bondpricer.hpp"

double wrapper(const BondPricer &, Bond &, double);
void price_inner(const BondPricer &, Bond &, double, double &);

double BondPricer::price_from_yield(Bond &bond, double y) const {
    double pv{0.0};
    price_inner(*this, bond, y, pv);
    return pv;
}

double BondPricer::mod_dur(Bond &bond, double y) const {
    double price = price_from_yield(bond, y);
    auto dpdy = __enzyme_autodiff<double>((void *)wrapper, enzyme_const, this,
                                          enzyme_const, &bond, y);
    return -dpdy / price;
}

void price_inner(const BondPricer &pricer, Bond &bond, double y, double &out) {
    double pv{0.0};
    for (size_t i = 0; i < bond.amt.size(); i++) {
        pv += std::exp(-y * bond.ts[i]) * bond.amt[i];
    }
    out = pv;
}

double wrapper(const BondPricer &pricer, Bond &bond, double y) {
    return pricer.price_from_yield(bond, y);
}
