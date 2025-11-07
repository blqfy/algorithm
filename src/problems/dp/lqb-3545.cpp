/**
 * Created by blqfy on 25-11-7.
 * 保险箱
 * https://www.lanqiao.cn/problems/3545/learning/?page=1&first_category_id=1&second_category_id=3&problem_id=3545
 * 状态：每个数字加到该位置的目标数字或减到该位置的目标数字，会导致左边相邻数字 +1 +0 -1，记录其需要的操作数，分别用 add，equ, sub 标识。
 * 阶段：从右到左逐个数字操作。
 * 状态转移：if (s[i] < t[i]) {
 *             addOpt = t[i] - s[i];
 *             eqlT = min(add + addOpt - 1, min(eql + addOpt, sub + addOpt + 1));
 *             subOpt = 10 - addOpt;
 *             subT = min(add + subOpt + 1, min(eql + subOpt, sub + subOpt - 1));
 *             addT = maxFlag;
 *         } else if (s[i] == t[i]) {
 *             addT = subT = maxFlag;
 *             eqlT = min(add + 1, min(eql, sub + 1));
 *         } else {
 *             subOpt = s[i] - t[i];
 *             eqlT = min(add + subOpt + 1, min(eql + subOpt, sub + subOpt - 1));
 *             addOpt = 10 - subOpt;
 *             addT = min(add + addOpt - 1, min(eql + addOpt, sub + addOpt + 1));
 *             subT = maxFlag;
 *         }
 *         add = addT;
 *         eql = eqlT;
 *         sub = subT;
 */

#include <climits>
#include <iostream>

using namespace std;

int main(int argc, char *argv[]) {
    int n;
    cin >> n;
    string s, t;
    cin >> s >> t;
    for (int i = 0; i < n; i++) {
        s[i] = s[i] - '0';
        t[i] = t[i] - '0';
    }
    constexpr int maxFlag = INT_MAX - 200;
    int sub, addOpt, subOpt, addT, eqlT, subT;
    int add = sub = maxFlag;
    int eql = 0;
    for (int i = n - 1; i >= 0; i--) {
        if (s[i] < t[i]) {
            addOpt = t[i] - s[i];
            eqlT = min(add + addOpt - 1, min(eql + addOpt, sub + addOpt + 1));
            subOpt = 10 - addOpt;
            subT = min(add + subOpt + 1, min(eql + subOpt, sub + subOpt - 1));
            addT = maxFlag;
        } else if (s[i] == t[i]) {
            addT = subT = maxFlag;
            eqlT = min(add + 1, min(eql, sub + 1));
        } else {
            subOpt = s[i] - t[i];
            eqlT = min(add + subOpt + 1, min(eql + subOpt, sub + subOpt - 1));
            addOpt = 10 - subOpt;
            addT = min(add + addOpt - 1, min(eql + addOpt, sub + addOpt + 1));
            subT = maxFlag;
        }
        add = addT;
        eql = eqlT;
        sub = subT;
        // cout << i << ": " << add << " " << eql << " " << sub << endl;
    }
    cout << min(add, min(eql, sub)) << endl;
}