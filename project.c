#include "project.h"

/* формула */
double calc_y(double x) {
    return (x * x) - (cos(M_PI * x) * cos(M_PI * x));
}


/* генерация массива по функции и статистика 13.2 */
void task2_lb13(void) {
    printf("------------------------------------------------------------------------------------------ЛАБА 13 ЗАД.2\n");
    double arr[N2];
    double a = 0.0;
    double b = 2.0;
    double h = (b - a) / (N2 - 1); //шаг между соседними точка, -1 что бы равномерно распределить

    for (int i = 0; i < N2; i++) {
        double x = a + i * h; //для каждого i вычисляется свое х
        arr[i] = calc_y(x); //записывается в массив
    }

    double sum_pos = 0; //сумма +
    double sum_neg = 0;  //сумма -
    int count_pos = 0; //кол-во +
    int count_neg = 0;  //кол-во -

    for (int i = 0; i < N2; i++) { 
        //если элемент больше нуля копим в сумму и увелечиваем кол-во элементов +
        if (arr[i] > 0) { 
            sum_pos = sum_pos + arr[i];
            count_pos++;
        }
        //если элемент меньше нуля копим в сумму и увелечиваем кол-во элементов -
        else if (arr[i] < 0) {
            sum_neg = sum_neg + arr[i];
            count_neg++;
        }
    }
    //расчет среднего положительного
    double avg_pos = 0;
    if (count_pos > 0) {
        avg_pos = sum_pos / count_pos;
    }
    printf("Генерация массива по заданной функции из 100 случайный чисел и расчет статисстики . \n");
    printf("Массив: arr | Сумма полож.: %.2lf | Сумма отриц.: %.2lf | Кол-во полож.: %d | Кол-во отриц.: %d | Среднее полож.: %.2lf\n\n", sum_pos, sum_neg, count_pos, count_neg, avg_pos);
}

/*  размер n, ввод с клавиатуры и среднее на четных позициях 13дз */
void task_lb13dz(void) {
    int n;
    float sum = 0;
    int count = 0;
    float average;

    printf("------------------------------------------------------------------------------------------ЛАБА 13 ДЗ\n");
    printf("Введите количество элементов (n): ");
    scanf("%d", &n);

    if (n <= 0 || n > 100) {
        printf("Некорректный размер n (допустимо 1..100).\n\n");
        return;
    }

    float arr[100];

    printf("Введите %d чисел (можно отрицательных и дробных):\n", n);
    for (int i = 0; i < n; i++) {
        printf("arr[%d] = ", i);
        scanf("%f", &arr[i]);
    }
    //проходим по всем индексам, ищем четный и откидываем нулевой
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0 && i != 0) {
            sum = sum + arr[i];
            count++;
        }
    }
    //расчет среднего на четных позициях
    if (count > 0) {
        average = sum / count;
        printf("\nСреднее значение на четных позициях: %.2f\n\n", average);
    }
    else {
        printf("\nНет элементов на четных позициях для расчета.\n\n");
    }
}

/* шаг и границы (лб 17) */
double* full_elements(double* ptr_array, int size) {
    double a = 0.0;
    double b = 2.0;
    double h = 0.0;

    if (size > 1) {
        h = (b - a) / (size - 1); //шаг между соседними точка, -1 что бы равномерно распределить
    }

    for (int i = 0; i < size; i++) {
        double x = a + i * h;
        ptr_array[i] = calc_y(x); //записываем массив с учетом функции и расчитанного х
    }
    return ptr_array; //возвращает указатель
}

/* создание нового массива с измененным знаком (лб 17) */
double* calc_elements(double* ptr_array, int size) {
    double* new_array = (double*)malloc(size * sizeof(double)); //создание нового массива с указателем на double через выделяемую память
    if (new_array == NULL) {
        puts("error");
        return NULL;
    }

    for (int i = 0; i < size; i++) { //проходит по исходному массиву
        new_array[i] = -ptr_array[i]; //новы массив = -начальный
    }
    return new_array;
}

/* печать двух массивов рядом в два столбца (лб 17) */
int put_elements(double* ptr_array, double* new_array, int size) {
    printf("\n%-20s %-20s\n", "Исходный массив", "Новый массив");
    printf("----------------------------------------\n");
    for (int i = 0; i < size; i++) {
        printf("%-20.2lf %-20.2lf\n", ptr_array[i], new_array[i]);
    }
    printf("\n");
    return 0;
}

/* среднее на четных позициях, кроме 0 (лб 17) */
double calc_avg(double* ptr_array, int size) {
    double sum = 0;
    int count = 0;

    for (int i = 2; i < size; i += 2) {
        sum = sum + ptr_array[i];
        count++;
    }

    if (count == 0) return 0.0;
    return sum / count;
}

