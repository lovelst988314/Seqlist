#ifndef SEQLIST_LINEARLIST_H
#define SEQLIST_LINEARLIST_H

// 线性表抽象接口。所有位置参数均采用从 1 开始的逻辑位置。
template <class T>
class LinearList {
public:
    virtual ~LinearList() {}

    virtual int Size() const = 0;
    virtual int Length() const = 0;
    virtual int Search(const T& x) const = 0;
    virtual int Locate(int i) const = 0;
    virtual bool getData(int i, T& x) const = 0;
    virtual bool setData(int i, const T& x) = 0;
    virtual bool Insert(int i, const T& x) = 0;
    virtual bool Remove(int i, T& x) = 0;
    virtual bool IsEmpty() const = 0;
    virtual bool IsFull() const = 0;
    virtual void input() = 0;
    virtual void output() const = 0;
};

#endif // SEQLIST_LINEARLIST_H
