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
#include <queue>
#include <vector>

/**
 * 这种使用拓扑搜索的做法是不对的，因为状态不是类似最值的场景，而状态转移是 DAG，所以会导致重复或者遗漏转移。
 */
constexpr int mod = 1000000007;
int n;
std::vector<std::vector<int>> dp;
std::queue<std::pair<int, int>> q;

void deal(const int i, const int j, const int v) {
    if (i > n) return;
    q.emplace(i, j);
    dp[i % 4][j] = (dp[i % 4][j] + v) % mod;
    // std::cout << "===" << i << ' ' << j << ' ' << dp[i][j] << std::endl;
}

int main(int argc, char *argv[]) {
    std::cin >> n;
    dp = std::vector(4, std::vector(3, 0));
    dp[0][0] = 1;

    q.emplace(0, 0);
    while (!q.empty()) {
        auto [i, j] = q.front();
        const int i_3 = (i + 3) % 4;
        for (int jj = 0; jj < 3; jj++) {
            dp[i_3][jj] = 0;
        }
        const int v = dp[i % 4][j];
        q.pop();
        // std::cout << i << ' ' << j << ' ' << v << std::endl;
        switch (j) {
            case 0: {
                deal(i + 1, 0, v);
                deal(i + 2, 0, v);
                deal(i + 2, 1, v);
                deal(i + 2, 2, v);
                break;
            }
            case 1: {
                deal(i + 1, 0, v);
                deal(i + 2, 2, v);
                break;
            }
            case 2: {
                deal(i + 1, 0, v);
                deal(i + 2, 1, v);
                break;
            }
            default: break;
        }
    }
    std::cout << dp[n % 4][0] << std::endl;
}
