#ifndef STAFF_H
#define STAFF_H

#include <string>
#include "core/core.h"

class Specialization
{
public:
    Specialization(const std::string& code, const std::string& name, int slot_minutes, bool requires_referral);

    int slots_in(const TimeInterval& interval) const;

    int get_slot_minutes() const;

private:
    std::string code;
    std::string name;
    int slot_minutes;
    bool requires_referral;
};

#endif
