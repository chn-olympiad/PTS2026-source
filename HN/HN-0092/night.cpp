#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=255;
deque<int> dq;
int a[N],b[N],n,m;
int st[N];
deque<int> qq;
bool che(){
    qq=dq;
    for(int i=1;i<=m;i++){
        if(b[i]!=qq.front()){
            if(m==1){
                cout << "No\n";
                return 1;
            }
            return 0;
        }
        qq.pop_front();
    }
    cout << "Yes\n";
    for(int i=1;i<=n-m;i++){
        cout << st[i] << ' ';
    }cout << '\n';
    return 1;
}
bool dfs(int cur){
    if(cur>n-m){
        return che();
    }
    int x=dq.back();dq.pop_back();
    int y=dq.back();dq.pop_back();
    dq.push_front(x^y);st[cur]=2;
    if(dfs(cur+1))return 1;
    dq.pop_front();dq.push_back(y),dq.push_back(x);
    x=dq.front();dq.pop_front();
    y=dq.front();dq.pop_front();
    dq.push_back(x^y);st[cur]=1;
    if(dfs(cur+1))return 1;
    dq.pop_back();dq.push_front(y),dq.push_front(x);
    return 0;
}
void check1(){
    dq.clear();
    cin >> n >> m;
    for(int i=1;i<=n;i++){
        cin >> a[i];
        dq.push_back(a[i]);
    }
    for(int i=1;i<=m;i++){
        cin >> b[i];
    }
    if(!dfs(1))cout << "No\n";
}
void check2(){
    cin >> n >> m;
    for(int i=1;i<=n;i++){
        cin >> a[i];
    }
    for(int i=1;i<=m;i++){
        cin >> b[i];
    }
    // return ;
    int cnt=0;
    int rt=4;
    for(int i=4;i<=n;i++){
        cnt^=a[i];
        if(rt<=m&&cnt==b[rt]){
            cout << i << ' ';
            cnt=0;
            rt++;
        }
    }
    if(cnt!=0||rt<=m){
        cout << "No\n";
        return ;
    }else{
        cout << "Yes\n";
        for(int i=1;i<=n-m;i++){
            cout << "2 ";
        }
        cout << '\n';
        return ;
    }
}
signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    int c,t;
    cin >> c >> t;
    while(t--){
        if(c<=3)
            check1();
        if(c>=7&&c<=9)
            check2();
    }
    return 0;
}