/* сумма элементов в интервале (лб 17) */
double sum_elements(double* ptr_array, int begin, int end) {
    double sum = 0.0;
    for (int i = begin; i <= end; i++) { //взятие индексов от begin до end 
        sum = sum + ptr_array[i]; //их суммирование
    }
    return sum;
}

/* поиск заданного числа в массиве и вывод его индекса (лб 17) */
int find_element(double* ptr_array, int n, double element) {
    for (int i = 0; i < n; i++) {
        if (ptr_array[i] == element) {
            return i;
        }
    }
    return -1;
}

/* максимальное значение в заданном интервале (лб 17) */
double max_in_interval(double* ptr_array, int K, int M) {
    
    double max_val = ptr_array[K]; //макс. первый эл интервала
    for (int i = K + 1; i <= M; i++) {
        if (ptr_array[i] > max_val) {
            max_val = ptr_array[i]; // проверка всех значений и присваивания максимума
        }
    }
    return max_val;
}

void task_lb17(void) {
    double* ptr_array; //изначальный
    double* new_array; //новый
    int size;  //размер

    printf("------------------------------------------------------------------------------------------ЛАБА 17 \n");
    printf("Введите размер массива: ");
    scanf("%d", &size);

    if (size <= 0) {
        printf("Неверный размер массива!\n\n");
        return;
    }

    ptr_array = (double*)malloc(size * sizeof(double)); //выделение памяти
    if (ptr_array == NULL) {
        puts("error");
        return;
    }

    full_elements(ptr_array, size); //заполнение массива на отрезе 0 2

    new_array = calc_elements(ptr_array, size); //создание нового массива с отрицательными значениями черех функциюю
    if (new_array == NULL) {
        free(ptr_array); //освобождение начального
        return;
    }

    put_elements(ptr_array, new_array, size); //печать двух массивов рядом

    printf("Среднее значение на четных позициях (кроме 0): %.2lf\n\n", calc_avg(ptr_array, size)); //вывод сред арифмет на чет поз через функцию

    int begin, end;
    printf("Введите начальный и конечный индексы (begin end): ");
    scanf("%d %d", &begin, &end); // ввода начала и конца
    if (begin >= 0 && end < size && begin <= end) { //проверка что начальное значение больше нуля и конец не маеньше размера и начало меньше конца (всех 3)
        printf("Сумма элементов с %d по %d: %.2lf\n\n", begin, end, sum_elements(ptr_array, begin, end));
    }
    else {
        printf("Неверные индексы!\n\n");
    }

    double a;
    printf("Введите значение элемента для поиска (a): ");
    scanf("%lf", &a); //ввод элемента для поискаа
    int found_idx = find_element(ptr_array, size, a); //значаение передается в функцию 
    if (found_idx != -1) {   //если код возврата не -1 то элемент найден
        printf("Элемент найден на позиции (индексе): %d\n\n", found_idx);
    }
    else {
        printf("Элемент не найден (-1)\n\n");
    }

    int K, M;
    printf("Введите интервал индексов K и M для поиска максимума: ");
    scanf("%d %d", &K, &M);
    if (K >= 0 && M < size && K <= M) {
        printf("Максимальное значение в интервале [%d, %d]: %.2lf\n\n", K, M, max_in_interval(ptr_array, K, M));
    }
    else {
        printf("Неверный интервал индексов!\n\n");
    }

    free(ptr_array); //освобождение массивовов
    free(new_array);
}

// печать массива
void put_elements_arr(double* ptr_array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%.1f ", ptr_array[i]);
    }
    printf("\n");
}

//удаление элемента по индексу (к) (вспомомгательная)
int delete_k(double* ptr_arr, int size, int k) {
    int i;
    int n = size - 1;
    for (i = k; i < (size - 1); i++) //каждая интерация это следующий индекс массива. так как размер уменьшен на 1, то
        ptr_arr[i] = ptr_arr[i + 1]; //при переприсваивание дойдя до элемента массива, которого уже нет оно остановится. (удаляет элемент и сдвигаем все на шаг влево
    return n;
}
//удаление макс и мин значения
int delete_max_min(double* ptr_arr, int size) {
    int i;
    int idx_max = 0;
    int idx_min = 0;

    for (i = 1; i < size; i++) {
        //определяет как индекс имеет наибольший элемент
        if (ptr_arr[i] > ptr_arr[idx_max])
            idx_max = i;
        if (ptr_arr[i] < ptr_arr[idx_min])
            idx_min = i;
    }
    //удаляет сначала наибольший элемент потому что при этом индексы сдвинутся и для наибольшего уже будет индекс ложным
    if (idx_max > idx_min) {
        size = delete_k(ptr_arr, size, idx_max);
        size = delete_k(ptr_arr, size, idx_min);
    }
    else {
        size = delete_k(ptr_arr, size, idx_min);
        size = delete_k(ptr_arr, size, idx_max);
    }
    return size;
}

