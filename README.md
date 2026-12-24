# 48. 旋转图像

LeetCode: [48. Rotate Image](https://leetcode.cn/problems/rotate-image/)

给定一个 `n × n` 的二维矩阵 `matrix` 表示一个图像，将图像顺时针旋转 90 度。必须原地修改输入矩阵，不能另开一个矩阵。

## 思路

顺时针旋转 90 度时，`matrix[i][j]` 会移到 `matrix[j][n - 1 - i]`。

原地完成这一映射可以拆成两步：

1. 沿主对角线转置：`matrix[i][j]` 与 `matrix[j][i]` 交换。
2. 反转每一行。

两步合起来：`(i, j)` 先到 `(j, i)`，再转到 `(j, n - 1 - i)`，正好是目标位置。

时间复杂度 `O(n²)`，额外空间 `O(1)`。

## 编译与测试

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o rotate_image rotate_image.cpp
./rotate_image
```
