#include <bits/stdc++.h>
using namespace std;

bool check(int op_num, int op_mask, deque<int> arrA, deque<int> arrB){
    for (int i = 0; i < op_num; i++){
        if (op_mask & (1 << i)){
            int first = arrA.front(); arrA.pop_front();
            int second = arrA.front(); arrA.pop_front();
            int res = first ^ second;
            arrA.push_back(res);
        }
        else {
            int first = arrA.back(); arrA.pop_back();
            int second = arrA.back(); arrA.pop_back();
            int res = first ^ second;
            arrA.push_front(res);
        }
    }

    assert(arrA.size() == arrB.size());
    for (int i = 0; i < (int)arrA.size(); i++) if (arrA[i] != arrB[i]) return false;
    return true;
}

int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int case_id, test_num;
    cin >> case_id >> test_num;

    while (test_num--){
        int n, m;
        cin >> n >> m;

        deque<int> arrA(n);
        for (int &a : arrA) cin >> a;

        deque<int> arrB(m);
        for (int &b : arrB) cin >> b;

        if (n == m){
            bool is_equal = true;
            for (int i = 0; i < n; i++){
                if (arrA[i] != arrB[i]){
                    is_equal = false;
                    break;
                }
            }

            if (is_equal) cout << "Yes\n\n";
            else cout << "No\n";
            continue;
        }

        int op_num = n - m, ans = -1;
        for (int mask = 0; mask < (1 << op_num); mask++){
            if (check(op_num, mask, arrA, arrB)){
                ans = mask;
                break;
            }
        }

        if (ans != -1){
            cout << "Yes\n";
            for (int i = 0; i < op_num; i++){
                if (ans & (1 << i)) cout << "1 ";
                else cout << "2 ";
            }
            cout << "\n";
        }
        else cout << "No\n";
    }

    return 0;
}
