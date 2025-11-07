/**
 * Created by blqfy on 2025/11/7.
 * 乌龟棋
 * https://www.luogu.com.cn/problem/P1541
 * 状态：使用 dp[i][m1][m2][m3][m4] 标识到了第 i 个格子，且剩下 m1 ~ m4 个各类卡片，最多能得到的分数
 * 状态转移：dp[i + 1][m1 - 1][m2][m3][m4] = max(dp[i + 1][m1 - 1][m2][m3][m4], dp[i][m1][m2][m3][m4] + a[i + 1])
 *         dp[i + 2][m1][m2 - 1][m3][m4] = max(dp[i + 2][m1][m2 - 1][m3][m4], dp[i][m1][m2][m3][m4] + a[i + 2])
 *         dp[i + 3][m1][m2][m3 - 1][m4] = max(dp[i + 3][m1][m2][m3 - 1][m4], dp[i][m1][m2][m3][m4] + a[i + 3])
 *         dp[i + 4][m1][m2][m3][m4 - 1] = max(dp[i + 4][m1][m2][m3][m4 - 1], dp[i][m1][m2][m3][m4] + a[i + 4])
 */

#include <iostream>
#include <vector>
using namespace std;
int main(int argc, char* argv[]) {
    int n, m;
    cin >> n >> m;
    auto a = vector<int>(n + 1);
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
    }
    auto b = vector<int>(4);
    int mm;
    for (int i = 0; i < m; i++) {
        cin >> mm;
        b[mm - 1] += 1;
    }
    auto dp = vector (5, vector(b[0] + 1, vector(b[1] + 1, vector(b[2] + 1, vector(b[3] + 1, 0)))));
    dp[1][b[0]][b[1]][b[2]][b[3]] = a[1];
    for (int c = 1; c <= n; c++) {
        for (int m1 = 0; m1 <= b[0]; m1++) {
            for (int m2 = 0; m2 <= b[1]; m2++) {
                for (int m3 = 0; m3 <= b[2]; m3++) {
                    for (int m4 = 0; m4 <= b[3]; m4++) {
                        dp[(c - 1) % 5][m1][m2][m3][m4] = 0;
                        if (const int v = dp[c % 5][m1][m2][m3][m4]; v != 0) {
                            if (c + 1 <= n && m1 > 0) {
                                dp[(c + 1) % 5][m1 - 1][m2][m3][m4] = max(dp[(c + 1) % 5][m1 - 1][m2][m3][m4], v + a[c + 1]);
                            }
                            if (c + 2 <= n && m2 > 0) {
                                dp[(c + 2) % 5][m1][m2 - 1][m3][m4] = max(dp[(c + 2) % 5][m1][m2 - 1][m3][m4], v + a[c + 2]);
                            }
                            if (c + 3 <= n && m3 > 0) {
                                dp[(c + 3) % 5][m1][m2][m3 - 1][m4] = max(dp[(c + 3) % 5][m1][m2][m3 - 1][m4], v + a[c + 3]);
                            }
                            if (c + 4 <= n && m4 > 0) {
                                dp[(c + 4) % 5][m1][m2][m3][m4 - 1] = max(dp[(c + 4) % 5][m1][m2][m3][m4 - 1], v + a[c + 4]);
                            }
                        }
                    }
                }
            }

        }
    }
    cout << dp[n % 5][0][0][0][0] << endl;
}
