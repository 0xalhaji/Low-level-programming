#include <utility>   // std::pair
#include <cmath>     // std::isfinite (optional defensive check)

/**
 * @brief Converts a length from centimetres to metres and kilometres.
 *
 * @param cm  Length in centimetres. Must be a non-negative finite value.
 *            The function does not perform range checking; the caller is
 *            responsible for validating input if required.
 *
 * @return A std::pair<double, double> where
 *         - first  = length in metres   (cm / 100.0)
 *         - second = length in kilometres (cm / 100000.0)
 *
 * @note  All arithmetic is performed with double-precision floating-point
 *        to avoid the classic integer-division trap (e.g. 150 / 100 == 1).
 *        Never write cm / 100 or cm / 100000 without a floating-point operand.
 *
 * @complexity O(1)
 */
std::pair<double, double> convertCm(double cm)
{
    // TODO: implement the conversion.
    // Remember: use 100.0 and 100000.0 (or equivalent floating-point literals)
    // so that the division is performed in floating-point arithmetic.

    return {cm / 100.0, cm /100000.0};
}
