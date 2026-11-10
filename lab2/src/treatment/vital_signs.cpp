#include "treatment/treatment.h"

VitalSigns::VitalSigns(double temperature, int systolic, int diastolic, int pulse):
    temperature(temperature), systolic(systolic), diastolic(diastolic), pulse(pulse)
{
}

bool VitalSigns::has_fever() const
{
    return temperature > config::FEVER_THRESHOLD_C;
}

bool VitalSigns::is_hypertensive() const
{
    return systolic >= config::HYPERTENSION_SYSTOLIC || diastolic >= config::HYPERTENSION_DIASTOLIC;
}
