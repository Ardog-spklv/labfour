package main

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
)

func isNumber(s string) bool {
	if len(s) == 0 {
		return false
	}
	for _, c := range s {
		if c < '0' || c > '9' {
			return false
		}
	}
	return true
}

func inputData() (int, []string, [][]int) {
	scanner := bufio.NewScanner(os.Stdin)

	var n int
	var names []string
	var votes [][]int

	// Ввод количества кандидатов
	fmt.Print("Введите количество кандидатов: ")
	for {
		scanner.Scan()
		input := scanner.Text()
		if !isNumber(input) {
			fmt.Print("Ошибка! Введите число: ")
			continue
		}
		n, _ = strconv.Atoi(input)
		if n >= 2 {
			break
		}
		fmt.Print("Ошибка! Количество кандидатов должно быть не менее 2: ")
	}

	// Ввод имён кандидатов
	names = make([]string, n)
	fmt.Println("\nВведите имена кандидатов:")
	for i := 0; i < n; i++ {
		fmt.Printf("Кандидат %d: ", i+1)
		scanner.Scan()
		names[i] = scanner.Text()
	}

	// Ввод количества групп избирателей
	var groups int
	fmt.Print("\nВведите количество групп избирателей с одинаковыми предпочтениями: ")
	for {
		scanner.Scan()
		input := scanner.Text()
		if !isNumber(input) {
			fmt.Print("Ошибка! Введите число: ")
			continue
		}
		groups, _ = strconv.Atoi(input)
		if groups >= 1 {
			break
		}
		fmt.Print("Ошибка! Введите положительное число: ")
	}

	total := 0

	// Ввод предпочтений для каждой группы
	for g := 0; g < groups; g++ {
		var cnt int
		fmt.Printf("\nГруппа %d, количество избирателей: ", g+1)
		for {
			scanner.Scan()
			input := scanner.Text()
			if !isNumber(input) {
				fmt.Print("Ошибка! Введите число: ")
				continue
			}
			cnt, _ = strconv.Atoi(input)
			if cnt >= 1 {
				break
			}
			fmt.Print("Ошибка! Введите положительное число (>= 1): ")
		}

		fmt.Println("Введите ранжирование кандидатов (от предпочтительного к менее предпочтительному):")
		fmt.Print("Доступные кандидаты: ")
		for _, name := range names {
			fmt.Print(name, " ")
		}
		fmt.Println()

		order := make([]int, n)
		used := make([]bool, n)

		for pos := 0; pos < n; pos++ {
			fmt.Printf("Место %d: ", pos+1)
			scanner.Scan()
			candidateName := scanner.Text()

			idx := -1
			for i, name := range names {
				if name == candidateName {
					idx = i
					break
				}
			}

			if idx == -1 || used[idx] {
				fmt.Println("Ошибка! Неверное имя кандидата или кандидат уже выбран. Повторите ввод.")
				pos--
				continue
			}

			order[pos] = idx
			used[idx] = true
		}

		for i := 0; i < cnt; i++ {
			vote := make([]int, n)
			copy(vote, order)
			votes = append(votes, vote)
		}
		total += cnt
	}

	fmt.Printf("\nВсего избирателей: %d\n", total)
	return n, names, votes
}

func calcBorda(n int, votes [][]int) []int {
	scores := make([]int, n)
	for _, v := range votes {
		for pos, c := range v {
			scores[c] += n - 1 - pos
		}
	}
	return scores
}

func getBordaWinner(scores []int) int {
	w := 0
	for i := 1; i < len(scores); i++ {
		if scores[i] > scores[w] {
			w = i
		}
	}
	return w
}

func calcMatrix(n int, votes [][]int) [][]int {
	matrix := make([][]int, n)
	for i := range matrix {
		matrix[i] = make([]int, n)
	}
	for _, v := range votes {
		for a := 0; a < len(v); a++ {
			for b := a + 1; b < len(v); b++ {
				matrix[v[a]][v[b]]++
			}
		}
	}
	return matrix
}

func getCondorcetWinner(n int, matrix [][]int) int {
	for i := 0; i < n; i++ {
		wins := true
		for j := 0; j < n; j++ {
			if i != j && matrix[i][j] <= matrix[j][i] {
				wins = false
				break
			}
		}
		if wins {
			return i
		}
	}
	return -1
}

func printMatrix(n int, names []string, matrix [][]int) {
	fmt.Println("\nМатрица парных сравнений:")
	fmt.Print("     ")
	for _, name := range names {
		fmt.Print(name, " ")
	}
	fmt.Println()
	for i := 0; i < n; i++ {
		fmt.Print(names[i], ": ")
		for j := 0; j < n; j++ {
			if i == j {
				fmt.Print("X  ")
			} else {
				fmt.Printf("%d  ", matrix[i][j])
			}
		}
		fmt.Println()
	}
}

func printResults(n int, names []string, scores []int, bordaW int, condorcetW int, matrix [][]int) {
	fmt.Println("\nРЕЗУЛЬТАТЫ ГОЛОСОВАНИЯ")

	fmt.Println("\nМЕТОД БОРДА:")
	for i := 0; i < n; i++ {
		fmt.Printf("   %s: %d очков\n", names[i], scores[i])
	}
	fmt.Printf("Победитель: %s\n", names[bordaW])

	fmt.Println("\nМЕТОД КОНДОРСЕ:")
	printMatrix(n, names, matrix)

	if condorcetW != -1 {
		fmt.Printf("\nПобедитель по Кондорсе: %s\n", names[condorcetW])
	} else {
		fmt.Println("\nПобедитель по Кондорсе не определён (парадокс Кондорсе)")
	}

	if condorcetW != -1 && names[bordaW] != names[condorcetW] {
		fmt.Println("\nМетоды дали разных победителей!")
	}
}

func main() {
	n, names, votes := inputData()

	if len(votes) == 0 {
		fmt.Println("Нет корректных данных!")
		return
	}

	scores := calcBorda(n, votes)
	bordaW := getBordaWinner(scores)

	matrix := calcMatrix(n, votes)
	condorcetW := getCondorcetWinner(n, matrix)

	printResults(n, names, scores, bordaW, condorcetW, matrix)
}
