# 763. 划分字母区间

LeetCode: [763. Partition Labels](https://leetcode.cn/problems/partition-labels/)

把字符串 `s` 划分为尽可能多的片段，同一字母最多出现在一个片段中。返回每个片段的长度。

## 思路

1. 预处理每个字母最后一次出现的下标。
2. 从左到右扫描，维护当前片段的最远结束位置 `end`。
3. 当扫描下标 `i` 到达 `end` 时，当前片段可以切分。

时间复杂度 `O(n)`，额外空间 `O(1)`（26 个字母）。

## 编译与测试

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o partition_labels partition_labels.cpp
./partition_labels
```
