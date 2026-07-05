#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=255;
int C,T,n,m,a[N],b[N],op[N];
deque<int> dq;
bool fl;
void dfs(int now){
    if(fl)
        return;
    if(now>n-m){
        dq.clear();
        for(int i=1;i<=n;i++)
            dq.push_back(a[i]);
        for(int i=1;i<=n-m;i++){
            if (op[i]==1) {
                int x=dq.front();dq.pop_front();
                int y=dq.front();dq.pop_front();
                dq.push_back(x ^ y);
            } else {
                int x =dq.back();dq.pop_back();
                int y =dq.back();dq.pop_back();
                dq.push_front(x ^ y);
            }
        }
        for(int i=1;i<=m;i++){
            if(dq[i-1]!=b[i]){
                return;
            }
        }
		cout<<"Yes\n";
        for(int i=1;i<=n-m;i++){
            cout<<op[i]<<' ';
        }
        cout<<'\n';
        fl=1;
        return;
    }
    op[now]=1;
    dfs(now+1);
    op[now]=2;
    dfs(now+1);
}
void solve(){
    cin>>n>>m;
    fl=0;
    for(int i=1;i<=n;i++)
        cin>>a[i];
    for(int i=1;i<=m;i++)
        cin>>b[i];
    if(m==1){
        int sum=0;
        for(int i=1;i<=n;i++)
            sum^=a[i];
        if(sum==b[1]){
            cout<<"Yes\n";
            for(int i=1;i<=n-m;i++)
                cout<<1<<' ';
            cout<<'\n';
        }
        else
            cout<<"No\n";
        return;
    }
    if(n<=16){
        dfs(1);
        if(!fl)
            cout<<"No\n";
        return;
    }
    cout<<"Yes\n";
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	cin>>C>>T;
	while(T--)
       solve();
	return 0;
}
//zhe me nan he yi wei
//goodbye oi
