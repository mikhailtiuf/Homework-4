#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class DynamicIntVector {
protected:
    int* storage;
    int capacity;
public:
    DynamicIntVector(int initialCapacity) {
        if (initialCapacity <= 0) {
            capacity = 1;
        }
        else {
            capacity = initialCapacity;
        }

        storage = new int[capacity];
        for (int j = 0; j < capacity; j++) {
            storage[j] = 0;
        }
        cout << "Инициализирован вектор емкостью " << capacity << endl;
    }

    DynamicIntVector(const DynamicIntVector& source) {
        capacity = source.capacity;
        storage = new int[capacity];

        for (int j = 0; j < capacity; j++) {
            storage[j] = source.storage[j];
        }
        cout << "Создан дубликат вектора емкостью " << capacity << endl;
    }

    virtual ~DynamicIntVector() {
        delete[] storage;
        cout << "Вектор емкостью " << capacity << " уничтожен" << endl;
    }

    void display() const {
        cout << "Вектор [емкость: " << capacity << "]: ";
        for (int j = 0; j < capacity; j++) {
            cout << storage[j];
            if (j < capacity - 1) {
                cout << " | ";
            }
        }
        cout << endl;
    }

    bool assignElement(int position, int elementValue) {
        if (position < 0 || position >= capacity) {
            cout << "Недопустимая позиция: " << position << "! Допустимый диапазон: 0-" << capacity - 1 << "!" << endl;
            return false;
        }

        if (elementValue < -100 || elementValue > 100) {
            cout << "Недопустимое значение: " << elementValue << "! Требуется диапазон [-100, 100]!" << endl;
            return false;
        }

        storage[position] = elementValue;
        cout << "Элемент " << elementValue << " размещен в позиции " << position << endl;
        return true;
    }

    bool retrieveElement(int position, int& outputValue) const {
        if (position < 0 || position >= capacity) {
            cout << "Недопустимая позиция: " << position << "! Допустимый диапазон: 0-" << capacity - 1 << "!" << endl;
            return false;
        }

        outputValue = storage[position];
        return true;
    }

    void insertAtEnd(int elementValue) {
        if (elementValue < -100 || elementValue > 100) {
            cout << "Недопустимое значение для добавления: " << elementValue << "! Требуется диапазон [-100, 100]!" << endl;
            return;
        }

        int newCapacity = capacity + 1;
        int* newStorage = new int[newCapacity];

        for (int j = 0; j < capacity; j++) {
            newStorage[j] = storage[j];
        }

        newStorage[capacity] = elementValue;

        delete[] storage;
        storage = newStorage;
        capacity = newCapacity;

        cout << "Добавлен элемент " << elementValue << ". Новая емкость: " << capacity << endl;
    }

    DynamicIntVector combine(const DynamicIntVector& secondVector) const {
        int maximumCapacity = (capacity > secondVector.capacity) ? capacity : secondVector.capacity;
        DynamicIntVector outputVector(maximumCapacity);

        for (int j = 0; j < maximumCapacity; j++) {
            int total = 0;

            if (j < capacity) {
                total += storage[j];
            }

            if (j < secondVector.capacity) {
                total += secondVector.storage[j];
            }

            if (total < -100) total = -100;
            if (total > 100) total = 100;

            outputVector.storage[j] = total;
        }

        cout << "Выполнена операция объединения векторов" << endl;
        return outputVector;
    }

    DynamicIntVector subtract(const DynamicIntVector& secondVector) const {
        int maximumCapacity = (capacity > secondVector.capacity) ? capacity : secondVector.capacity;
        DynamicIntVector outputVector(maximumCapacity);

        for (int j = 0; j < maximumCapacity; j++) {
            int difference = 0;

            if (j < capacity) {
                difference += storage[j];
            }

            if (j < secondVector.capacity) {
                difference -= secondVector.storage[j];
            }

            if (difference < -100) difference = -100;
            if (difference > 100) difference = 100;

            outputVector.storage[j] = difference;
        }

        cout << "Выполнена операция вычитания векторов" << endl;
        return outputVector;
    }

    int getCapacity() const { return capacity; }
};

class ExtendedVector : public DynamicIntVector {
public:
    ExtendedVector(int initialCapacity) : DynamicIntVector(initialCapacity) {}
    ExtendedVector(const DynamicIntVector& source) : DynamicIntVector(source) {}

    double calculateAverage() const {
        if (capacity == 0) return 0.0;
        double sum = 0.0;
        for (int i = 0; i < capacity; i++) {
            sum += storage[i];
        }
        return sum / capacity;
    }

