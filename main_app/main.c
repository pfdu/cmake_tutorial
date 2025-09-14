#include <stdio.h>
#include "../math_lib/include/math_utils.h"

int main() {
    int a = 10;
    int b = 5;
    
    printf("=== CMake多组件编译示例 ===\n");
    printf("使用math_lib库进行计算:\n");
    
    // 使用库中的加法函数
    int sum = add(a, b);
    printf("%d + %d = %d\n", a, b, sum);
    
    // 使用库中的乘法函数
    int product = multiply(a, b);
    printf("%d * %d = %d\n", a, b, product);
    
    // 使用库中的平方函数
    int square_a = square(a);
    printf("%d^2 = %d\n", a, square_a);
    
    printf("\n程序运行成功！库文件链接正常。\n");
    
    return 0;
}