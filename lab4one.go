package main

import (
	"fmt"
	"math"
)

const EPS = 1e-4

// f(x) = cos(x+0.3) - x^2
func f(x float64) float64 {
	return math.Cos(x+0.3) - x*x
}

// f'(x) = -sin(x+0.3) - 2x
func df(x float64) float64 {
	return -math.Sin(x+0.3) - 2*x
}

// phi для положительного корня: x = sqrt(cos(x+0.3))
func phiPositive(x float64) float64 {
	val := math.Cos(x + 0.3)
	if val < 0 {
		return 0.5
	}
	return math.Sqrt(val)
}

// phi для отрицательного корня: x = -sqrt(cos(x+0.3))
func phiNegative(x float64) float64 {
	val := math.Cos(x + 0.3)
	if val < 0 {
		return -0.5
	}
	return -math.Sqrt(val)
}

// Метод половинного деления
func bisection(a, b float64, rootName string) {
	fmt.Printf("\n=== Метод половинного деления (%s) ===\n", rootName)

	if f(a)*f(b) >= 0 {
		fmt.Printf("Корень не отделён на [%.6f, %.6f]\n", a, b)
		return
	}

	type row struct {
		n    int
		a    float64
		b    float64
		diff float64
	}
	table := []row{}

	n := 0
	for (b - a) > EPS {
		table = append(table, row{n, a, b, b - a})
		c := (a + b) / 2
		if f(a)*f(c) < 0 {
			b = c
		} else {
			a = c
		}
		n++
	}

	root := (a + b) / 2

	fmt.Println("N\ta_n\t\tb_n\t\tb_n - a_n")
	for _, r := range table {
		fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", r.n, r.a, r.b, r.diff)
	}
	fmt.Printf("Приближённый корень: %.6f\n", root)
	fmt.Printf("Проверка f(корень) = %.6e\n", f(root))
}

// Метод Ньютона
func newton(x0 float64, rootName string) {
	fmt.Printf("\n=== Метод Ньютона (%s) ===\n", rootName)

	type row struct {
		n    int
		xn   float64
		xnp1 float64
		diff float64
	}
	table := []row{}

	x := x0
	n := 0
	var diff float64

	for {
		fx := f(x)
		dfx := df(x)

		if math.Abs(dfx) < 1e-12 {
			fmt.Println("Производная близка к нулю")
			return
		}

		xNext := x - fx/dfx
		diff = math.Abs(xNext - x)
		table = append(table, row{n, x, xNext, diff})
		x = xNext
		n++

		if diff <= EPS || n >= 100 {
			break
		}
	}

	fmt.Println("N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|")
	for _, r := range table {
		fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", r.n, r.xn, r.xnp1, r.diff)
	}
	fmt.Printf("Корень: %.6f\n", x)
	fmt.Printf("Проверка f(корень) = %.6e\n", f(x))
}

// Метод простых итераций (положительный корень)
func fixedPointPositive() {
	fmt.Println("\n=== Метод простых итераций (положительный корень) ===")

	type row struct {
		n    int
		xn   float64
		xnp1 float64
		diff float64
	}
	table := []row{}

	x := 0.5
	n := 0
	var diff float64

	for {
		xNext := phiPositive(x)

		if math.IsNaN(xNext) {
			fmt.Println("Ошибка: получено NaN, метод расходится")
			return
		}

		diff = math.Abs(xNext - x)
		table = append(table, row{n, x, xNext, diff})
		x = xNext
		n++

		if diff <= EPS || n >= 100 {
			break
		}
	}

	fmt.Println("N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|")
	for _, r := range table {
		fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", r.n, r.xn, r.xnp1, r.diff)
	}
	fmt.Printf("Корень: %.6f\n", x)
	fmt.Printf("Проверка f(корень) = %.6e\n", f(x))
}

// Метод простых итераций (отрицательный корень)
func fixedPointNegative() {
	fmt.Println("\n=== Метод простых итераций (отрицательный корень) ===")

	type row struct {
		n    int
		xn   float64
		xnp1 float64
		diff float64
	}
	table := []row{}

	x := -0.5
	n := 0
	var diff float64

	for {
		xNext := phiNegative(x)

		if math.IsNaN(xNext) {
			fmt.Println("Ошибка: получено NaN, метод расходится")
			return
		}

		diff = math.Abs(xNext - x)
		table = append(table, row{n, x, xNext, diff})
		x = xNext
		n++

		if diff <= EPS || n >= 100 {
			break
		}
	}

	fmt.Println("N\tx_n\t\tx_{n+1}\t\t|x_{n+1} - x_n|")
	for _, r := range table {
		fmt.Printf("%d\t%.6f\t%.6f\t%.6f\n", r.n, r.xn, r.xnp1, r.diff)
	}
	fmt.Printf("Корень: %.6f\n", x)
	fmt.Printf("Проверка f(корень) = %.6e\n", f(x))
}

func main() {
	fmt.Println("==========================================================")
	fmt.Println("Решение уравнения cos(x+0.3) = x^2")
	fmt.Printf("Точность: eps = %.0e\n", EPS)
	fmt.Println("==========================================================")

	// Положительный корень на [0, 1]
	fmt.Println("\n========== ПОЛОЖИТЕЛЬНЫЙ КОРЕНЬ ==========")
	bisection(0.0, 1.0, "положительный корень")
	newton(0.5, "положительный корень")
	fixedPointPositive()

	// Отрицательный корень на [-1, -0.5]
	fmt.Println("\n========== ОТРИЦАТЕЛЬНЫЙ КОРЕНЬ ==========")
	bisection(-1.0, -0.5, "отрицательный корень")
	newton(-0.5, "отрицательный корень")
	fixedPointNegative()

	fmt.Println("\n==========================================================")
	fmt.Println("Программа завершена.")
	fmt.Println("==========================================================")
}