    double calculateMedian() const {
        if (capacity == 0) return 0.0;
        vector<int> sortedData(storage, storage + capacity);
        sort(sortedData.begin(), sortedData.end());
        if (capacity % 2 == 1) {
            return sortedData[capacity / 2];
        }
        else {
            int mid = capacity / 2;
            return (sortedData[mid - 1] + sortedData[mid]) / 2.0;
        }
    }

    int getMinValue() const {
        if (capacity == 0) return 0;
        int minVal = storage[0];
        for (int i = 1; i < capacity; i++) {
            if (storage[i] < minVal) {
                minVal = storage[i];
            }
        }
        return minVal;
    }

    int getMaxValue() const {
        if (capacity == 0) return 0;
        int maxVal = storage[0];
        for (int i = 1; i < capacity; i++) {
            if (storage[i] > maxVal) {
                maxVal = storage[i];
            }
        }
        return maxVal;
    }
};

int main() {
    setlocale(LC_ALL, "RU");
    cout << "=== Демонстрация работы класса DynamicIntVector ===" << endl;

    cout << "\n1. Создание вектора емкостью 3:" << endl;
    ExtendedVector vec1(3);
    vec1.display();

    cout << "\n2. Заполнение вектора значениями:" << endl;
    vec1.assignElement(0, 10);
    vec1.assignElement(1, 50);
    vec1.assignElement(2, -30);
    vec1.display();

    cout << "\n3. Проверка обработки ошибочных ситуаций:" << endl;
    vec1.assignElement(5, 20);
    vec1.assignElement(1, 150);

    cout << "\n4. Проверка извлечения элементов:" << endl;
    int extractedValue;
    if (vec1.retrieveElement(1, extractedValue)) {
        cout << "Извлеченный элемент из позиции 1: " << extractedValue << endl;
    }

    cout << "\n5. Проверка копирования вектора:" << endl;
    ExtendedVector vec2 = vec1;
    cout << "Исходный вектор: ";
    vec1.display();
    cout << "Скопированный вектор: ";
    vec2.display();

    cout << "\n6. Добавление элементов в конец:" << endl;
    vec1.insertAtEnd(80);
    vec1.insertAtEnd(-90);
    vec1.display();
    vec1.insertAtEnd(150);

    cout << "\n7. Арифметические операции над векторами:" << endl;

    ExtendedVector vectorA(3);
    vectorA.assignElement(0, 10);
    vectorA.assignElement(1, 20);
    vectorA.assignElement(2, 30);

    ExtendedVector vectorB(2);
    vectorB.assignElement(0, 5);
    vectorB.assignElement(1, 15);

    cout << "Вектор A: ";
    vectorA.display();
    cout << "Вектор B: ";
    vectorB.display();

    ExtendedVector sumResult = vectorA.combine(vectorB);
    cout << "A + B: ";
    sumResult.display();

    ExtendedVector diffResult = vectorA.subtract(vectorB);
    cout << "A - B: ";
    diffResult.display();

    cout << "\n8. Работа с векторами разной длины:" << endl;

    ExtendedVector shortVector(2);
    shortVector.assignElement(0, 40);
    shortVector.assignElement(1, 60);

    ExtendedVector longVector(4);
    longVector.assignElement(0, 1);
    longVector.assignElement(1, 2);
    longVector.assignElement(2, 3);
    longVector.assignElement(3, 4);

    cout << "Короткий вектор: ";
    shortVector.display();
    cout << "Длинный вектор: ";
    longVector.display();

    ExtendedVector combinedResult = shortVector.combine(longVector);
    cout << "Короткий + Длинный: ";
    combinedResult.display();

    cout << "\n9. Новые методы ExtendedVector:" << endl;
    ExtendedVector statsVec(5);
    statsVec.assignElement(0, 10);
    statsVec.assignElement(1, 20);
    statsVec.assignElement(2, 30);
    statsVec.assignElement(3, 40);
    statsVec.assignElement(4, 50);

    statsVec.display();
    cout << "Среднее значение: " << statsVec.calculateAverage() << endl;
    cout << "Медианное значение: " << statsVec.calculateMedian() << endl;
    cout << "Минимальный элемент: " << statsVec.getMinValue() << endl;
    cout << "Максимальный элемент: " << statsVec.getMaxValue() << endl;

    cout << "\n=== Работа программы завершена ===" << endl;

    return 0;
}