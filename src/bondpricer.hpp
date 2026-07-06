#pragma once

#include "bond.hpp"

class BondPricer {
  public:
    /// Calc price using yield; assume continuous compounding
    double price_from_yield(Bond &bond, double y) const;

    double mod_dur(Bond &bond, double y) const;
};
