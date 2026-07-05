#include<bits/stdc++.h>
using namespace std;

#define int long long
#define loop(i,a,b) for(int i=a;i<=b;i++)
#define roop(i,a,b) for(int i=a;i>=b;i--)

const int N=255;
int n,m,t;
int c;
int a[N],b[N];
int ans[N];

int tmp[N];
deque <int> tmp2;

bool check(deque <int> q){
    int cnt=0;
    while(cnt<m){
        cnt++;
        if(b[cnt]!=q.front()){
            return false;
        }
        q.pop_front();
    }
    return true;
}
bool dfs(int op[],int cnt,deque <int> q){
    if(cnt==n-m){
        if(check(q)){
            loop(i,1,cnt) ans[i]=op[i];
            return true;
        }
        return false;
    }
    op[++cnt]=1;
    int x=q.front();q.pop_front();
    int y=q.front();q.pop_front();
    q.push_back(x^y);
    if(dfs(op,cnt,q)) return true;
    q.pop_back();q.push_front(y);q.push_front(x);
    op[cnt]=2;
    x=q.back();q.pop_back();
    y=q.back();q.pop_back();
    q.push_front(x^y);
    if(dfs(op,cnt,q)) return true;
    return false;
}

signed main(){
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        memset(ans,0,sizeof ans);
        while(tmp2.size()) tmp2.pop_front();
        loop(i,1,n){
            cin>>a[i];
            tmp2.push_back(a[i]);
        }
        loop(i,1,m){
            cin>>b[i];
        }
        if(dfs(tmp,0,tmp2)==0){
            cout<<"No\n";
        }
        else{
            cout<<"Yes\n";
            loop(i,1,n-m){
                cout<<ans[i]<<" ";
            }
            cout<<"\n";
        }
    }
    return 0;
}
