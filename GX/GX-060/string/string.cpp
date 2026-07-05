#include <bits/stdc++.h>
using namespace std;

bool checkA(int amt, string res, string str){
    bool valid = false;

    for (int i = 0; i <= (int)res.size() - (int)str.size(); i++){
        bool is_contain = true;
        for (int j = 0; j < (int)str.size(); j++){
            if (res[i + j] != str[j]){
                is_contain = false;
                break;
            }
        }
        if (is_contain){
            valid = true;
            break;
        }
    }

    if (!valid) return false;

    int cnt = 0;
    for (int i = 0; i < (int)res.size(); i++){
        for (int j = 0; i + j < (int)res.size() && j < (int)str.size(); j++){
            if (res[i + j] > str[j]) break;
            if (res[i + j] < str[j]){
                cnt += (int)res.size() - (i + j);
                break;
            }
            if (j < (int)str.size() - 1) cnt++;
        }
    }

    return cnt == amt;
}

string caseA(int size, int amt, string str){
    for (int i = size; i <= 15; i++){
        for (int mask = 0; mask < (1 << i); mask++){
            string res = "";
            for (int j = 0; j < i; j++){
                if (mask & (1 << j)) res += '1';
                else res += '0';
            }

            if (checkA(amt, res, str)) return res;
        }
    }
    return "Impossible";
}

int best_comp_size(int need, int str_size){
    int low = 1, high = 100, res = -1;
    while (low <= high){
        int mid = (low + high) / 2;

        int cnt = 0;
        for (int i = 0; i < mid; i++) cnt += min(mid - i, str_size - 1);

        if (cnt <= need) res = mid, low = mid + 1;
        else high = mid - 1;
    }
    return res;
}

string caseB(int size, int amt, string str){
    string res = str;

    for (int i = 0; i < (int)res.size(); i++) amt -= (int)res.size() - i - (i == 0);
    if (amt < 0) return "Impossible";
    if (amt == 0) return res;

    int step = amt / ((int)str.size() - 1);
    amt %= ((int)str.size() - 1);
    for (int i = 0; i < step; i++) res += '0';
    if (amt > 0) res += '1';

    while (amt > 0){
        int curr_size = best_comp_size(amt, (int)str.size());
        for (int i = 0; i < curr_size; i++) res += '0';

        int cnt = 0;
        for (int i = 0; i < curr_size; i++) cnt += min(curr_size - i, (int)str.size() - 1);

        amt -= cnt;
        if (amt > 0) res += '1';
    }

    return res;
}

int main(){
    freopen("string.in", "r", stdin);
    freopen("string.out", "w", stdout);

    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);

    int case_id, test_num;
    cin >> case_id >> test_num;

    while (test_num--){
        int size, amt;
        cin >> size >> amt;

        string str;
        cin >> str;

        cout << caseA(size, amt, str) << "\n";
        if (4 <= case_id && case_id <= 6) cout << caseB(size, amt, str) << "\n";
    }

    return 0;
}
