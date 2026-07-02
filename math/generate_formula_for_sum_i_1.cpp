from fractions import Fraction

def factorial(n):
    result = 1
    for i in range(2, n+1):
        result *= i
    return result

def binomial(n, k):
    return factorial(n) // (factorial(k) * factorial(n - k))

def bernoulli_numbers(n):
    A = [Fraction(0)] * (n + 1)
    B = []

    for m in range(n + 1):
        A[m] = Fraction(1, m + 1)
        for j in range(m, 0, -1):
            A[j - 1] = j * (A[j - 1] - A[j])
        B.append(A[0])
    return B

def power_sum_formula(k):
    B = bernoulli_numbers(k)
    terms = []

    for j in range(k + 1):
        bj = B[j]
        if bj == 0:
            continue

        binom = binomial(k + 1, j)
        coeff = Fraction(binom) * bj / Fraction(k + 1)

        power = k + 1 - j
        if coeff == 0:
            continue

        if coeff.denominator == 1:
            coeff_str = f"{coeff.numerator}" if abs(coeff.numerator) != 1 else ("-" if coeff.numerator < 0 else "")
        else:
            coeff_str = f"({coeff})"

        if power == 0:
            term = f"{coeff_str}"
        elif power == 1:
            term = f"{coeff_str}*n"
        else:
            term = f"{coeff_str}*n^{power}"

        terms.append(term)

    equation = " + ".join(terms).replace("+ -", "- ")
    return f"sum(i^({k}), i=1..n) = {equation}"

def evaluate_sum(k, n):
    B = bernoulli_numbers(k)
    total = Fraction(0)

    for j in range(k + 1):
        bj = B[j]
        if bj == 0:
            continue
        binom = binomial(k + 1, j)
        coeff = Fraction(binom) * bj / Fraction(k + 1)
        total += coeff * n**(k + 1 - j)
    return total

# Example:
k = 5
n = 20

equation = power_sum_formula(k)
value = evaluate_sum(k, n)

print(equation)
print(f"For n = {n}, the sum is {value} or approx {float(value):.6f}")
