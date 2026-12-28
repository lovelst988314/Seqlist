#ifndef SEQLIST_SEQLIST_H
#define SEQLIST_SEQLIST_H

#include <iostream>
#include <stdexcept>
#include "LinearList.h"

const int defaultSize = 100;

template <class T>
class SeqList : public LinearList<T> {
private:
    T* data;
    int maxSize;
    int last; // 最后一个元素的下标；空表时为 -1

    void reSize(int newSize) {
        if (newSize <= maxSize) {
            return;
        }

        T* newData = new T[newSize];
        for (int i = 0; i <= last; ++i) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        maxSize = newSize;
    }

public:
    explicit SeqList(int sz = defaultSize)
        : data(NULL), maxSize(sz), last(-1) {
        if (sz <= 0) {
            throw std::invalid_argument("SeqList capacity must be positive");
        }
        data = new T[maxSize];
    }

    SeqList(const SeqList<T>& other)
        : data(new T[other.maxSize]),
          maxSize(other.maxSize),
          last(other.last) {
        for (int i = 0; i <= last; ++i) {
            data[i] = other.data[i];
        }
    }

    ~SeqList() {
        delete[] data;
    }

    SeqList<T>& operator=(const SeqList<T>& other) {
        if (this == &other) {
            return *this;
        }

        T* newData = new T[other.maxSize];
        for (int i = 0; i <= other.last; ++i) {
            newData[i] = other.data[i];
        }

        delete[] data;
        data = newData;
        maxSize = other.maxSize;
        last = other.last;
        return *this;
    }

    int Size() const { return maxSize; }
    int Length() const { return last + 1; }

    int Search(const T& x) const {
        for (int i = 0; i <= last; ++i) {
            if (data[i] == x) {
                return i + 1;
            }
        }
        return 0;
    }

    int Locate(int i) const {
        return (i >= 1 && i <= Length()) ? i : 0;
    }

    bool getData(int i, T& x) const {
        if (i < 1 || i > Length()) {
            return false;
        }
        x = data[i - 1];
        return true;
    }

    bool setData(int i, const T& x) {
        if (i < 1 || i > Length()) {
            return false;
        }
        data[i - 1] = x;
        return true;
    }

    bool Insert(int i, const T& x) {
        if (i < 1 || i > Length() + 1) {
            return false;
        }

        if (Length() == maxSize) {
            reSize(maxSize * 2);
        }

        const int index = i - 1;
        for (int j = last; j >= index; --j) {
            data[j + 1] = data[j];
        }

        data[index] = x;
        ++last;
        return true;
    }

    bool Remove(int i, T& x) {
        if (i < 1 || i > Length()) {
            return false;
        }

        const int index = i - 1;
        x = data[index];

        for (int j = index; j < last; ++j) {
            data[j] = data[j + 1];
        }

        --last;
        return true;
    }

    bool IsEmpty() const { return last == -1; }
    bool IsFull() const { return Length() == maxSize; }

    void input() {
        int n = 0;
        std::cout << "请输入顺序表元素个数：";

        while (true) {
            if (!(std::cin >> n)) {
                return;
            }
            if (n >= 0) {
                break;
            }
            std::cout << "元素个数不能为负数，请重新输入：";
        }

        if (n > maxSize) {
            reSize(n);
        }

        last = -1;
        for (int i = 0; i < n; ++i) {
            std::cout << "第 " << i + 1 << " 个元素：";
            if (!(std::cin >> data[i])) {
                last = i - 1;
                return;
            }
            ++last;
        }
    }

    void output() const {
        std::cout << "顺序表长度：" << Length()
                  << "，容量：" << maxSize << std::endl;
        for (int i = 0; i <= last; ++i) {
            std::cout << "#" << i + 1 << ": " << data[i] << std::endl;
        }
    }
};

#endif // SEQLIST_SEQLIST_H
