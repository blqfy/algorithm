/**
 * Created by blqfy on 25-11-6.
 * 积木画
 * https://www.lanqiao.cn/problems/2110/learning/?page=1&first_category_id=1&second_category_id=3&problem_id=2110
 * 状态：使用 dp[i][0 ~ 4] 标识画布放上积木（后两列可能没有放满，但是不会产生空洞）的最后一列为 i 的五种情况。
 *      dp[i][0] 放满
 *      dp[i][1] --
 *      dp[i][2] __
 *      dp[i][3] =-
 *      dp[i][4] =_
 *      实际 dp[i][1] dp[i][2] 可以直接过渡到 dp[i + 2][0]，所以实际情况有：
 *      dp[i][0] 放满
 *      dp[i][2] =-
 *      dp[i][3] =_
 * 状态转移方程（顺推）：
 *      dp[i + 1][0] += dp[i][0]
 *      dp[i + 2][0] += dp[i][0]
 *      dp[i + 2][1] += dp[i][0]
 *      dp[i + 2][2] += dp[i][0]
 *
 *      dp[i + 1][0] += dp[i][1]
 *      dp[i + 1][2] += dp[i][1]
 *
 *      dp[i + 1][0] += dp[i][2]
 *      dp[i + 1][1] += dp[i][2]
 */

#include <iostream>
#include <vector>

constexpr int mod = 1000000007;
int n;
std::vector<std::vector<int>> dp;

void deal(const int c, const int j, const int v) {
    if (c > n) return;
    const int i = c % 4;
    dp[i][j] = (dp[i][j] + v) % mod;
    // std::cout << "===" << c << ' ' << j << ' ' << dp[i][j] << std::endl;
}

int main(int argc, char *argv[]) {
    std::cin >> n;
    dp = std::vector(4, std::vector(3, 0));
    dp[0][0] = 1;

    for (int c = 0; c <= n; c++) {
        const int i_3 = (c + 3) % 4;
        for (int j = 0; j < 3; j++) {
            dp[i_3][j] = 0;
        }
        const int i = c % 4;
        const int v0 = dp[i][0];
        const int v1 = dp[i][1];
        const int v2 = dp[i][2];
        if (v0 > 0) {
            // std::cout << c << ' ' << 0 << ' ' << v0 << std::endl;
            deal(c + 1, 0, v0);
            deal(c + 2, 0, v0);
            deal(c + 2, 1, v0);
            deal(c + 2, 2, v0);
        }
        if (v1 > 0) {
            // std::cout << c << ' ' << 2 << ' ' << v1 << std::endl;
            deal(c + 1, 0, v1);
            deal(c + 1, 2, v1);
        }
        if (v2 > 0) {
            // std::cout << c << ' ' << 3 << ' ' << v2 << std::endl;
            deal(c + 1, 0, v2);
            deal(c + 1, 1, v2);
        }
    }
    std::cout << dp[n % 4][0] << std::endl;
}