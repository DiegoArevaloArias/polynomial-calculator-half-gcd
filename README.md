# Polynomial Calculator with Half-GCD

An interactive C++ calculator for exact polynomial arithmetic with rational coefficients. Its main feature is the **Half-GCD algorithm** for computing the GCD and the Bézout coefficients.

Project for *Abstract and Computational Algebra*, Universidad Nacional de Colombia (2025).
Team: Sebastián Adame Torres, Diego Alejandro Arévalo Arias, Yeferson Arley Getial Cuestas, Jaime Andrés Macías Sánchez.

## Features

| Option | Operation | How it works |
|---|---|---|
| `s` / `r` | Addition and subtraction | Coefficient-wise arithmetic in ℚ |
| `m` | Multiplication | **Karatsuba**, divide and conquer |
| `/` | Division | Long division, returns the quotient and remainder |
| `g` | GCD and Bézout coefficients | **Half-GCD** with 2×2 polynomial matrices |
| `e` | Evaluation | Exact evaluation at a rational $`x`$, such as `3/4` |
| `d` / `i` | Derivative and integral | Symbolic, with exact rational coefficients |

All coefficients are exact fractions. They are reduced with binary GCD (Stein's algorithm), so the results never have floating-point error. Memory is managed by hand with dynamic allocation.

## Half-GCD in short

The classical Euclidean algorithm takes $`O(n^2)`$ operations. Half-GCD recursively works on only the high-degree halves of the polynomials. It builds the product of the quotient matrices

```math
T_k = \begin{pmatrix} 0 & 1 \\ 1 & -q_k \end{pmatrix}
```

and applies it to the full pair, so it skips many intermediate remainders. Together with fast multiplication it reaches subquadratic complexity. The final matrix gives $`S(x)`$ and $`T(x)`$ such that

```math
\gcd(U, V) = S(x)\,U(x) + T(x)\,V(x).
```

## Example

```
Ingrese el primer Polinomio  : x^3 - 1
Ingrese el segundo Polinomio : x^2 - 1

MCD(U(x),V(x)) = S(x)*U(x) + T(X)*V(x)

MCD(U,V) : x - 1
Coeficientes de Bezout :
S(X) : 1
T(X) : -x
```

Check: $`1\cdot(x^3-1) - x\,(x^2-1) = x - 1`$. ✔️

## Build and run

```bash
g++ -O2 proyecto.cpp -o proyecto
./proyecto
```

Write polynomials as `3x^2 - 1/2x + 5`. The interface is in Spanish.

The original notebook `ProyectoAlgebra.ipynb` writes, compiles and runs the same source, so you can also run it in Google Colab.

## Code organization

`proyecto.cpp` is grouped into:
- user interface and menu
- fraction arithmetic (binary GCD, LCM, simplification)
- polynomial helpers (degree, copy, shift, split)
- core operations (addition, Karatsuba, division, evaluation, derivative, integral)
- polynomial matrices and Half-GCD (`halfGCD`, `MGCD`)
- parsing and printing
