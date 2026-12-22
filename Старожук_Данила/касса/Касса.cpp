//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//#include <windows.h>
//
//#define ITEM_COUNT 6
//#define LINE_SIZE 256
//#define MAX_WORDS 64
//
//typedef struct {
//	const char* name;
//	const char* stem;
//	int price;
//} Product;
//
//int shift(const char* s) {
//	int len = 0;
//	for (int i = 0; s[i] != '\0'; i++) {
//		if (((unsigned char)s[i] & 0xC0) != 0x80) {
//			len++;
//		}
//	}
//	return len;
//}
//
//int readLine(char* line, int size) {
//	printf("> ");
//	if (fgets(line, size, stdin) == NULL) {
//		return 0;
//	}
//	line[strcspn(line, "\n")] = '\0';
//	return strcmp(line, "стоп") != 0;
//}
//
//int Separate(char* line, char** words, int maxWords) {
//	int count = 0;
//	char* ctx = NULL;
//	char* tok = strtok_s(line, " \t,;", &ctx);
//	while (tok != NULL && count < maxWords) {
//		words[count++] = tok;
//		tok = strtok_s(NULL, " \t,;", &ctx);
//	}
//	return count;
//}
//
//int parseNum(const char* word) {
//	char* end = NULL;
//	long val = strtol(word, &end, 10);
//	if (end != word && *end == '\0' && val > 0) {
//		return (int)val;
//	}
//	return -1;
//}
//
//int find(const Product items[], int n, const char* text) {
//	for (int i = 0; i < n; i++) {
//		if (strstr(text, items[i].stem) != NULL) {
//			return i;
//		}
//	}
//	return -1;
//}
//
//int main() {
//	SetConsoleCP(65001);
//	SetConsoleOutputCP(65001);
//
//	const Product items[ITEM_COUNT] = {
//		{ "Печенье", "печен", 40 },
//		{ "Хлеб",    "хлеб",  20 },
//		{ "Молоко",  "молок", 15 },
//		{ "Сыр",     "сыр",   100 },
//		{ "Кофе",    "кофе",  75 },
//		{ "Чай",     "ча",    50 }
//	};
//
//	int count[ITEM_COUNT] = { 0 };
//	char line[LINE_SIZE];
//
//	printf("Товары:\n");
//	for (int i = 0; i < ITEM_COUNT; i++) {
//		printf("  %s - %d руб.\n", items[i].name, items[i].price);
//	}
//	printf("\nВводите покупки через пробел или запятую.\n");
//	printf("Для печати чека введите: стоп\n\n");
//	while (readLine(line, LINE_SIZE)) {
//		char* words[MAX_WORDS];
//		int wordCount = Separate(line, words, MAX_WORDS);
//		int pendingQty = -1;
//		int added = 0;
//
//		for (int i = 0; i < wordCount; i++) {
//			int num = parseNum(words[i]);
//			int idx = (num == -1) ? find(items, ITEM_COUNT, words[i]) : -1;
//
//			if (num != -1) {
//				pendingQty = num;
//			}
//			else if (idx != -1) {
//				int qty = -1;
//				if (pendingQty != -1) {
//					qty = pendingQty;
//					pendingQty = -1;
//				}
//				else {
//					int j = i + 1;
//					while (j < wordCount && find(items, ITEM_COUNT, words[j]) == -1 && qty == -1) {
//						int nextNum = parseNum(words[j]);
//						if (nextNum != -1) {
//							qty = nextNum;
//							i = j;
//						}
//						j++;
//					}
//				}
//				if (qty == -1) {
//					qty = 1;
//				}
//				count[idx] += qty;
//				added = 1;
//				printf("Добавлено: %s x%d\n", items[idx].name, qty);
//			}
//		}
//		if (!added) {
//			printf("Товары в строке не найдены.\n");
//		}
//	}
//	int sum = 0;
//	printf("\n================ ЧЕК ================\n");
//	for (int i = 0; i < ITEM_COUNT; i++) {
//		if (count[i] > 0) {
//			int cost = count[i] * items[i].price;
//			int spaces = 12 - shift(items[i].name);
//			printf("%s", items[i].name);
//			for (int s = 0; s < spaces; s++) {
//				printf(" ");
//			}
//			printf("%3d шт. = %5d руб.\n", count[i], cost);
//			sum += cost;
//		}
//	}
//	printf("-------------------------------------\n");
//	printf("ИТОГО: %d руб.\n", sum);
//	printf("=====================================\n");
//
//	return 0;
//}