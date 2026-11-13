#include <cctype>
#include "exceptions.h"
#include "treatment/treatment.h"

Icd10Code::Icd10Code(const std::string& code): code(code)
{
    if (!is_valid_format(code))
    {
        throw InvalidDataException("Неверный код МКБ-10: " + code);
    }
}

bool Icd10Code::is_valid_format(const std::string& code)
{
    bool length_ok = code.size() == config::ICD_CATEGORY_LENGTH || code.size() == config::ICD_FULL_LENGTH;
    if (!length_ok)
    {
        return false;
    }
    bool letter_ok = std::isupper(static_cast<unsigned char>(code[0])) != 0;
    std::size_t last_category_index = config::ICD_CATEGORY_LENGTH - 1;
    bool digits_ok = std::isdigit(static_cast<unsigned char>(code[1]))
                     && std::isdigit(static_cast<unsigned char>(code[last_category_index]));
    if (code.size() == config::ICD_CATEGORY_LENGTH)
    {
        return letter_ok && digits_ok;
    }
    bool separator_ok = code[config::ICD_CATEGORY_LENGTH] == config::ICD_SEPARATOR;
    std::size_t subcategory_index = config::ICD_FULL_LENGTH - 1;
    bool subcategory_ok = separator_ok && std::isdigit(static_cast<unsigned char>(code[subcategory_index]));
    return letter_ok && digits_ok && subcategory_ok;
}

bool Icd10Code::is_same_category(const Icd10Code& other) const
{
    return code.compare(0, config::ICD_CATEGORY_LENGTH, other.code, 0, config::ICD_CATEGORY_LENGTH) == 0;
}

const std::string& Icd10Code::get_code() const
{
    return code;
}
