#include "perm.h"
#include<cassert>
using namespace std;
const int N = 3e4 + 10;

void init(int c, int t) {
    return;
}

int x0, x1, cnt;
int pos[N], sta[N], top;

vector<int> calc(int n) {
    vector<int> res(n);
    int sta[N], top;
    int L = min(x0, x1), R = max(x0, x1);
    res[x0] = 0, res[x1] = 1;
    for(int i = L + 1; i <= R - 1; i++) sta[++top] = i;
    for(int i = 2; i <= n - 1; i++) {
        if(pos[i] == -1) res[sta[top--]] = i;
        else {
            res[pos[i]] = i;
            if(pos[i] < L) {
                for(int j = pos[i] + 1; j < L; j++) sta[++top] = j;
                L = pos[i];
            } else {
                assert(pos[i] > R);
                for(int j = R + 1; j < pos[i]; j++) sta[++top] = j;
                R = pos[i];
            }
        }
    }
    assert(top == 0);
    return res;
}

vector<int> perm(int n) {
    x0 = x1 = -1; cnt = 0;
    for(int i = 0; i <= n - 1; i++) pos[i] = -1;
    int sum = query(0, n - 1); ++cnt;
    for(int i = 1, pre = sum; i <= n - 1; i++) {
        int x = query(i, n - 1); ++cnt;
        if(x == 0) {
            x0 = i - 1;
            break;
        } else if(x == 1) {
            x1 = i - 1;
            break;
        }
        if(x != pre) pos[x] = i - 1, pre = x;
    }
    assert(~x0 || ~x1);
    if(~x0) {
        for(int i = n - 2, pre = sum; i >= x0 + 1; i--) {
            int x = query(0, i); ++cnt;
            if(x == 1) {
                x1 = i + 1;
                break;
            }
            if(x != pre) pos[x] = i + 1, pre = x;
        }
        if(x1 == -1) x1 = x0 + 1;
    } else {
        for(int i = n - 2, pre = sum; i >= x1 + 1; i--) {
            int x = query(0, i); ++cnt;
            if(x == 0) {
                x0 = i + 1;
                break;
            }
            if(x != pre) pos[x] = i + 1, pre = x;
        }
        if(x0 == -1) x0 = x1 + 1;
    }
    // cerr << "OK" << endl;
    assert(cnt <= n);
    return calc(n);
}
