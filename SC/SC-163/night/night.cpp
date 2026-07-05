#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 255;
int c,t,n,m,flag,aa[N],bb[N];
inline int read(){
    int x = 0;
    char c = getchar();
    while(c < '0' || c > '9') c = getchar();
    while(c >= '0' && c <= '9') x = (x << 1) + (x << 3) + (c ^ 48),c = getchar();
    return x;
}
void dfs(deque<int> a,deque<int> b,deque<int> ans){
    if(flag) return;
    if(a.size() == b.size()){
        while(!a.empty()){
            int x = a.front(),y = b.front();
            a.pop_front(),b.pop_front();
            if(x != y){return;}
        }
        cout << "Yes\n";
        while(!ans.empty()){
            int step = ans.front();
            ans.pop_front();
            cout << step << " ";
        }
        flag = 1;
        return;
    }
    deque<int> na = a,nans = ans;
    int x = na.front();na.pop_front();
    x ^= na.front();na.pop_front();
    na.push_back(x),nans.push_back(1);
    dfs(na,b,nans);
    if(flag) return;
    na = a,nans = ans;
    x = na.back();na.pop_back();
    x ^= na.back();na.pop_back();
    na.push_front(x),nans.push_back(2);
    dfs(na,b,nans);
    if(flag) return;
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    c = read(),t = read();
    while(t--){
        n = read(),m = read();
        deque<int> va,vb,ans;
        for(int i = 1;i <= n;i++) aa[i] = read(),va.push_back(aa[i]);
        for(int i = 1;i <= m;i++) bb[i] = read(),vb.push_back(bb[i]);
        flag = 0;
        dfs(va,vb,ans);
        if(!flag) cout << "No\n";
        cout << "\n";
    }
}
