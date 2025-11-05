/**
 * 填充
 * https://www.lanqiao.cn/problems/3519/learning/?page=1&first_category_id=1&problem_id=3519
 * Created by blqfy on 2025/11/5.
*/

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    std::string s;
    std::cin >> s;
    int ans = 0;
    bool include = true;
    for (int i = 0; i < s.length(); i++) {
        char c = s[i];
        switch (c) {
            case '0':
            case '1': {
                if (include) {
                    include = false;
                } else {
                    if (c == s[i - 1] || s[i - 1] == '?') {
                        ans++;
                        include = true;
                    }
                }
                break;
            }
            case '?': {
                if (include) {
                    include = false;
                } else {
                    ans++;
                    include = true;
                }
                break;
            }
            default: break;
        }
    }
    std::cout << ans << std::endl;
}