#include <iostream>
#include <queue>
using namespace std;

const int N = 255;
int c, T, n, m;
bool flag;
int a[N], b[N], w[N], ans[N];
deque<int> q;

void dfs(int x){
    if (x > n - m){
        for (int i = 1; i <= m; i++){
            if (b[i] != q[i - 1]){
                return;
            }
        }
        flag = 1;
        for (int i = 1; i < x; i++){
            ans[i] = w[i];
        }
        return;
    }
    int tmp1 = q[0], tmp2 = q[1];
    q.pop_front(); q.pop_front();
    q.push_back(tmp1 ^ tmp2);
    w[x] = 1;
    dfs(x + 1);
    if (flag){
        return;
    }
    q.pop_back();
    q.push_front(tmp2);
    q.push_front(tmp1);
    tmp1 = q[q.size() - 2], tmp2 = q[q.size() - 1];
    q.pop_back(); q.pop_back();
    q.push_front(tmp1 ^ tmp2);
    w[x] = 2;
    dfs(x + 1);
    if (flag){
        return;
    }
    q.pop_front();
    q.push_back(tmp1);
    q.push_back(tmp2);
}

int main(){
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    cin >> c >> T;
    while (T--){
        cin >> n >> m;
        int suma = 0, sumb = 0;
        for (int i = 1; i <= n; i++){
            cin >> a[i];
            suma ^= a[i];
        }
        for (int i = 1; i <= m; i++){
            cin >> b[i];
            sumb ^= b[i];
        }
        if (suma != sumb){
            cout << "No\n";
            continue;
        }
        if (c <= 2){
            q.clear();
            for (int i = 1; i <= n; i++){
                q.push_back(a[i]);
            }
            flag = 0;
            dfs(1);
            if (!flag){
                cout << "No\n";
                continue;
            }
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++){
                cout << ans[i] << " ";
            }
            cout << "\n";
        }
        else{
            cout << "Yes\n";
            for (int i = 1; i <= n - m; i++){
                cout << "1 ";
            }
            cout << "\n";
        }
    }
    return 0;
}