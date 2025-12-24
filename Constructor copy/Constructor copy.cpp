#include <iostream>
#include <ctime>
using namespace std;

class Array
{
private:
    long* arr;
    int size;

public:
    Array()
    {
        this->size = 0;
        this->arr = nullptr;
    }

    Array(int size)
    {
        this->size = size;
        if (size > 0)
        {
            arr = new long[size];
            for (int i = 0; i < size; i++)
                arr[i] = 0;
        }
        else
            arr = nullptr;
    }

    Array(const Array& other)
    {
        this->size = other.size;
        if (size > 0)
        {
            this->arr = new long[size];
            for (int i = 0; i < size; i++)
                this->arr[i] = other.arr[i];
        }
        else
            this->arr = nullptr;
    }

    ~Array()
    {
        if (arr != nullptr)
            delete[] arr;
    }

    void fillRandom()
    {
        if (size == 0) return;
        for (int i = 0; i < size; i++)
            arr[i] = rand() % 100;
    }

    void fillFromKeyboard()
    {
        if (size == 0) return;
        for (int i = 0; i < size; i++)
        {
            cin >> arr[i];
        }
    }

    void Print()
    {
        if (size == 0)
        {
            cout << "Array is empty\n";
            return;
        }

        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";
        cout << endl;
    }

    void addElement(long value)
    {
        long* temp = new long[size + 1];
        for (int i = 0; i < size; i++)
            temp[i] = arr[i];

        temp[size] = value;

        delete[] arr;
        arr = temp;
        size++;
    }

    void removeByIndex(int index)
    {
        if (index < 0 || index >= size)
            return;

        long* temp = new long[size - 1];
        for (int i = 0, j = 0; i < size; i++)
        {
            if (i != index)
                temp[j++] = arr[i];
        }

        delete[] arr;
        arr = temp;
        size--;
    }

    void removeByValue(long value)
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i] == value)
            {
                removeByIndex(i);
                return;
            }
        }
    }

    void sortAsc()
    {
        for (int i = 0; i < size - 1; i++)
            for (int j = i + 1; j < size; j++)
                if (arr[i] > arr[j])
                    swap(arr[i], arr[j]);
    }

    void sortDesc()
    {
        for (int i = 0; i < size - 1; i++)
            for (int j = i + 1; j < size; j++)
                if (arr[i] < arr[j])
                    swap(arr[i], arr[j]);
    }

    long min()
    {
        if (size == 0) return 0;
        long m = arr[0];
        for (int i = 1; i < size; i++)
            if (arr[i] < m) m = arr[i];
        return m;
    }

    long max()
    {
        if (size == 0) return 0;
        long m = arr[0];
        for (int i = 1; i < size; i++)
            if (arr[i] > m) m = arr[i];
        return m;
    }

    double average()
    {
        if (size == 0) return 0;
        long sum = 0;
        for (int i = 0; i < size; i++)
            sum += arr[i];
        return (double)sum / size;
    }
};

int main()
{
    srand(time(nullptr));

    Array a(5);
    a.fillRandom();
    a.Print();

    a.addElement(10);
    a.Print();

    a.removeByIndex(2);
    a.Print();

    a.sortAsc();
    a.Print();

    cout << a.min() << endl;
    cout << a.max() << endl;
    cout << a.average() << endl;

    Array b(a);
    b.Print();
}