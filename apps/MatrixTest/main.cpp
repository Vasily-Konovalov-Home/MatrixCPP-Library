#include "Matrix.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>

#ifdef _WIN32
    #include <windows.h>
#endif

MATRIXDLL_USE

using namespace std;

void printSeparator(const string& title = "") {
    cout << "\n" << string(60, '=') << "\n";
    if (!title.empty()) {
        cout << title << "\n";
        cout << string(60, '-') << "\n";
    }
}

void testBasicOperations() {
    printSeparator("1. ТЕСТ ОСНОВНЫХ ОПЕРАЦИЙ");

    // Создание матриц
    cout << "Создание матрицы 3x3:\n";
    Matrix A(3, 3);
    A.randomFill();
    A.printConsole();

    cout << "\nСоздание матрицы 3x2:\n";
    Matrix B(3, 2);
    B.randomFill();
    B.printConsole();

    // Оператор доступа к элементам
    printSeparator("2. ДОСТУП К ЭЛЕМЕНТАМ");
    cout << "A(0,0) = " << A(0, 0) << endl;
    cout << "A(1,1) = " << A(1, 1) << endl;

    // Изменение элемента
    A(2, 2) = 99.99;
    cout << "После изменения A(2,2) = 99.99:\n";
    A.printConsole();

    // Get/Set методы
    A.setElement(0, 1, 50.5);
    cout << "\nПосле setElement(0,1,50.5): " << A.getElement(0, 1) << endl;
}

void testCopyMoveOperations() {
    printSeparator("3. ТЕСТ КОПИРОВАНИЯ И ПЕРЕМЕЩЕНИЯ");

    Matrix original(2, 2);
    original(0, 0) = 1; original(0, 1) = 2;
    original(1, 0) = 3; original(1, 1) = 4;

    cout << "Оригинальная матрица:\n";
    original.printConsole();

    // Конструктор копирования
    Matrix copy(original);
    cout << "\nСкопированная матрица:\n";
    copy.printConsole();

    // Оператор присваивания
    Matrix assigned = original;
    cout << "\nПрисвоенная матрица:\n";
    assigned.printConsole();

    // Перемещение
    Matrix moved = std::move(original);
    cout << "\nПеремещенная матрица:\n";
    moved.printConsole();

    cout << "\nОригинальная матрица после перемещения (должна быть пустой):\n";
    cout << "Rows: " << original.getRow() << ", Columns: " << original.getColumn() << endl;
}

void testAlgebraicOperations() {
    printSeparator("4. ТЕСТ АЛГЕБРАИЧЕСКИХ ОПЕРАЦИЙ");

    // Создание тестовой матрицы
    Matrix M(3, 3);
    M(0, 0) = 1; M(0, 1) = 2; M(0, 2) = 3;
    M(1, 0) = 0; M(1, 1) = 1; M(1, 2) = 4;
    M(2, 0) = 5; M(2, 1) = 6; M(2, 2) = 0;

    cout << "Исходная матрица M:\n";
    M.printConsole();

    // Умножение на скаляр
    cout << "\nM * 2.5:\n";
    Matrix scaled = M * 2.5;
    scaled.printConsole();

    // Деление на скаляр
    cout << "\nM / 2.0:\n";
    Matrix divided = M / 2.0;
    divided.printConsole();

    // Транспонирование
    cout << "\nТранспонированная M:\n";
    Matrix transposed = M.transpose();
    transposed.printConsole();

    // Умножение матриц
    printSeparator("5. УМНОЖЕНИЕ МАТРИЦ");
    Matrix A(2, 3);
    A(0, 0) = 1; A(0, 1) = 2; A(0, 2) = 3;
    A(1, 0) = 4; A(1, 1) = 5; A(1, 2) = 6;

    Matrix B(3, 2);
    B(0, 0) = 7; B(0, 1) = 8;
    B(1, 0) = 9; B(1, 1) = 10;
    B(2, 0) = 11; B(2, 1) = 12;

    cout << "Матрица A (2x3):\n";
    A.printConsole();

    cout << "\nМатрица B (3x2):\n";
    B.printConsole();

    cout << "\nA * B:\n";
    Matrix C = A * B;
    C.printConsole();
}

void testLinearAlgebra() {
    printSeparator("6. ЛИНЕЙНАЯ АЛГЕБРА");

    // Определитель
    cout << "Матрица для вычисления определителя:\n";
    Matrix D(3, 3);
    D(0, 0) = 4; D(0, 1) = 3; D(0, 2) = 2;
    D(1, 0) = 1; D(1, 1) = 3; D(1, 2) = 1;
    D(2, 0) = 2; D(2, 1) = 1; D(2, 2) = 4;
    D.printConsole();

    try {
        double det = D.determinant();
        cout << "\nОпределитель: " << fixed << setprecision(4) << det << endl;
    }
    catch (const exception& e) {
        cout << "Ошибка при вычислении определителя: " << e.what() << endl;
    }

    // Обратная матрица
    printSeparator("7. ОБРАТНАЯ МАТРИЦА");

    Matrix invTest(5, 5);

    invTest.randomFill();

    cout << "Исходная матрица:\n";
    invTest.printConsole();

    try {
        Matrix inverse = invTest.inverse();
        cout << "\nОбратная матрица:\n";
        inverse.printConsole();

        // Проверка: умножение на обратную должно дать единичную матрицу
        cout << "\nПроверка (исходная * обратная):\n";
        Matrix identity = invTest * inverse;
        identity.printConsole();
    }
    catch (const exception& e) {
        cout << "Ошибка при вычислении обратной матрицы: " << e.what() << endl;
    }

    // Треугольный вид
    printSeparator("8. ТРЕУГОЛЬНЫЙ ВИД");

    cout << "Исходная матрица:\n";
    D.printConsole();

    Matrix triangular = D.triangular();
    cout << "\nТреугольный вид:\n";
    triangular.printConsole();
}

