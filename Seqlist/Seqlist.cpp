#include "SeqList.h"

int main() {
    SeqList<int> seq(2);

    // 插入位置从 1 开始；容量不足时会自动扩容。
    seq.Insert(1, 10);
    seq.Insert(2, 20);
    seq.Insert(2, 15);

    std::cout << "初始顺序表：" << std::endl;
    seq.output();

    int removed = 0;
    if (seq.Remove(2, removed)) {
        std::cout << "删除的元素：" << removed << std::endl;
    }

    std::cout << "删除后的顺序表：" << std::endl;
    seq.output();

    SeqList<int> copied(seq);
    SeqList<int> assigned;
    assigned = seq;

    std::cout << "复制构造得到的顺序表：" << std::endl;
    copied.output();

    std::cout << "赋值得到的顺序表：" << std::endl;
    assigned.output();

    return 0;
}
