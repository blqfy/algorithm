/**
 * Created by blqfy on 2025/11/8.
 * 方格取数
 * https://www.luogu.com.cn/problem/P7074
 * 状态：使用 dp[i][j] 标识方格 [i, j] 的最大取数和
 * 阶段：按列单调递增，先将原始数据按列求出前缀和 s[i][j]
 * 状态转移：dp[i][j] = max(dp[i][j], dp[k][j - 1] + (i >= k ? s[i][j] - s[k][j] : s[k][j] - s[i][j]))
 */

#include <climits>
#include <iostream>
#include <queue>
#include <vector>
typedef long long ll;
using namespace std;

int main(int argc, char* argv[]) {
    int n, m;
    cin >> n >> m;
    auto s = vector(n + 1, vector(m + 1, 0LL));
    auto dp = vector(n + 1, vector(2, LONG_LONG_MIN + 10000));
    ll c;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            cin >> c;
            if (i == 1) {
                s[1][j] = c;
            } else {
                s[i][j] = s[i - 1][j] + c;
            }

            if (j == 1) {
                dp[i][1] = s[i][1];
            }
        }
    }

    // for (int j = 2; j <= m; j++) {
    //     for (int i = 1; i <= n; i++) {
    //         for (int k = 1; k <= n; k++) {
    //             dp[i][j & 1] = max(dp[i][j & 1], dp[k][~j & 1] + (i >= k ? s[i][j] - s[k - 1][j] : s[k][j] - s[i - 1][j]));
    //         }
    //     }
    // }

    auto up = vector(n + 2, LONG_LONG_MIN + 10000);
    auto dw = vector(n + 2, LONG_LONG_MIN + 10000);
    for (int j = 2; j <= m; j++) {
        for (int i = 1; i <= n; i++) {
            const ll cur = s[i][j] - s[i - 1][j];
            up[i] = max(up[i - 1] + cur, dp[i][~ j & 1] + cur);
        }
        for (int i = n; i >= 1; i--) {
            const ll cur = s[i][j] - s[i - 1][j];
            dw[i] = max(dw[i + 1] + cur, dp[i][~ j & 1] + cur);
            dp[i][j & 1] = max(up[i], dw[i]);
        }
    }

    cout << dp[n][m & 1] << endl;
}