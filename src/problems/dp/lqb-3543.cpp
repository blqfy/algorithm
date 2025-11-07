/**
 * Created by blqfy on 25-11-3.
 * 松散子序列
 * https://www.lanqiao.cn/problems/3543/learning/?page=1&first_category_id=1&second_category_id=3&problem_id=3543
 * 状态：使用 dp[i] 标识子序列以第 i 个字符为结尾的最大价值
 * 状态转移：dp[i] = s[i]    (i == 0)
 *               = max(s[i], s[i - 1]   (i == 1)
 *               = s[i] + s[i - 2]      (i == 2)
 *               = max(s[i] + s[i - 2], s[i] + s[i - 3])
*/

#include <iostream>
#include <vector>

int main(int argc, char *argv[]) {
    std::string s;
    std::cin >> s;
    auto dp = std::vector <int> (s.length());
    for (int i = 0; i < s.length(); i++) {
        int v = s[i] - 'a' + 1;
        if (i == 0) dp[i] = v;
        else if (i == 1) dp[i] = std::max(dp[0], v);
        else if (i == 2) dp[i] = dp[0] + v;
        else dp[i] = std::max(v + dp[i - 2], v + dp[i - 3]);
    }
    std::cout << std::max(dp[s.length() - 1], dp[s.length() - 2]) << std::endl;
}
