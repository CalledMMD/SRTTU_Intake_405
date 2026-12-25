#include "NationalCard.h"
#include "Student.h"

NationalCard::NationalCard(const std::string& cardNumber)
    : cardNumber(cardNumber) {
}

std::string NationalCard::getCardNumber() const {
    return cardNumber;
}

std::string NationalCard::getType() const {
    return "NationalCard";
}

std::string NationalCard::describe() const {
    return "National Card Number: " + cardNumber;
}

bool NationalCard::isValid(const Student& student) const {
    if (cardNumber.length() != 10) {
        return false;
    }

    for (char digit : cardNumber) {
        if (digit < '0' || digit > '9') {
            return false;
        }
    }

    return cardNumber == student.getNationalId();
}