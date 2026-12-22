#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <windows.h>

void russ() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
}

double** allocMatrix(int n) {
	double** M = (double**)malloc(n * sizeof(double*));
	for (int i = 0; i < n; i++) {
		M[i] = (double*)malloc((n + 1) * sizeof(double));
	}
	return M;
}

void freeMatrix(double** M, int n) {
	for (int i = 0; i < n; i++) {
		free(M[i]);
	}
	free(M);
}

void copyM(double** A, double** B, int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n + 1; j++) {
			B[i][j] = A[i][j];
		}
	}
}

void printM(double** A, int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n + 1; j++) {
			if (j == n) printf("| ");
			printf("%7.2lf ", A[i][j]);
		}
		printf("\n");
	}
	printf("\n");
}

void swap(double** A, int n, int row1, int row2, int startCol) {
	for (int j = startCol; j < n + 1; j++) {
		double temp = A[row1][j];
		A[row1][j] = A[row2][j];
		A[row2][j] = temp;
	}
}

void RgenM(double** orig, double* X, int n) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			orig[i][j] = (double)(rand() % 21 - 10);
		}
	}
	for (int i = 0; i < n; i++) {
		X[i] = (double)(rand() % 11 - 5);
	}
	for (int i = 0; i < n; i++) {
		double b = 0.0;
		for (int j = 0; j < n; j++) {
			b += orig[i][j] * X[j];
		}
		orig[i][n] = b;
	}
}

int gauss(double** A, double* X, int n) {
	for (int i = 0; i < n - 1; i++) {
		int maxRow = i;
		double maxVal = fabs(A[i][i]);
		for (int k = i + 1; k < n; k++) {
			double curVal = fabs(A[k][i]);
			if (curVal > maxVal) {
				maxVal = curVal;
				maxRow = k;
			}
		}
		if (maxRow != i) {
			swap(A, n, i, maxRow, i);
		}
		if (fabs(A[i][i]) < 1e-9) {
			return 0;
		}
		for (int k = i + 1; k < n; k++) {
			double factor = A[k][i] / A[i][i];
			A[k][i] = 0.0;
			for (int j = i + 1; j < n + 1; j++) {
				A[k][j] -= factor * A[i][j];
			}
		}
	}
	if (fabs(A[n - 1][n - 1]) < 1e-9) {
		return 0;
	}
	for (int i = n - 1; i >= 0; i--) {
		double sum = A[i][n];
		for (int j = i + 1; j < n; j++) {
			sum -= A[i][j] * X[j];
		}
		X[i] = sum / A[i][i];
	}
	return 1;
}

int check(double** orig, double* X, int n) {
	for (int i = 0; i < n; i++) {
		double leftSum = 0.0;
		for (int j = 0; j < n; j++) {
			leftSum += orig[i][j] * X[j];
		}
		if (fabs(leftSum - orig[i][n]) > 1e-6) {
			return 0;
		}
	}
	return 1;
}

int main() {
	russ();
	srand((unsigned int)time(NULL));
	int n, mode, solved = 0;
	printf("Введите размер матрицы: ");
	scanf_s("%d", &n);
	double** orig = allocMatrix(n);
	double** A = allocMatrix(n);
	double* X = (double*)malloc(n * sizeof(double));
	double* trueX = (double*)malloc(n * sizeof(double));
	printf("\nВыберите способ заполнения:\n");
	printf("1. Ввести расширенную матрицу вручную\n");
	printf("2. Сгенерировать случайную совместную матрицу\n");
	printf("> ");
	scanf_s("%d", &mode);
	if (mode == 2) {
		do {
			RgenM(orig, trueX, n);
			copyM(orig, A, n);
			solved = gauss(A, X, n);
		} while (!solved);
		printf("\nЗагаданные корни:\n");
		for (int i = 0; i < n; i++) {
			printf("x%d = %.3lf\n", i + 1, trueX[i]);
		}
	}
	else {
		printf("\nВведите коэффициенты расширенной матрицы построчно, включая свободный член:\n");
		for (int i = 0; i < n; i++) {
			printf("Уравнение %d: ", i + 1);
			for (int j = 0; j < n + 1; j++) {
				scanf_s("%lf", &orig[i][j]);
			}
		}
		copyM(orig, A, n);
		solved = gauss(A, X, n);
	}
	printf("\nИсходная расширенная матрица:\n");
	printM(orig, n);
	if (solved) {
		printf("Верхнетреугольная матрица:\n");
		printM(A, n);
		printf("Решение системы:\n");
		for (int i = 0; i < n; i++) {
			printf("x%d = %.3lf\n", i + 1, X[i]);
		}
		if (check(orig, X, n)) {
			printf("\nПроверка пройдена: решение верное.\n");
		}
		else {
			printf("\nПроверка не пройдена: найдено расхождение.\n");
		}
	}
	else {
		printf("единственного решения нет.\n");
	}
	freeMatrix(orig, n);
	freeMatrix(A, n);
	free(X);
	free(trueX);
	return 0;
}
