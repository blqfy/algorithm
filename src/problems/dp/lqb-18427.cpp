/**
 * Created by blqfy on 25-11-3.
 * 翻转
 * https://www.lanqiao.cn/problems/18427/learning/?page=1&first_category_id=1&second_category_id=3&problem_id=18427
 * 状态：使用 dp1[i] 标识第 i 个组件不翻转，拼接后最短的长度，
 *      使用 dp2[i] 标识第 i 个组件翻转，拼接后最短的长度。
 * 权重：拼接后新增的长度，1 标识第一个不翻转，2 标识第二个翻转
 * 状态转移（顺推）：dp1[i + 1] = min(dp1[i] + w(11), dp2[i] + w(21))
 *               dp2[i + 1] = min(dp1[i] + w(12), dp2[i] + w(22))
*/

#include <iostream>
#include <vector>

int main(int argc, char *argv[]) {
    int t;
    std::cin >> t;
    auto s = std::vector<std::string>(t);
    for (int i = 0; i < t; i++) {
        std::cin >> s[i];
    }
    auto dp1 = std::vector<int>(t);
    auto dp2 = std::vector<int>(t);
    dp1[0] = dp2[0] = 2;
    int w11, w21, w12, w22;
    for (int i = 0; i < t - 1; i++) {
        w11 = w21 = w12 = w22 = 2;
        if (s[i][1] == s[i + 1][0]) w11 = 1;
        if (s[i][0] == s[i + 1][0]) w21 = 1;
        if (s[i][1] == s[i + 1][1]) w12 = 1;
        if (s[i][0] == s[i + 1][1]) w22 = 1;
        dp1[i + 1] = std::min(dp1[i] + w11,  dp2[i] + w21);
        dp2[i + 1] = std::min(dp1[i] + w12,  dp2[i] + w22);
    }
    std::cout << std::min(dp1[t - 1], dp2[t - 1]) << std::endl;
}

