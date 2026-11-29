#include <iostream>
#include <cstdlib> // abs
// #include <algorithm> // min
#include <climits> // INT_MAX
#define InitSize 50
using namespace std;

typedef struct
{
    int data[InitSize];
    int length;
} SqList;

typedef struct
{
    int *data;
    int length, maxSize;
} DynList;

// 一、逆置
void Reverse(SqList &L, int from, int to)
{
    while (from < to)
    {
        int t = L.data[from];
        L.data[from++] = L.data[to];
        L.data[to--] = t;
    }
}

// 二、删除所有值为x的元素
// 这里的k使用的快慢指针，k是慢指针，i是快指针
void DelAllX(SqList &L, int x)
{
    int k = 0;
    for (int i = 0; i < L.length; i++)
    {
        if (L.data[i] != x)
        {
            L.data[k++] = L.data[i];
        }
    }
    L.length = k;
}

// 三、删除值在(s,t)区间内的元素
bool DelRange(SqList &L, int s, int t)
{
    if (s >= t || L.length == 0)
    {
        return false;
    }
    int k = 0;
    for (int i = 0; i < L.length; i++)
    {
        if (L.data[i] <= s || L.data[i] >= t)
        {
            L.data[k++] = L.data[i];
        }
    }
    L.length = k;
    return true;
}

// 有序表去重
void DelDup(SqList &L)
{
    if (L.length < 2)
    {
        return;
    }
    int k = 0;
    for (int i = 1; i < L.length; i++)
    {
        if (L.data[k] != L.data[i]) // 这里就采用k最好而不是i-1，采用k后面选择性更多，比如可以多保留
        {
            L.data[++k] = L.data[i];
        }
    }
    L.length = k + 1;
}

// 有序表去重，相同的最多可以保留两个
void DelDup_2(SqList &L)
{
    if (L.length < 2)
    {
        return;
    }
    int k = 0;
    for (int i = 1; i < L.length; i++)
    {
        if (k < 1 || L.data[k - 1] != L.data[i]) // 这里就是用k可以多保留
        {
            L.data[++k] = L.data[i];
        }
    }
    L.length = k + 1;
}

// 两个有序表归并
void MergeStatic(SqList A, SqList B, SqList &C)
{
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length)
    {
        C.data[k++] = (A.data[i] <= B.data[j]) ? A.data[i++] : B.data[j++];
    }
    while (i < A.length)
    {
        C.data[k++] = A.data[i++];
    }
    while (j < B.length)
    {
        C.data[k++] = B.data[j++];
    }
    C.length = k;
}

void IncreaseSize(DynList &L, int len)
{
    int *p = L.data;
    L.data = new int[L.maxSize + len];
    for (int i = 0; i < L.length; i++)
    {
        L.data[i] = p[i];
    }
    delete[] p;
    L.maxSize += len;
}

// 双指针
void MergeDynamic(DynList A, DynList B, DynList &C)
{
    int need = A.length + B.length;
    if (need > C.maxSize)
    {
        IncreaseSize(C, need - C.maxSize);
    }
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length)
    {
        C.data[k++] = (A.data[i] <= B.data[j]) ? A.data[i++] : B.data[j++];
    }
    while (i < A.length)
    {
        C.data[k++] = A.data[i++];
    }
    while (j < B.length)
    {
        C.data[k++] = B.data[j++];
    }
    C.length = k;
}

// 以首元素为枢轴划分(快排partition 原型)
// 挖坑法
void Partition(SqList &L)
{
    if (L.length <= 1)
    {
        return;
    }
    int pivot = L.data[0], left = 0, right = L.length - 1;
    while (left < right)
    {
        while (left < right && L.data[right] >= pivot)
        {
            right--;
        }
        L.data[left] = L.data[right];

        while (left < right && L.data[left] <= pivot)
        {
            left++;
        }
        L.data[right] = L.data[left];
    }
    L.data[left] = pivot;
}

// 循环左移 p 位，这个思路非常巧妙，仔细理解
void LeftRotate(SqList &L, int p)
{
    // 这步归一化
    int n = L.length;
    p = ((p % n) + n) % n; // 先归一化，再判 0
    if (L.length == 0)
        return;
    if (p == 0)
        return;
    Reverse(L, 0, p - 1);
    Reverse(L, p, L.length - 1);
    Reverse(L, 0, L.length - 1);
}

// 循环右移p，利用左移
void RightRotate(SqList &L, int p)
{
    int x = L.length - p;
    if (L.length == 0)
        return;
    LeftRotate(L, x);
}

// 给定一个包含 n 个整数的数组A。如果数组中存在一个元素，它的出现次数严格大于 n / 2
// （即至少为⌊n / 2⌋+ 1），则称该元素为数组的“主元素”（Majority Element）。
// 请设计一个尽可能高效的算法，找出这个主元素。如果存在，返回该元素；如果不存在，返回 -1

// 主元素
// 摩尔投票方法
int Majority(SqList &L)
{
    if (L.length == 0)
        return -1;
    int num = L.data[0], count = 1;
    for (int i = 1; i < L.length; i++)
    {
        if (L.data[i] == num)
            count++;
        else
        {
            count--;
        }
        if (count == 0)
        {
            num = L.data[i];
            count = 1;
        }
    }
    count = 0;
    for (int i = 0; i < L.length; i++)
    {
        if (L.data[i] == num)
            count++;
    }

    if (count > L.length / 2)
        return num;
    return -1;
}

