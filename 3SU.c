#include <stdio.h>



void zadacha1() {
    int n;
    printf("\n=== Задача 1: Най-дълга площадка ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа :\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    int bestStart = 0, bestLen = 1, curStart = 0, curLen = 1;
    for (int i = 1; i < n; i++) {
        if (arr[i] == arr[i-1]) {
            curLen++;
            if (curLen > bestLen) { bestLen = curLen; bestStart = curStart; }
        } else { curStart = i; curLen = 1; }
    }

    printf("\nНай-дълга площадка:\n");
    printf("  Начален индекс : %d\n", bestStart);
    printf("  Стойност       : %d\n", arr[bestStart]);
    printf("  Дължина        : %d\n", bestLen);
}



void zadacha2() {
    int n;
    printf("\n=== Задача 2: Проверка на релации ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа:\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    int valid = 1, failIdx = -1;
    for (int i = 0; i < n-1; i++) {
        if (i % 2 == 0 && arr[i] >= arr[i+1]) { valid = 0; failIdx = i; break; }
        if (i % 2 == 1 && arr[i] <= arr[i+1]) { valid = 0; failIdx = i; break; }
    }

    if (valid)
        printf("\nРелациите a0 < a1 > a2 < a3... са ИЗПЪЛНЕНИ.\n");
    else
        printf("\nРелациите НЕ са изпълнени. Нарушение на позиция [%d]: %d %s %d\n",
               failIdx, arr[failIdx], (failIdx%2==0)?">=":"<=", arr[failIdx+1]);
}




void zadacha3() {
    int n;
    printf("\n=== Задача 3: Обръщане на масив ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа:\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    for (int i = 0; i < n/2; i++) {
        int tmp = arr[i]; arr[i] = arr[n-1-i]; arr[n-1-i] = tmp;
    }

    printf("\nОбърнат масив: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
}





void zadacha4() {
    int n, k;
    printf("\n=== Задача 4: Отместване с K позиции ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа:\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    printf("Въведете K: ");
    scanf("%d", &k);
    k = ((k % n) + n) % n;

    int tmp[n];
    for (int i = 0; i < n; i++) tmp[(i + k) % n] = arr[i];

    printf("\nМасивът след отместване с %d позиции: ", k);
    for (int i = 0; i < n; i++) printf("%d ", tmp[i]);
    printf("\n");
}




void zadacha5() {
    int n, k;
    printf("\n=== Задача 5: K-ти по големина елемент ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа:\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    printf("Въведете K (1 = най-малък): ");
    scanf("%d", &k);

    if (k < 1 || k > n) { printf("K трябва да е между 1 и %d.\n", n); return; }

    int sorted[n];
    for (int i = 0; i < n; i++) sorted[i] = arr[i];
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (sorted[j] < sorted[i]) { int t=sorted[i]; sorted[i]=sorted[j]; sorted[j]=t; }

    printf("\n%d-тият по големина елемент е: %d\n", k, sorted[k-1]);
}




void zadacha6() {
    int n;
    printf("\n=== Задача 6: Най-дълга монотонна подредица ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа:\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    int bestStart = 0, bestLen = 1, bestDir = 0;
    int curStart = 0, curLen = 1, curDir = 0;

    for (int i = 1; i < n; i++) {
        int dir = (arr[i] > arr[i-1]) ? 1 : (arr[i] < arr[i-1]) ? -1 : 0;
        if (dir != 0 && dir == curDir) {
            curLen++;
        } else {
            curStart = i-1; curLen = 2; curDir = dir;
        }
        if (dir != 0 && curLen > bestLen) {
            bestLen = curLen; bestStart = curStart; bestDir = curDir;
        }
    }

    printf("\nНай-дълга %s подредица (дължина %d): ",
           bestDir == 1 ? "нарастваща" : "намаляваща", bestLen);
    for (int i = bestStart; i < bestStart + bestLen; i++) printf("%d ", arr[i]);
    printf("\n");
}

void zadacha7() {
    int n, target;
    printf("\n=== Задача 7: Подредица със зададена сума ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа:\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    printf("Въведете търсената сума: ");
    scanf("%d", &target);

    int found = 0;
    for (int i = 0; i < n && !found; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += arr[j];
            if (sum == target) {
                printf("\nНамерена подредица: ");
                for (int k = i; k <= j; k++) printf("%d ", arr[k]);
                printf("\n(от индекс %d до %d)\n", i, j);
                found = 1; break;
            }
            if (sum > target) break;
        }
    }

    if (!found) printf("\nНяма подредица с тази сума.\n");
}

void zadacha8() {
    int arr[20] = {0};
    int size = 10;
    printf("\n=== Задача 8: Вмъкване на числа в масив ===\n");
    printf("Въведете 10 числа:\n");
    for (int i = 0; i < 10; i++) scanf("%d", &arr[i]);

    printf("\nМасивът: ");
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");

    printf("\nВъведете двойки (число позиция). Край с 0:\n");
    while (size < 20) {
        int num, pos;
        printf("Число: ");
        scanf("%d", &num);
        if (num == 0) break;
        printf("Позиция: ");
        scanf("%d", &pos);

        if (pos < 0 || pos > size) { printf("Невалидна позиция!\n"); continue; }

        for (int i = size; i > pos; i--) arr[i] = arr[i-1];
        arr[pos] = num;
        size++;

        printf("Масивът сега: ");
        for (int i = 0; i < size; i++) printf("%d ", arr[i]);
        printf("\n");
    }

    printf("\nКраен масив: ");
    for (int i = 0; i < size; i++) printf("%d ", arr[i]);
    printf("\n");
}

void zadacha9() {
    int n;
    printf("\n=== Задача 9: Максимална редица от еднакви елементи ===\n");
    printf("Въведете N: ");
    scanf("%d", &n);

    int arr[n];
    printf("Въведете %d числа:\n", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    int bestStart = 0, bestLen = 1, curStart = 0, curLen = 1;
    for (int i = 1; i < n; i++) {
        if (arr[i] == arr[i-1]) {
            curLen++;
            if (curLen > bestLen) { bestLen = curLen; bestStart = curStart; }
        } else { curStart = i; curLen = 1; }
    }

    printf("\nНай-дълга редица от еднакви елементи: ");
    for (int i = bestStart; i < bestStart + bestLen; i++) printf("%d ", arr[i]);
    printf("\n(стойност: %d, дължина: %d)\n", arr[bestStart], bestLen);
}

int main() {
    int izbor;
    do {
        printf("\n========================================\n");
        printf("               МЕНЮ\n");
        printf("========================================\n");
        printf("  1. Най-дълга площадка\n");
        printf("  2. Проверка на релации a0<a1>a2<a3...\n");
        printf("  3. Обръщане на масив\n");
        printf("  4. Отместване с K позиции\n");
        printf("  5. K-ти по големина елемент\n");
        printf("  6. Най-дълга монотонна подредица\n");
        printf("  7. Подредица с дадена сума\n");
        printf("  8. Вмъкване на числа в масив\n");
        printf("  9. Максимална редица от еднакви ел.\n");
        printf("  0. Изход\n");
        printf("========================================\n");
        printf("Избор: ");
        scanf("%d", &izbor);

        switch (izbor) {
            case 1: zadacha1(); break;
            case 2: zadacha2(); break;
            case 3: zadacha3(); break;
            case 4: zadacha4(); break;
            case 5: zadacha5(); break;
            case 6: zadacha6(); break;
            case 7: zadacha7(); break;
            case 8: zadacha8(); break;
            case 9: zadacha9(); break;
            case 0: printf("\nДовиждане!\n"); break;
            default: printf("\nНевалиден избор!\n");
        }
    } while (izbor != 0);

    return 0;
}