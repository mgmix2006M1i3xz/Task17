#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ==========================================
// ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ (ИЗ ЛАБ. 14/16)
// ==========================================

// Заполнение массива случайными целыми числами
int* full_array(int* ptrarr, int n) {
    for (int i = 0; i < n; i++) {
        ptrarr[i] = rand() % 10000 - 5000;
    }
    return ptrarr;
}

// Печать массива
int put_array(int* ptrarr, int n) {
    if (ptrarr == NULL || n <= 0) return -1;
    for (int i = 0; i < n; i++) {
        printf("%d ", ptrarr[i]);
    }
    printf("\n");
    return 0;
}

// ==========================================
// ЗАДАНИЕ 1. ПРОСТЫЕ СОРТИРОВКИ (ПО БЛОК-СХЕМАМ)
// ==========================================

// а) Пузырьковая сортировка
void sort_bubble(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (ptrarr[j] > ptrarr[j + 1]) {
                int temp = ptrarr[j];
                ptrarr[j] = ptrarr[j + 1];
                ptrarr[j + 1] = temp;
            }
        }
    }
}

// б) Шейкерная (коктейльная) сортировка (по 1-й блок-схеме на фото 3)
void sort_kokteil(int* ptrarr, int n) {
    int left = 1;
    int right = n - 1;
    while (left <= right) {
        // Проход слева направо
        for (int j = left; j <= right; j++) {
            if (ptrarr[j] < ptrarr[j - 1]) {
                int x = ptrarr[j];
                ptrarr[j] = ptrarr[j - 1];
                ptrarr[j - 1] = x;
            }
        }
        right--;

        // Проход справа налево
        for (int j = right; j >= left; j--) {
            if (ptrarr[j] < ptrarr[j - 1]) {
                int x = ptrarr[j];
                ptrarr[j] = ptrarr[j - 1];
                ptrarr[j - 1] = x;
            }
        }
        left++;
    }
}

// в) Сортировка простым выбором (по 2-й блок-схеме на фото 3, сортировка по возрастанию)
void sort_select(int* ptrarr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int imin = i;
        for (int j = i + 1; j < n; j++) {
            if (ptrarr[j] < ptrarr[imin]) {
                imin = j;
            }
        }
        int temp = ptrarr[i];
        ptrarr[i] = ptrarr[imin];
        ptrarr[imin] = temp;
    }
}

// г) Сортировка вставками (по 3-й блок-схеме на фото 3)
void sort_insert(int* ptrarr, int n) {
    for (int i = 1; i < n; i++) {
        int temp = ptrarr[i];
        int j = i;
        while (j > 0 && ptrarr[j - 1] > temp) {
            ptrarr[j] = ptrarr[j - 1];
            j = j - 1;
        }
        ptrarr[j] = temp;
    }
}

// ==========================================
// ГЕНЕРАЦИЯ ТЕСТОВЫХ ДАННЫХ ПО ПРОТОКОЛУ (ФОТО 4)
// ==========================================
// type: 1 - Случайный, 2 - Частично отсортированный (75%),
//       3 - Обратно отсортированный, 4 - Почти отсортированный (сдвиг <= 5)
void generate_test_data(int* arr, int n, int type) {
    if (type == 1) {
        full_array(arr, n);
    }
    else if (type == 2) {
        for (int i = 0; i < n; i++) arr[i] = i;
        // Перемешиваем 25% элементов (75% остаются на своих местах)
        int swaps = n / 8;
        for (int k = 0; k < swaps; k++) {
            int idx1 = rand() % n;
            int idx2 = rand() % n;
            int t = arr[idx1]; arr[idx1] = arr[idx2]; arr[idx2] = t;
        }
    }
    else if (type == 3) {
        for (int i = 0; i < n; i++) arr[i] = n - i;
    }
    else if (type == 4) {
        for (int i = 0; i < n; i++) arr[i] = i;
        // Каждый элемент не дальше 5 позиций от своей
        for (int i = 0; i < n; i++) {
            int offset = (rand() % 11) - 5; // [-5; +5]
            int target = i + offset;
            if (target >= 0 && target < n) {
                int t = arr[i]; arr[i] = arr[target]; arr[target] = t;
            }
        }
    }
}

