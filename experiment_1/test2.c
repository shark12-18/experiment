#include <stdio.h>
#include <stdlib.h>

int main() {
    int n;
    // 输入纸牌的张数
    if (scanf("%d", &n) != 1) return 0;
    
    // 创建大小为n+1的连续存储空间，0号闲置
    int *cards = (int*)malloc((n + 1) * sizeof(int));
    for (int i = 1; i <= n; i++) {
        cards[i] = 1; // 1表示纸牌正面朝上
    }
    
    // 两重循环模拟翻牌过程
    for (int i = 2; i <= n; i++) {           // 外循环控制翻牌基数
        for (int j = i; j <= n; j += i) {    // 内循环对基数倍数翻牌
            cards[j] = 1 - cards[j];         // 0变1，1变0
        }
    }
    
    // 输出正面朝上的编号
    int count = 0;
    for (int i = 1; i <= n; i++) {
        if (cards[i] == 1) {
            printf("%d ", i); // 每张牌编号后面都有空格
            count++;
        }
    }
    // 输出纸牌的张数
    printf("\n%d\n", count);
    
    free(cards);
    return 0;
}