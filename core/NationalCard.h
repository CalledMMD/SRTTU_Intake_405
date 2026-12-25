#ifndef NATIONAL_CARD_H
#define NATIONAL_CARD_H

#include "Document.h"

#include <string>

class NationalCard : public Document {
private:
    std::string cardNumber;

public:
    explicit NationalCard(const std::string& cardNumber);

    std::string getCardNumber() const;

    std::string getType() const override;
    std::string describe() const override;
    bool isValid(const Student& student) const override;
};

#endif