void testSpecialMatrices() {
    printSeparator("9. СПЕЦИАЛЬНЫЕ МАТРИЦЫ");

    // Матрица единиц
    cout << "Матрица единиц 3x3:\n";
    Matrix ones(3, 3);
    ones.onesMatrix();
    ones.printConsole();

    // Заполнение константой
    cout << "\nМатрица, заполненная значением 5.5:\n";
    Matrix constant(2, 2);
    constant.fullFillMatrix(5.5);
    constant.printConsole();
}

void testFileOperations() {
    printSeparator("10. РАБОТА С ФАЙЛАМИ");

    // Создаем тестовую матрицу
    Matrix testFile(3, 3);
    testFile(0, 0) = 1.1; testFile(0, 1) = 2.2; testFile(0, 2) = 3.3;
    testFile(1, 0) = 4.4; testFile(1, 1) = 5.5; testFile(1, 2) = 6.6;
    testFile(2, 0) = 7.7; testFile(2, 1) = 8.8; testFile(2, 2) = 9.9;

    cout << "Тестовая матрица для записи в файлы:\n";
    testFile.printConsole();

    // Запись в файлы
    try {
        testFile.printTXT("test_matrix_txt");
        testFile.printCSV("test_matrix_csv");
        cout << "\nМатрица записана в файлы test_matrix_txt.txt и test_matrix_csv.csv\n";

        // Чтение из файлов
        cout << "\nЧтение из TXT файла:\n";
        Matrix fromTXT = readFile("test_matrix_txt", TXT);
        fromTXT.printConsole();

        cout << "\nЧтение из CSV файла:\n";
        Matrix fromCSV = readFile("test_matrix_csv", CSV);
        fromCSV.printConsole();
    }
    catch (const exception& e) {
        cout << "Ошибка при работе с файлами: " << e.what() << endl;
    }
}

void testErrorHandling() {
    printSeparator("11. ОБРАБОТКА ОШИБОК");

    try {
        // Попытка создать матрицу нулевого размера
        cout << "Попытка создать матрицу 0x0:\n";
        Matrix zero(0, 0);
    }
    catch (const invalid_argument& e) {
        cout << "Поймано исключение: " << e.what() << endl;
    }

    try {
        // Деление на ноль
        cout << "\nПопытка деления на ноль:\n";
        Matrix m(2, 2);
        m.onesMatrix();
        Matrix result = m / 0.0;
    }
    catch (const domain_error& e) {
        cout << "Поймано исключение: " << e.what() << endl;
    }

    try {
        // Выход за границы матрицы
        cout << "\nПопытка доступа за границы матрицы:\n";
        Matrix m(2, 2);
        double val = m(5, 5);
    }
    catch (const out_of_range& e) {
        cout << "Поймано исключение: " << e.what() << endl;
    }

    try {
        // Умножение несовместимых матриц
        cout << "\nПопытка умножения несовместимых матриц:\n";
        Matrix A(2, 3);
        Matrix B(4, 2);
        Matrix C = A * B;
    }
    catch (const invalid_argument& e) {
        cout << "Поймано исключение: " << e.what() << endl;
    }
}

void testSwapOperation() {
    printSeparator("12. ОПЕРАЦИЯ ОБМЕНА СТРОК");

    Matrix m(3, 3);
    m(0, 0) = 1; m(0, 1) = 2; m(0, 2) = 3;
    m(1, 0) = 4; m(1, 1) = 5; m(1, 2) = 6;
    m(2, 0) = 7; m(2, 1) = 8; m(2, 2) = 9;

    cout << "Исходная матрица:\n";
    m.printConsole();

    cout << "\nПосле обмена строк 0 и 2:\n";
    m.swap(0, 2);
    m.printConsole();

    cout << "\nПосле обратного обмена строк 0 и 2:\n";
    m.swap(0, 2);
    m.printConsole();
}

int main() {
    // Установка локали для корректного вывода
    SetConsoleOutputCP(CP_UTF8);


    cout << "ТЕСТИРОВАНИЕ КЛАССА MATRIX\n";
    cout << "===========================\n";

    try {
        testBasicOperations();
        testCopyMoveOperations();
        testAlgebraicOperations();
        testLinearAlgebra();
        testSpecialMatrices();
        testSwapOperation();
        testFileOperations();
        testErrorHandling();

        printSeparator("ТЕСТИРОВАНИЕ ЗАВЕРШЕНО");
        cout << "Все операции выполнены успешно!\n";

    } catch (const exception& e) {
        cerr << "\n!!! НЕПРЕДВИДЕННАЯ ОШИБКА: " << e.what() << endl;
        return EXIT_FAILURE;
    }

    // Очистка временных файлов (опционально)
    #ifdef _WIN32
        system("del test_matrix_*.txt test_matrix_*.csv 2>nul");
    #else
        system("rm -f test_matrix_*.txt test_matrix_*.csv 2>/dev/null");
    #endif

    cin.get();

    return EXIT_SUCCESS;
}