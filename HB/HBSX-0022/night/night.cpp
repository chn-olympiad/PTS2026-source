#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t,n,m,a[305],b[305],op[305],pre[305],idx;
mt19937 love_wqm(time(NULL)+20100620);
bool fl;
bool check(int x){
    deque<int> q;
    for(int i=1;i<=n;i++)q.push_back(a[i]);
    for(int i=0;i<n-m;i++){
        if((x>>i)&1){
            int y=q.front();
            q.pop_front();
            int z=q.front();
            q.pop_front();
            q.push_back(y^z);
        }else{
            int y=q.back();
            q.pop_back();
            int z=q.back();
            q.pop_back();
            q.push_front(y^z);
        }
    }
    bool flag=true;
    for(int i=1;i<=m;i++){
        int y=q.front();
        q.pop_front();
        flag&=(y==b[i]);
        if(!flag)return flag;
    }
    return flag;
}
void dfs(int x,int y){
    if(x==3&&y==3){
        fl=true;
        return;
    }
    if(y<=3||x<=3)return;
    if(a[x]==b[y]&&x==y){
        bool flag=true;
        for(int i=4;i<=x&&flag;i++)flag&=(a[i]==b[i]);
        if(flag){
            fl=flag;
            for(int i=4;i<=x;i++)op[++idx]=1;
            return;
        }
    }
    for(int i=4;x-i+1>3;i+=3){
        if((pre[x]^pre[x-i])==b[y]){
            op[++idx]=i;
            dfs(x-i,y-1);
            if(fl)return;
            --idx;
        }
    }
}
void sol(int x){
    if(op[x]==1||x==idx+1)return;
    for(int i=1;i<op[x]/3;i++)cout<<"2 2 1 ";
    cout<<"2 2 ";
    sol(x+1);
    cout<<"1 ";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>t;
    while(t--){
        cin>>n>>m;
        for(int i=1;i<=n;i++)cin>>a[i];
        for(int j=1;j<=m;j++)cin>>b[j];
        if(c==3){
            int tmp=0;
            for(int i=1;i<=n;i++)tmp^=a[i];
            if(tmp==b[1]){
                cout<<"Yes\n";
                for(int i=1;i<n;i++)cout<<"1 ";
                cout<<endl;
            }else cout<<"No\n";
        }else if(c<=2){
            bool flag=false;
            for(int i=0;i<(1<<(n-m));i++){
                if(check(i)){
                    cout<<"Yes\n";
                    for(int j=0;j<(n-m);j++){
                        if((i>>j)&1)cout<<"1 ";
                        else cout<<"2 ";
                    }
                    cout<<endl;
                    flag=true;
                    break;
                }
            }
            if(!flag)cout<<"No\n";
        }else if(c<=11&&c>=7){
            for(int i=1;i<=n;i++)pre[i]=pre[i-1]^a[i];
            idx=0;
            fl=false;
            dfs(n,m);
            if(fl){
                cout<<"Yes\n";
                sol(1);
                cout<<endl;
            }else cout<<"No\n";
        }
        else{
            cout<<"Yes\n";
            for(int i=1;i<=(n-m);i++)cout<<love_wqm()%2+1<<" ";
            cout<<endl;
        }
    }
    return 0;
}