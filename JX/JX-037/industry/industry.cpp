#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int c, n, m;
const int N = 1e5 + 5;
int d[N];
int rt;
struct node{
    vector<node> ans;
    bool operator > (const node &p)const{
        for(int i = 0;i < min(ans.size(), p.ans.size());i++){
            if(ans[i] > p.ans[i]) return 1;
            else if(ans[i] < p.ans[i]) return 0;
        }
        if(ans.size() > p.ans.size()) return 1;
        else return 0;
    }
    bool operator < (const node &p)const{
        for(int i = 0;i < min(ans.size(), p.ans.size());i++){
            if(ans[i] < p.ans[i]) return 1;
            else if(ans[i] > p.ans[i]) return 0;
        }
        if(ans.size() < p.ans.size()) return 1;
        else return 0;
    }
}a[N];
vector<int> ve[N];
void dfs(int x, int fa){
    for(int v : ve[x]){
        if(v == fa) continue;
        dfs(v, x);
        a[x].ans.push_back(a[v]);
    }
    sort(a[x].ans.begin(), a[x].ans.end(), greater<node>());
}
int kth[N];
void dfs1(int x, int fa, int ind){
    kth[x] = ind;
    if(x == rt) return;
    for(int v : ve[x]){
        if(v == fa) continue;
        dfs1(v, x, ind + 1);
    }
}
bool ch(int s, int t, int r){
    kth[t] = 0;
    dfs1(s, -1, 1);
    if(kth[t] == 0) kth[t] = 2 + (s != rt);
//    cout << s << ' ' << t << ' ' << rt << ' ' << kth[t] << '\n';
    return (kth[t] <= r);
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    cin >> c >> n;
    for(int i = 1;i < n;i++){
        int u, v;
        cin >> u >> v;
        ve[u].push_back(v);
        ve[v].push_back(u);
        d[u]++, d[v]++;
    }
    for(int i = 1;i <= n;i++){
        if(d[i] != 1) rt = i;
    }
    cin >> m;
    for(int i = 1;i <= m;i++){
        int s, t, ox, oy, r;
        cin >> s >> t >> ox >> oy >> r;
        if(c == 5 || c == 6){
            for(int j = 1;j <= n;j++){
                a[j].ans.clear();
            }
            dfs(s, -1);
            int cnt = 1;
            for(int i = 1;i <= n;i++){
                if(a[i] > a[t]){
//                    cout << "::::" << i << '\n';
                    cnt++;
                }
            }
            if(cnt <= r){
                cout << "1\n";
            }else{
                cout << "0\n";
            }
        }else if(c == 1){
            vector<int> ch1, ch2;
            if(ox == 0) ch1.push_back(s);
            else{
                ch1.push_back(s);
                ch1.push_back(t);
                if(s != rt && t != rt) ch1.push_back(rt);
            }
            if(oy == 0) ch2.push_back(t);
            else{
                ch2.push_back(s);
                ch2.push_back(t);
                if(s != rt && t != rt) ch2.push_back(rt);
            }
//            cout << ":::::::::" << i << '\n';
            int cnt = 0;
            for(int s : ch1){
                for(int t : ch2){
                    if(ch(s, t, r)) cnt++;
                }
            }
            cout << cnt << '\n';
        }
    }
    return 0;
}