// 有两个长度均为n的升序序列A和B（即数组里面的元素从小到大排好了）
// 请设计一个在时间和空间两方面都尽可能高效的算法，找出这两个序列合并后的中位数
// 对于长度为L的升序序列，中位数是第⌈L / 2⌉ 个元素，合并后长度为2n，
// 所以中位数就是第n 个元素。(注：如果n = 5，合并后长度10，中位数是第5个元素。)

// 两个等长升序序列的中位数
// 使用双指针
int M_Search(SqList A, SqList B)
{
    int s1 = 0, d1 = A.length - 1, m1;
    int s2 = 0, d2 = B.length - 1, m2;
    while (s1 != d1 || s2 != d2)
    {
        m1 = (s1 + d1) / 2;
        m2 = (s2 + d2) / 2;
        if (A.data[m1] == B.data[m2])
            return A.data[m1];

        if (A.data[m1] < B.data[m2])
        {
            if ((s1 + d1) % 2 == 0)
            { // d1-s1+1此时就是奇数，奇数小数组要把中位数保留，有可能就是大数组的中位数
                s1 = m1;
                d2 = m2;
            }
            else
            { // 偶数不可能所以不保留
                s1 = m1 + 1;
                d2 = m2;
            }
        }

        if (A.data[m1] > B.data[m2])
        {
            if ((s1 + d1) % 2 == 0)
            {
                d1 = m1;
                s2 = m2;
            }
            else
            {
                d1 = m1;
                s1 = m2 + 1;
            }
        }
    }

    return A.data[s1] < B.data[s2] ? A.data[s1] : B.data[s2];
}

// 给定一个包含n（n≥1）个整数的数组，请设计一个在时间上尽可能高效的算法，找出数组中未出现的最小正整数。

// 未出现的最小正整数
// 使用原地桶标记
int findMissMin(SqList L)
{
    // 无效值统一标记，处理垃圾数据
    for (int i = 0; i < L.length; i++)
    {
        if (L.data[i] < 1 || L.data[i] > L.length)
        {
            L.data[i] = L.length + 1;
        }
    }

    // 用负号表示标记过，将原来的值改为负数，比如3存在数组2的位置，将2改为原来的相反数标记i+1存在过了
    for (int i = 0; i < L.length; i++)
    {
        int v = L.data[i] > 0 ? L.data[i] : -L.data[i];
        if (v <= L.length && L.data[v - 1] > 0)
        { // 已经标记过的不进行重复标记
            L.data[v - 1] = -L.data[v - 1];
        }
    }

    for (int i = 0; i < L.length; i++)
    {
        if (L.data[i] > 0)
        {
            return i + 1;
        }
    }
    return L.length + 1; // 数组标记全为负数最小的正整数就是n+1了
}

// 给定三个升序排列的整数数组 S1, S2, S3，长度分别为 n1, n2, n3。
// 要求设计一个算法，分别从这三个数组中各取一个元素（设为 a, b, c），
// 使得它们两两之间的绝对差之和最小： 即求 | a - b | +| b - c | +| c - a | 的最小值

// 三元组最小距离
// 三指针
int MinDistance(SqList A, SqList B, SqList C)
{
    int i = 0, j = 0, k = 0;
    int res = INT_MAX; // 自带的宏定义的最大值
    while (i < A.length && j < B.length && k < C.length)
    {
        int d = abs(A.data[i] - B.data[j]) + abs(A.data[i] - C.data[k]) + abs(B.data[j] - C.data[k]);
        if (d < res)
        {
            res = d;
        }
        // 注意，严重易错min(a,min(b,c))
        int m = min(A.data[i], min(B.data[j], C.data[k]));
        if (m == A.data[i])
        {
            i++;
        }
        else if (m == B.data[j])
        {
            j++;
        }
        else
        {
            k++;
        }
    }
    return res;
}

// 有序表求交集
// 还是同样的思路，采用三指针
void Intersect(SqList A, SqList B, SqList &C)
{
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length)
    {
        if (A.data[i] == B.data[j])
        {
            C.data[k++] = A.data[i];
            i++;
            j++;
        }
        else if (A.data[i] < B.data[j])
        {
            i++;
        }
        else
        {
            j++;
        }
    }
    C.length = k;
}

// 有序表求并集（去重）
// 同样思路，三指针
void Union(SqList A, SqList B, SqList &C)
{
    int i = 0, j = 0, k = 0;
    while (i < A.length && j < B.length)
    {
        if (A.data[i] == B.data[j])
        {
            C.data[k++] = A.data[i];
            i++;
            j++;
        }
        else if (A.data[i] < B.data[j])
        {
            C.data[k++] = A.data[i++];
        }
        else
        {
            C.data[k++] = B.data[j++];
        }
    }
    while (i < A.length)
    {
        C.data[k++] = A.data[i++];
    }
    while (j < B.length)
    {
        C.data[k++] = B.data[j++];
    }
    C.length = k;
}

// 课后题
// 删除最小值（表尾填补）
bool DelMinX(SqList &L, int &minv)
{
    if (L.length == 0)
    {
        return false;
    }
    int pos = 0;
    for (int i = 1; i < L.length; i++)
    {
        if (L.data[i] < L.data[pos])
        {
            pos = i;
        }
    }
    minv = L.data[pos];
    L.data[pos] = L.data[L.length - 1];
    L.length--;
    return true;
}

// 小于 0 的元素移到前面（划分）
void SplitByZero(SqList &L)
{
    int left = 0, right = L.length - 1;
    while (left < right)
    {
        while (left < right && L.data[right] >= 0)
        {
            right--;
        }
        while (left < right && L.data[left] < 0)
        {
            left++;
        }
        if (left < right)
        {
            int t = L.data[left];
            L.data[left] = L.data[right];
            L.data[right] = t;
        }
    }
}