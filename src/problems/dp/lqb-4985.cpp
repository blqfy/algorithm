/**
 * Created by blqfy on 25-11-7.
 * 蜗牛
 * https://www.lanqiao.cn/problems/4985/learning/?page=1&first_category_id=1&second_category_id=3&problem_id=4985
 * 状态：蜗牛在每跟竹竿穿越点或者竹竿所在的地面为一个状态，分别用 z 和 d 标识（使用滚动数组）。
 * 初始状态：d = x[0]
 *         z = x[0] + a[0] / 0.7
 * 状态转移：dT = min(d + (x[i] - x[i - 1]), z + b[i] / 1.3)
 *         zT = min(z + abs(b[i] - a[i]) / (if(b[i] < a[i]) 0.7 else 1.3), d + (x[i] - x[i - 1]) + a[i] / 0.7)
 *         d = dT
 *         z = zT
 */

#include <iostream>
#include <vector>
using namespace std;

int main(int argc, char *argv[]) {
    int n;
    cin >> n;
    vector<int> x(n);
    for (int i = 0; i < n; i++) {
        cin >> x[i];
    }
    vector<int> a(n), b(n);
    for (int i = 1; i < n; i++) {
        cin >> a[i - 1];
        cin >> b[i];
    }
    long double d = x[0];
    long double z = x[0] + a[0] / 0.7;
    // cout << d << " " << z << endl;
    for (int i = 1; i < n; i++) {
        long double dT = min(d + (x[i] - x[i - 1]), z + b[i] / 1.3);
        long double zT = min(z + abs(b[i] - a[i]) / ((b[i] < a[i]) ? 0.7 : 1.3), d + (x[i] - x[i - 1]) + a[i] / 0.7);
        d = dT;
        z = zT;
        // cout << d << " " << z << endl;
    }
    printf("%.2Lf\n", min(d, z + b[n - 1] / 1.3));
}
