#include "Object.h"

int getDigitsFrom(int value) {
    int number = value;
    int total = 0;
    while (number > 0) {
        number = number / 10;
        total++;
    }
    return total;
}

int CombineHashCode(int value, int other) {
    int hash = 821;
    hash = hash * 31 + value;
    hash = hash * 31 + other;
    return hash;
}

int hashCode_Int(int value) {
    return value;
}

int hashCode_Float(float value) {
    int integerPart = (int)value;

    float FractionPart = value - integerPart;
    int FractionInt = (int)FractionPart;

    int intDigits = getDigitsFrom(integerPart);
    int fractionDigits = getDigitsFrom(FractionInt);

    int hashCode = integerPart;
    hashCode = CombineHashCode(hashCode, FractionInt);
    hashCode = CombineHashCode(hashCode, intDigits);
    hashCode = CombineHashCode(hashCode, fractionDigits);
    return hashCode;
}

int hashCode(struct Object object) {
    if (object.Type == TYPE_INT) {
        return hashCode_Int(*(int*)object.value);
    }
    if (object.Type == TYPE_FLOAT) {
        return hashCode_Float(*(float*)object.value);
    }
    return 0;
}