//вставка -999 до и после мин знач
int insert_before_after_min(double* ptr_arr, int size) {
    int i;
    int idx_min = 0;

    for (i = 1; i < size; i++) {
        if (ptr_arr[i] < ptr_arr[idx_min])
            idx_min = i;
    }
    //вставяем число ДО мин и сдвигаем элементы вправо на 1
    for (i = size - 1; i >= idx_min; i--)
        ptr_arr[i + 1] = ptr_arr[i];
    ptr_arr[idx_min] = -999.0;
    size++; //увеличиваем размер на 1

    //вставвлчем число ПОСЛЕ мин и вправо на еще один
    for (i = size - 1; i >= idx_min + 2; i--) //таким образом сдвигаем вправо на 22 от начального
        ptr_arr[i + 1] = ptr_arr[i];
    ptr_arr[idx_min + 2] = -999.0;
    size++;

    return size;
}

//
void task_lb173(void) {
    int size = 6;
    double* ptr_array = (double*)malloc((size + 2) * sizeof(double)); //выделение памяти
    if (ptr_array == NULL) {
        puts("error");
        return;
    }
    //заполнение массива
    ptr_array[0] = 24.0;
    ptr_array[1] = 2.0;
    ptr_array[2] = 15.0;
    ptr_array[3] = 47.0;
    ptr_array[4] = 12.0;
    ptr_array[5] = 1.0;

    printf("------------------------------------------------------------------------------------------ЛАБА 17 ЗАД.3\n");
    printf("Исходный массив (%d элементов):\n", size);
    put_elements_arr(ptr_array, size); //печатаем исходный
    printf("\n");

    printf("задание 3.1 (п.7): удаление max и min\n");
    size = delete_max_min(ptr_array, size); //удаляем ин и мак
    put_elements_arr(ptr_array, size); //печатаем снова
    printf("\n");

    printf("задание 3.2 (п.7): вставка -999 до и после min \n");
    size = insert_before_after_min(ptr_array, size); //вставка перед и после мин 
    put_elements_arr(ptr_array, size); //снова печатаем
    printf("\n"); 

    free(ptr_array); //очищаем память
    //ptr_array = NULL;
}

/* динамический массив с накоплением до лимита суммы (лб17 лз) */
double* build_until_sum(double* arr, int n, double S, int* out_n) {
    double* res = NULL;
    int count = 0;
    double sum = 0.0;
    int i;

    double* tmp = (double*)realloc(res, sizeof(double)); //выделяем памяять под 1 элемент
    if (tmp == NULL) {
        *out_n = 0; //размер результата
        return NULL;
    }
    res = tmp; //перенос указателя в результат

    for (i = 0; i < n; i++) {
        if (sum + arr[i] > S) //если прибавление след эл превысит лимит обрываем цикл
            break;

        sum = sum + arr[i]; //накапливаем сумму

        if (count > 0) {
            tmp = (double*)realloc(res, (count + 1) * sizeof(double)); //если кол во эл больше 0 выделяем доп память на 1 эл
            if (tmp == NULL) {
                free(res);
                *out_n = 0;
                return NULL;
            }
            res = tmp; //перенос указателя в результатт
        }

        res[count] = arr[i]; //записываем текущий элемент в конец результатат
        count++;
    }

    if (count == 0) { //если первый же эл привысил лимит то освобождаем буфер и возвращаем указатель на массив
        free(res);
        *out_n = 0;
        return NULL;
    }

    *out_n = count;
    return res;
}
//печать массива
void print_array(double* a, int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%.1f ", a[i]);
    }
    printf("\n");
}

void task_lb17dz(void) {
    int n = 6;
    double arr[6] = { 3.0, 4.0, 6.0, 6.0, 7.0, 8.0 };
    double S = 12.0;

    int new_n = 0;
    double* result; //указатель на результат нов динам массив

    printf("------------------------------------------------------------------------------------------ЛАБА 17 ДЗ\n");
    printf("Исходный массив:\n");
    print_array(arr, n);
    printf("Лимит суммы S = %.1f\n\n", S);

    result = build_until_sum(arr, n, S, &new_n); //накопление значений до лимита

    if (result == NULL) {
        printf("Подходящих элементов не найдено.\n\n");
    }
    else {
        printf("Новый массив (%d элементов):\n", new_n);
        print_array(result, new_n);
        printf("\n");
        free(result);//очистка массвиа
    }
}