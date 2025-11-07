/**
* Created by blqfy on 2025/11/3.
 * 李白打酒加强版
 * https://www.lanqiao.cn/problems/2114/learning/?page=1&first_category_id=1&problem_id=2114
 * 由于只有遇到花，才会喝酒，所以总共打酒 M + 2 斗
 * 状态：使用 dp[i][j][k] 标识李白遇到 i 次店，j 次花，酒显剩下 k 斗酒的可能种数
 * 状态转移：dp[i + 1][j][2K] += dp[i][j][k]    （遇到店）
 *         dp[i][j + 1][k - 1] += dp[i][j][k] （遇到花）
*/

#include <iostream>
#include <queue>
#include <vector>

class status {
public:
    status(const int shop, const int flower, const int wine): shop(shop), flower(flower), wine(wine) {};
    const int shop;
    const int flower;
    const int wine;
};

const int mod = 1000000007;

int main(int argc, char* argv[]) {
    int n, m;
    std::cin >> n >> m;
    auto dp = std::vector(n + 1, std::vector(m + 1, std::vector(m + 1, 0)));
    dp[0][0][2] = 1;

    std::queue<status> q;
    q.emplace(0, 0, 2);
    while (!q.empty()) {
        auto s = q.front();
        const auto shop = s.shop;
        const auto flower = s.flower;
        const auto wine = s.wine;
        // printf("(%d, %d, %d)\n", shop, flower, wine);
        q.pop();
        int v = dp[shop][flower][wine];
        if (shop + 1 <= n && 2 * wine <= m) {
            if (dp[shop + 1][flower][2 * wine] == 0) {
                q.emplace(shop + 1, flower, 2 * wine);
            }
            dp[shop + 1][flower][2 * wine] = (dp[shop + 1][flower][2 * wine] + v) % mod;
            // printf("(%d, %d, %d): %d -> (%d, %d, %d): %d\n", shop, flower, wine, v, shop + 1, flower, 2 * wine, dp[shop + 1][flower][2 * wine]);
        }
        if (flower + 1 <= m && wine - 1 >= 0) {
            if (dp[shop][flower + 1][wine - 1] == 0) {
                q.emplace(shop, flower + 1, wine - 1);
            }
            dp[shop][flower + 1][wine - 1] = (dp[shop][flower + 1][wine - 1] + v) % mod;
            // printf("(%d, %d, %d): %d -> (%d, %d, %d): %d\n", shop, flower, wine, v, shop, flower + 1, wine - 1, dp[shop][flower + 1][wine - 1]);
        }
    }
    std::cout << dp[n][m - 1][1] << std::endl;
}