// Функция замера среднего времени одного алгоритма по протоколу
double measure_sort(void (*sort_func)(int*, int), int* base_arr, int n, int runs) {
    int* work_arr = (int*)malloc(n * sizeof(int));
    if (work_arr == NULL) return -1.0;

    double total_time = 0.0;
    for (int r = 0; r < runs; r++) {
        memcpy(work_arr, base_arr, n * sizeof(int)); // копируем исходный массив
        clock_t t = clock();
        sort_func(work_arr, n);
        total_time += (double)(clock() - t) / CLOCKS_PER_SEC;
    }

    free(work_arr);
    return total_time / runs; // среднее время по протоколу (фото 5)
}

// ==========================================
// ГЛАВНАЯ ФУНКЦИЯ (ЗАДАНИЕ 2 И ЗАДАНИЕ 3, ВАРИАНТ 1)
// ==========================================
int main() {
    srand((unsigned int)time(NULL));

    // --- ЗАДАНИЕ 2: Ручной тест и замер времени ---
    printf("=== ЗАДАНИЕ 2: ПРОВЕРКА РАБОТЫ НА ПОЛЬЗОВАТЕЛЬСКОМ РАЗМЕРЕ ===\n");
    int user_size;
    printf("Введите размер массива для проверки (например, 1000): ");
    if (scanf("%d", &user_size) == 1 && user_size > 0) {
        int* ptrarr = (int*)malloc(user_size * sizeof(int));
        full_array(ptrarr, user_size);

        if (user_size <= 20) {
            printf("Исходный массив: ");
            put_array(ptrarr, user_size);
        }

        clock_t t = clock();
        sort_insert(ptrarr, user_size);
        double elapsed = (clock() - t) * 1.0 / CLOCKS_PER_SEC;

        if (user_size <= 20) {
            printf("Отсортированный массив: ");
            put_array(ptrarr, user_size);
        }
        printf("Время сортировки вставками (%d эл.): %.6f сек.\n\n", user_size, elapsed);
        free(ptrarr);
    }

    // --- ЗАДАНИЕ 3 (ВАРИАНТ 1): ВЫЧИСЛИТЕЛЬНЫЙ ЭКСПЕРИМЕНТ ПО ПРОТОКОЛУ ---
    printf("=== ЗАДАНИЕ 3 (ВАРИАНТ 1): ТАБЛИЦА РЕЗУЛЬТАТОВ ЭКСПЕРИМЕНТА ===\n");
    int sizes[] = { 100, 1000, 10000 };
    const char* type_names[] = {
        "Случайный",
        "Частично отсорт. (75%)",
        "Обратно отсорт.",
        "Почти отсорт. (<=5)"
    };
    const char* algo_names[] = { "Выбором", "Пузырьковая", "Коктельная", "Вставками" };
    void (*algos[])(int*, int) = { sort_select, sort_bubble, sort_kokteil, sort_insert };

    printf("%-14s | %-7s | %-23s | %-12s | %-15s\n",
        "Алгоритм", "Размер", "Тип данных", "Время (с)", "Отн. скорость");
    printf("---------------------------------------------------------------------------------\n");

    for (int s = 0; s < 3; s++) {
        int n = sizes[s];
        // Количество запусков по протоколу (фото 5): 50 для 100 и 1000; 10 для 10000
        int runs = (n < 10000) ? 50 : 10;
        int* base_arr = (int*)malloc(n * sizeof(int));

        for (int type = 1; type <= 4; type++) {
            generate_test_data(base_arr, n, type);

            double times[4];
            double min_time = 1e9;

            for (int a = 0; a < 4; a++) {
                times[a] = measure_sort(algos[a], base_arr, n, runs);
                if (times[a] > 0 && times[a] < min_time) {
                    min_time = times[a];
                }
            }

            for (int a = 0; a < 4; a++) {
                // Относительная скорость (1.00x — самый быстрый алгоритм в группе)
                double rel_speed = (min_time > 0) ? (times[a] / min_time) : 1.0;
                printf("%-14s | %-7d | %-23s | %-12.6f | %.2fx\n",
                    algo_names[a], n, type_names[type - 1], times[a], rel_speed);
            }
            printf("---------------------------------------------------------------------------------\n");
        }
        free(base_arr);
    }

    return 0;
}
